#include "TrayManager.h"
#include "MainWindow.h"

#include <QApplication>
#include <QScreen>
#include <QMenu>
#include <QAction>
#include <QIcon>
#include <windows.h>

extern void StopTrayService();

static void ShowMainWindow(MainWindow* window)
{
    window->show();
    window->setWindowState(Qt::WindowNoState);

    // Принудительно перемещаем в центр экрана
    QScreen* screen = QApplication::primaryScreen();
    QRect geo = screen->availableGeometry();
    window->move(geo.center() - window->rect().center());

    HWND hwnd = reinterpret_cast<HWND>(window->winId());
    ShowWindow(hwnd, SW_RESTORE);
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    BringWindowToTop(hwnd);

    window->raise();
    window->activateWindow();
}

TrayManager::TrayManager(MainWindow* window, QObject* parent)
    : QObject(parent)
    , m_window(window)
{
    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setIcon(QIcon(":/icon.ico"));

    m_menu = new QMenu();

    auto* openAction = new QAction("Открыть", this);
    connect(openAction, &QAction::triggered, [this]()
    {
        ShowMainWindow(m_window);
    });

    auto* exitAction = new QAction("Выход", this);
    connect(exitAction, &QAction::triggered, []()
    {
        StopTrayService();
        QApplication::quit();
    });

    m_menu->addAction(openAction);
    m_menu->addSeparator();
    m_menu->addAction(exitAction);

    m_trayIcon->setContextMenu(m_menu);

    connect(m_trayIcon, &QSystemTrayIcon::activated,
            this, &TrayManager::onTrayActivated);

    m_trayIcon->show();
}

void TrayManager::onTrayActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::Trigger)
    {
        ShowMainWindow(m_window);
    }
}