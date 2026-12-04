#include "databasemanager.h"
#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>
#include <QSqlDatabase>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("DGUT");
    QApplication::setApplicationName("QtSQLClinicSystem");

    DatabaseManager database;
    QString error;
    if (!database.openDatabase(&error)) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库连接失败"),
                              error + QStringLiteral("\n\n可用 SQL 驱动：")
                              + QSqlDatabase::drivers().join(QStringLiteral(", ")));
        return 1;
    }

    MainWindow window(&database);
    window.show();
    return app.exec();
}
