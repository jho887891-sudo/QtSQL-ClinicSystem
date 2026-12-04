#include <QApplication>
#include <QMainWindow>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("DGUT");
    QApplication::setApplicationName("QtSQLClinicSystem");

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("医院诊疗系统"));
    window.resize(900, 600);
    window.show();
    return app.exec();
}
