#include "databasemanager.h"

#include <QApplication>
#include <QMainWindow>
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

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("医院诊疗系统"));
    window.resize(900, 600);
    window.show();
    return app.exec();
}
