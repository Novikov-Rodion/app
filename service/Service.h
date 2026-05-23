#pragma once
#include <windows.h>

class Service
{
public:
    static void Run();

private:
    static void WINAPI ServiceMain(DWORD argc, LPWSTR* argv);
    static DWORD WINAPI HandlerEx(DWORD control, DWORD eventType,
                                   LPVOID eventData, LPVOID context);
    static void SetStatus(DWORD state, DWORD exitCode = NO_ERROR);

    static SERVICE_STATUS_HANDLE s_hStatus;
    static DWORD                 s_currentState;
};