#include "mainwindow.h"
#include "databasemanager.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    DatabaseManager databaseManager;

    if (!databaseManager.connectDatabase())
    {
        QMessageBox::critical(
            nullptr,
            "Database Error",
            databaseManager.getLastError()
            );

        return 1;
    }

    MainWindow w;
    w.show();

    return a.exec();
}