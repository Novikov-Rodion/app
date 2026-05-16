#include <QApplication>
#include <QSharedMemory>

#include "MainWindow.h"
#include "TrayManager.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QSharedMemory sharedMemory(
        "TrayApplicationSingletonKey");

    if (!sharedMemory.create(1))
    {
        return 0;
    }

    MainWindow window;

    TrayManager trayManager(&window);

    return app.exec();
}