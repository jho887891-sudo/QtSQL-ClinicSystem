#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlRecord>

class DatabaseManager;
class QStackedWidget;
class QLineEdit;
class QLabel;
class QPushButton;
class QTableView;
class QSqlTableModel;
class QSortFilterProxyModel;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(DatabaseManager *database, QWidget *parent = nullptr);

private slots:
    void handleLogin();
    void openPatients();
    void logout();
    void addPatient();
    void editPatient();
    void deletePatient();
    void refreshPatients();
    void saveTableChanges();
    void updatePatientCount();

private:
    QWidget *createLoginPage();
    QWidget *createHomePage();
    QWidget *createPatientPage();
    void setupPatientModel();
    bool selectedPatientRecord(QSqlRecord *record, QString *patientId = nullptr) const;
    bool submitPendingChanges();
    void showDatabaseError(const QString &operation, const QString &detail);

    DatabaseManager *m_database;
    QStackedWidget *m_stack;
    QWidget *m_loginPage;
    QWidget *m_homePage;
    QWidget *m_patientPage;

    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_loginMessage;
    QLabel *m_welcomeLabel;
    QLabel *m_patientCountLabel;
    QLineEdit *m_searchEdit;
    QTableView *m_patientView;
    QSqlTableModel *m_patientModel;
    QSortFilterProxyModel *m_proxyModel;

    QString m_currentUserId;
    QString m_currentFullName;
};

#endif // MAINWINDOW_H
