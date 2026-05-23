#include "Service.h"
#include "SessionLauncher.h"

#include <wtsapi32.h>
#include <thread>

#pragma comment(lib, "wtsapi32.lib")

// объявлено в rpc_server.cpp
extern void StartRpcServer();
extern void StopRpcServer();

SERVICE_STATUS_HANDLE Service::s_hStatus     = nullptr;
DWORD                 Service::s_currentState = SERVICE_STOPPED;

static const wchar_t* SERVICE_NAME = L"TrayService";

void Service::Run()
{
    SERVICE_TABLE_ENTRYW table[] = {
        { const_cast<LPWSTR>(SERVICE_NAME), ServiceMain },
        { nullptr, nullptr }
    };
    StartServiceCtrlDispatcherW(table);
}

void WINAPI Service::ServiceMain(DWORD /*argc*/, LPWSTR* /*argv*/)
{
    s_hStatus = RegisterServiceCtrlHandlerExW(
        SERVICE_NAME, HandlerEx, nullptr);

    if (!s_hStatus)
        return;

    SetStatus(SERVICE_RUNNING);

    // Запустить TrayApp во всех активных сессиях
    SessionLauncher::LaunchInAllSessions();

    // Запустить RPC-сервер — блокирует поток до остановки
    StartRpcServer();

    // RpcServerListen вернул управление — завершаем все приложения
    SessionLauncher::TerminateAll();

    SetStatus(SERVICE_STOPPED);
}

DWORD WINAPI Service::HandlerEx(DWORD control, DWORD eventType,
                                  LPVOID eventData, LPVOID /*context*/)
{
    switch (control)
    {
    case SERVICE_CONTROL_STOP:
    case SERVICE_CONTROL_SHUTDOWN:
        // Требование 3: игнорируем Stop и Shutdown
        return NO_ERROR;

    case SERVICE_CONTROL_SESSIONCHANGE:
    {
        if (eventType == WTS_SESSION_LOGON)
        {
            auto* data = reinterpret_cast<WTSSESSION_NOTIFICATION*>(eventData);
            // Запускаем в новой сессии в отдельном потоке
            DWORD sessionId = data->dwSessionId;
            std::thread([sessionId]()
            {
                SessionLauncher::LaunchInSession(sessionId);
            }).detach();
        }
        return NO_ERROR;
    }

    case SERVICE_CONTROL_INTERROGATE:
        SetStatus(s_currentState);
        return NO_ERROR;

    default:
        return ERROR_CALL_NOT_IMPLEMENTED;
    }
}

void Service::SetStatus(DWORD state, DWORD exitCode)
{
    s_currentState = state;

    SERVICE_STATUS ss{};
    ss.dwServiceType             = SERVICE_WIN32_OWN_PROCESS;
    ss.dwCurrentState            = state;
    ss.dwControlsAccepted        = SERVICE_ACCEPT_SESSIONCHANGE;
    // Stop и Shutdown намеренно не принимаем (требование 3)
    ss.dwWin32ExitCode           = exitCode;
    ss.dwCheckPoint              = 0;
    ss.dwWaitHint                = 0;

    SetServiceStatus(s_hStatus, &ss);
}