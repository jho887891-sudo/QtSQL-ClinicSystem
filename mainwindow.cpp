#include "mainwindow.h"

#include "databasemanager.h"

#include <QAction>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QStatusBar>

namespace {
// 提交前请将下面两项替换为自己的真实姓名和学号。
const QString kDeveloperName = QStringLiteral("请填写姓名");
const QString kStudentId = QStringLiteral("请填写学号");
}

MainWindow::MainWindow(DatabaseManager *database, QWidget *parent)
    : QMainWindow(parent),
      m_database(database),
      m_stack(new QStackedWidget(this)),
      m_loginPage(nullptr),
      m_homePage(nullptr),
      m_patientPage(nullptr),
      m_usernameEdit(nullptr),
      m_passwordEdit(nullptr),
      m_loginMessage(nullptr),
      m_welcomeLabel(nullptr)
{
    setWindowTitle(QStringLiteral("医院诊疗系统——患者信息管理"));
    resize(1120, 720);
    setMinimumSize(900, 600);

    m_loginPage = createLoginPage();
    m_homePage = createHomePage();
    m_patientPage = createPatientPage();

    m_stack->addWidget(m_loginPage);
    m_stack->addWidget(m_homePage);
    m_stack->addWidget(m_patientPage);
    setCentralWidget(m_stack);
    m_stack->setCurrentWidget(m_loginPage);

    statusBar()->showMessage(QStringLiteral("数据库：%1").arg(m_database->databasePath()));
}

QWidget *MainWindow::createLoginPage()
{
    auto *page = new QWidget(this);
    auto *outer = new QVBoxLayout(page);
    outer->setContentsMargins(80, 50, 80, 50);
    outer->addStretch();

    auto *card = new QFrame(page);
    card->setObjectName(QStringLiteral("loginCard"));
    card->setMaximumWidth(520);
    card->setFrameShape(QFrame::StyledPanel);
    card->setStyleSheet(QStringLiteral(
        "QFrame#loginCard { background: white; border: 1px solid #d8dee8; border-radius: 10px; }"
        "QLabel#mainTitle { color: #1f3b5b; font-size: 24px; font-weight: 600; }"
        "QLineEdit { min-height: 34px; padding: 4px 8px; }"
        "QPushButton { min-height: 36px; padding: 4px 18px; }"));

    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(38, 32, 38, 28);
    auto *title = new QLabel(QStringLiteral("医院诊疗系统"), card);
    title->setObjectName(QStringLiteral("mainTitle"));
    title->setAlignment(Qt::AlignCenter);
    auto *subtitle = new QLabel(QStringLiteral("患者信息管理平台"), card);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(QStringLiteral("color:#718096; font-size:14px;"));

    m_usernameEdit = new QLineEdit(card);
    m_usernameEdit->setPlaceholderText(QStringLiteral("请输入用户名"));
    m_usernameEdit->setText(QStringLiteral("admin"));
    m_passwordEdit = new QLineEdit(card);
    m_passwordEdit->setPlaceholderText(QStringLiteral("请输入密码"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight);
    form->addRow(QStringLiteral("用户名："), m_usernameEdit);
    form->addRow(QStringLiteral("密　码："), m_passwordEdit);

    auto *loginButton = new QPushButton(QStringLiteral("登 录"), card);
    loginButton->setDefault(true);
    m_loginMessage = new QLabel(card);
    m_loginMessage->setStyleSheet(QStringLiteral("color:#c0392b;"));
    m_loginMessage->setAlignment(Qt::AlignCenter);
    auto *hint = new QLabel(QStringLiteral("首次运行默认账号：admin    密码：123456"), card);
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet(QStringLiteral("color:#7b8794; font-size:12px;"));
    auto *developer = new QLabel(QStringLiteral("开发者：%1    学号：%2")
                                     .arg(kDeveloperName, kStudentId), card);
    developer->setAlignment(Qt::AlignCenter);
    developer->setStyleSheet(QStringLiteral("color:#7b8794; font-size:12px;"));

    cardLayout->addWidget(title);
    cardLayout->addWidget(subtitle);
    cardLayout->addSpacing(22);
    cardLayout->addLayout(form);
    cardLayout->addSpacing(12);
    cardLayout->addWidget(loginButton);
    cardLayout->addWidget(m_loginMessage);
    cardLayout->addWidget(hint);
    cardLayout->addSpacing(10);
    cardLayout->addWidget(developer);

    auto *center = new QHBoxLayout;
    center->addStretch();
    center->addWidget(card);
    center->addStretch();
    outer->addLayout(center);
    outer->addStretch();

    connect(loginButton, &QPushButton::clicked, this, &MainWindow::handleLogin);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &MainWindow::handleLogin);
    return page;
}

QWidget *MainWindow::createHomePage()
{
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(60, 40, 60, 30);

    auto *title = new QLabel(QStringLiteral("医院诊疗系统"), page);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(QStringLiteral("font-size:28px; font-weight:600; color:#1f3b5b;"));
    m_welcomeLabel = new QLabel(QStringLiteral("欢迎使用"), page);
    m_welcomeLabel->setAlignment(Qt::AlignCenter);
    m_welcomeLabel->setStyleSheet(QStringLiteral("font-size:15px; color:#5d6d7e;"));

    auto *patientButton = new QPushButton(QStringLiteral("患者信息管理"), page);
    patientButton->setMinimumSize(210, 100);
    patientButton->setStyleSheet(QStringLiteral("font-size:18px; font-weight:500;"));
    auto *logoutButton = new QPushButton(QStringLiteral("退出登录"), page);
    logoutButton->setMinimumHeight(36);

    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(patientButton);
    buttonLayout->addSpacing(24);
    buttonLayout->addWidget(logoutButton);
    buttonLayout->addStretch();

    auto *developer = new QLabel(QStringLiteral("开发者：%1    学号：%2")
                                     .arg(kDeveloperName, kStudentId), page);
    developer->setAlignment(Qt::AlignCenter);
    developer->setStyleSheet(QStringLiteral("color:#7b8794;"));

    layout->addStretch();
    layout->addWidget(title);
    layout->addSpacing(12);
    layout->addWidget(m_welcomeLabel);
    layout->addSpacing(50);
    layout->addLayout(buttonLayout);
    layout->addStretch();
    layout->addWidget(developer);

    connect(patientButton, &QPushButton::clicked, this, &MainWindow::openPatients);
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logout);
    return page;
}

QWidget *MainWindow::createPatientPage()
{
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(12, 10, 12, 10);

    auto *toolbar = new QToolBar(page);
    toolbar->setMovable(false);
    toolbar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    QAction *backAction = toolbar->addAction(QStringLiteral("返回首页"));
    layout->addWidget(toolbar);
    auto *title = new QLabel(QStringLiteral("患者信息管理"), page);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title, 1);

    connect(backAction, &QAction::triggered, this, [this]() { m_stack->setCurrentWidget(m_homePage); });
    return page;
}

void MainWindow::handleLogin()
{
    const QString username = m_usernameEdit->text().trimmed();
    const QString password = m_passwordEdit->text();
    if (username.isEmpty() || password.isEmpty()) {
        m_loginMessage->setText(QStringLiteral("用户名和密码不能为空。"));
        return;
    }

    QString userId;
    QString fullName;
    QString error;
    if (!m_database->verifyLogin(username, password, &userId, &fullName, &error)) {
        if (!error.isEmpty()) {
            m_loginMessage->setText(error);
            showDatabaseError(QStringLiteral("登录验证"), error);
        } else {
            m_loginMessage->setText(QStringLiteral("用户名或密码错误，请重新输入。"));
            QMessageBox::warning(this, QStringLiteral("登录失败"), QStringLiteral("用户名或密码错误。"));
        }
        return;
    }

    m_currentUserId = userId;
    m_currentFullName = fullName;
    m_welcomeLabel->setText(QStringLiteral("欢迎，%1。请选择需要进行的操作。数据库：%2")
                                .arg(m_currentFullName, m_database->databasePath()));
    m_database->addHistory(m_currentUserId, QStringLiteral("用户登录"));
    m_loginMessage->clear();
    m_passwordEdit->clear();
    m_stack->setCurrentWidget(m_homePage);
}

void MainWindow::openPatients()
{
    m_stack->setCurrentWidget(m_patientPage);
}

void MainWindow::logout()
{
    m_database->addHistory(m_currentUserId, QStringLiteral("用户退出登录"));
    m_currentUserId.clear();
    m_currentFullName.clear();
    m_passwordEdit->clear();
    m_stack->setCurrentWidget(m_loginPage);
}

void MainWindow::showDatabaseError(const QString &operation, const QString &detail)
{
    QMessageBox::warning(this, operation, operation + QStringLiteral("：\n") + detail);
}
