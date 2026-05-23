#include <QApplication>
#include <windows.h>
#include <tlhelp32.h>
#include <string>

#include "MainWindow.h"
#include "TrayManager.h"

static const wchar_t* SERVICE_NAME   = L"TrayService";
static const wchar_t* MUTEX_NAME     = L"TrayApp_SingleInstance";

// Проверяем что родитель — TrayService.exe
static bool IsParentTrayService()
{
    DWORD pid  = GetCurrentProcessId();
    DWORD ppid = 0;

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return false;

    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);

    if (Process32FirstW(snap, &pe))
    {
        do {
            if (pe.th32ProcessID == pid)
            {
                ppid = pe.th32ParentProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    // Найдём имя родительского процесса
    bool found = false;
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe))
    {
        do {
            if (pe.th32ProcessID == ppid)
            {
                // Сравниваем имя без учёта регистра
                std::wstring name = pe.szExeFile;
                for (auto& c : name) c = towlower(c);
                found = (name == L"trayservice.exe");
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return found;
}

// Запускаем службу и ждём состояния Running
static bool StartAndWaitService()
{
    SC_HANDLE hSCM = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!hSCM)
        return false;

    SC_HANDLE hSvc = OpenServiceW(hSCM, SERVICE_NAME,
                                   SERVICE_START | SERVICE_QUERY_STATUS);
    if (!hSvc)
    {
        CloseServiceHandle(hSCM);
        return false;
    }

    SERVICE_STATUS_PROCESS ssp{};
    DWORD needed = 0;
    QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO,
                         reinterpret_cast<LPBYTE>(&ssp),
                         sizeof(ssp), &needed);

    if (ssp.dwCurrentState == SERVICE_STOPPED)
        StartServiceW(hSvc, 0, nullptr);

    // Ждём Running до 10 секунд
    for (int i = 0; i < 20; i++)
    {
        Sleep(500);
        QueryServiceStatusEx(hSvc, SC_STATUS_PROCESS_INFO,
                             reinterpret_cast<LPBYTE>(&ssp),
                             sizeof(ssp), &needed);
        if (ssp.dwCurrentState == SERVICE_RUNNING)
            break;
    }

    bool running = (ssp.dwCurrentState == SERVICE_RUNNING);

    CloseServiceHandle(hSvc);
    CloseServiceHandle(hSCM);
    return running;
}

int main(int argc, char* argv[])
{
    // Требование 2: если родитель не TrayService — проверяем службу
    if (!IsParentTrayService())
    {
        // Требование 1: запустить службу если остановлена, потом выйти
        StartAndWaitService();
        return 0;
    }

    // Требование 10 (лаба 1): один экземпляр на пользователя
    HANDLE hMutex = CreateMutexW(nullptr, TRUE, MUTEX_NAME);
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        CloseHandle(hMutex);
        return 0;
    }

    QApplication app(argc, argv);

    bool startHidden = app.arguments().contains("--minimized");

    MainWindow window;
    if (!startHidden)
        window.show();

    TrayManager tray(&window);

    int result = app.exec();

    ReleaseMutex(hMutex);
    CloseHandle(hMutex);
    return result;
}