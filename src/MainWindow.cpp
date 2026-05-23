#include "MainWindow.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QCloseEvent>

extern void StopTrayService();

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    resize(600, 400);
    setWindowTitle("Tray Application");

    auto* fileMenu = menuBar()->addMenu("Файл");

    // Требование 3 (лаба 2): Выход → остановить службу
    auto* exitAction = new QAction("Выход", this);
    connect(exitAction, &QAction::triggered, []()
    {
        StopTrayService();
        QApplication::quit();
    });

    fileMenu->addAction(exitAction);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    hide();
    event->ignore();
}