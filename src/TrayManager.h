#pragma once

#include <QObject>
#include <QSystemTrayIcon>

class MainWindow;
class QMenu;

class TrayManager : public QObject
{
    Q_OBJECT

public:
    explicit TrayManager(MainWindow* window,
                         QObject* parent = nullptr);

private slots:
    void onTrayActivated(QSystemTrayIcon::ActivationReason reason);

private:
    MainWindow*          m_window;
    QSystemTrayIcon*     m_trayIcon;
    QMenu*               m_menu;
};