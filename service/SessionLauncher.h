#pragma once
#include <windows.h>
#include <map>
#include <mutex>

class SessionLauncher
{
public:
    // Запустить TrayApp во всех активных сессиях (кроме 0)
    static void LaunchInAllSessions();

    // Запустить TrayApp в конкретной сессии
    static void LaunchInSession(DWORD sessionId);

    // Завершить все запущенные экземпляры
    static void TerminateAll();

private:
    static std::map<DWORD, HANDLE> s_processes; // sessionId -> process handle
    static std::mutex              s_mutex;
};