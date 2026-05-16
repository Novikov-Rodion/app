#include "TrayManager.h"
#include "MainWindow.h"

#include <QApplication>
#include <QMenu>
#include <QAction>
#include <QIcon>

TrayManager::TrayManager(MainWindow* window,
                         QObject* parent)
    : QObject(parent)
    , m_window(window)
{
    m_trayIcon = new QSystemTrayIcon(this);

    m_trayIcon->setIcon(QIcon(":/icon.ico"));

    m_menu = new QMenu();

    auto* openAction = new QAction("Открыть", this);
    auto* exitAction = new QAction("Выход", this);

    connect(openAction,
            &QAction::triggered,
            [this]()
            {
                m_window->showNormal();
                m_window->activateWindow();
            });

    connect(exitAction,
            &QAction::triggered,
            qApp,
            &QApplication::quit);

    m_menu->addAction(openAction);
    m_menu->addSeparator();
    m_menu->addAction(exitAction);

    m_trayIcon->setContextMenu(m_menu);

    connect(m_trayIcon,
            &QSystemTrayIcon::activated,
            this,
            &TrayManager::onTrayActivated);

    m_trayIcon->show();
}

void TrayManager::onTrayActivated(
    QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::Trigger)
    {
        m_window->showNormal();
        m_window->activateWindow();
    }
}