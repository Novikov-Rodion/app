#include "SessionLauncher.h"

#include <wtsapi32.h>
#include <userenv.h>
#include <shlwapi.h>
#include <string>

#pragma comment(lib, "wtsapi32.lib")
#pragma comment(lib, "userenv.lib")
#pragma comment(lib, "shlwapi.lib")

std::map<DWORD, HANDLE> SessionLauncher::s_processes;
std::mutex              SessionLauncher::s_mutex;

static std::wstring GetTrayAppPath()
{
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PathRemoveFileSpecW(path);
    return std::wstring(path) + L"\\TrayApp.exe";
}

void SessionLauncher::LaunchInAllSessions()
{
    WTS_SESSION_INFOW* sessions = nullptr;
    DWORD count = 0;

    if (!WTSEnumerateSessionsW(WTS_CURRENT_SERVER_HANDLE,
                                0, 1, &sessions, &count))
        return;

    for (DWORD i = 0; i < count; i++)
    {
        // Пропускаем сессию 0 (служебная) и не активные
        if (sessions[i].SessionId == 0)
            continue;
        if (sessions[i].State != WTSActive)
            continue;

        LaunchInSession(sessions[i].SessionId);
    }

    WTSFreeMemory(sessions);
}

void SessionLauncher::LaunchInSession(DWORD sessionId)
{
    // Получаем токен пользователя сессии
    HANDLE hToken = nullptr;
    if (!WTSQueryUserToken(sessionId, &hToken))
        return;

    // Создаём окружение для пользователя
    LPVOID environment = nullptr;
    CreateEnvironmentBlock(&environment, hToken, FALSE);

    std::wstring appPath = GetTrayAppPath();
    std::wstring cmdLine = L"\"" + appPath + L"\" --minimized";

    STARTUPINFOW si{};
    si.cb          = sizeof(si);
    si.dwFlags     = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi{};

    BOOL ok = CreateProcessAsUserW(
        hToken,
        appPath.c_str(),
        const_cast<LPWSTR>(cmdLine.c_str()),
        nullptr, nullptr,
        FALSE,
        CREATE_UNICODE_ENVIRONMENT | CREATE_NEW_CONSOLE,
        environment,
        nullptr,
        &si, &pi
    );

    if (environment)
        DestroyEnvironmentBlock(environment);

    CloseHandle(hToken);

    if (ok)
    {
        std::lock_guard<std::mutex> lock(s_mutex);
        // Если уже был процесс в этой сессии — закрываем старый handle
        auto it = s_processes.find(sessionId);
        if (it != s_processes.end())
            CloseHandle(it->second);

        s_processes[sessionId] = pi.hProcess;
        CloseHandle(pi.hThread);
    }
}

void SessionLauncher::TerminateAll()
{
    std::lock_guard<std::mutex> lock(s_mutex);

    for (auto& [sessionId, hProcess] : s_processes)
    {
        TerminateProcess(hProcess, 0);
        CloseHandle(hProcess);
    }

    s_processes.clear();
}