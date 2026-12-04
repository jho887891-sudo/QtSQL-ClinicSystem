#include "mainwindow.h"

#include "databasemanager.h"
#include "patientdialog.h"
#include "sexdelegate.h"

#include <QAction>
#include <QAbstractItemView>
#include <QDateTime>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSortFilterProxyModel>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QStringList>
#include <QStackedWidget>
#include <QTableView>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QStatusBar>
#include <QUuid>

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
      m_welcomeLabel(nullptr),
      m_patientCountLabel(nullptr),
      m_searchEdit(nullptr),
      m_patientView(nullptr),
      m_patientModel(nullptr),
      m_proxyModel(nullptr)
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

    setupPatientModel();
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
    toolbar->addSeparator();
    QAction *addAction = toolbar->addAction(QStringLiteral("新增患者"));
    QAction *editAction = toolbar->addAction(QStringLiteral("修改患者"));
    QAction *deleteAction = toolbar->addAction(QStringLiteral("删除患者"));
    QAction *saveAction = toolbar->addAction(QStringLiteral("保存表格修改"));
    QAction *refreshAction = toolbar->addAction(QStringLiteral("刷新"));
    toolbar->addSeparator();
    toolbar->addWidget(new QLabel(QStringLiteral("查询："), toolbar));
    m_searchEdit = new QLineEdit(toolbar);
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setPlaceholderText(QStringLiteral("姓名 / 身份证号 / 电话"));
    m_searchEdit->setMinimumWidth(220);
    toolbar->addWidget(m_searchEdit);

    m_patientView = new QTableView(page);
    m_patientView->setAlternatingRowColors(true);
    m_patientView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_patientView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_patientView->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_patientView->setSortingEnabled(true);
    m_patientView->horizontalHeader()->setStretchLastSection(true);
    m_patientView->verticalHeader()->setVisible(false);
    m_patientView->setStyleSheet(QStringLiteral(
        "QTableView { gridline-color:#e2e8f0; selection-background-color:#d9eaf7; }"));

    m_patientCountLabel = new QLabel(QStringLiteral("共 0 条记录"), page);
    m_patientCountLabel->setStyleSheet(QStringLiteral("color:#5d6d7e; padding:4px;"));

    layout->addWidget(toolbar);
    layout->addWidget(m_patientView, 1);
    layout->addWidget(m_patientCountLabel);

    connect(backAction, &QAction::triggered, this, [this]() { m_stack->setCurrentWidget(m_homePage); });
    connect(addAction, &QAction::triggered, this, &MainWindow::addPatient);
    connect(editAction, &QAction::triggered, this, &MainWindow::editPatient);
    connect(deleteAction, &QAction::triggered, this, &MainWindow::deletePatient);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveTableChanges);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refreshPatients);
    connect(m_searchEdit, &QLineEdit::textChanged, this, [this](const QString &text) {
        if (m_proxyModel) {
            m_proxyModel->setFilterFixedString(text.trimmed());
            updatePatientCount();
        }
    });
    return page;
}

void MainWindow::setupPatientModel()
{
    m_patientModel = new QSqlTableModel(this, m_database->database());
    m_patientModel->setTable(QStringLiteral("Patient"));
    m_patientModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_patientModel->setSort(2, Qt::AscendingOrder);

    const QStringList headers = {
        QStringLiteral("内部编号"), QStringLiteral("身份证号"), QStringLiteral("患者姓名"),
        QStringLiteral("性别"), QStringLiteral("出生日期"), QStringLiteral("身高(cm)"),
        QStringLiteral("体重(kg)"), QStringLiteral("联系电话"), QStringLiteral("年龄"),
        QStringLiteral("创建时间")
    };
    for (int i = 0; i < headers.size(); ++i)
        m_patientModel->setHeaderData(i, Qt::Horizontal, headers.at(i));

    if (!m_patientModel->select())
        showDatabaseError(QStringLiteral("加载患者列表"), m_patientModel->lastError().text());

    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_patientModel);
    m_proxyModel->setFilterKeyColumn(-1);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_patientView->setModel(m_proxyModel);
    m_patientView->setItemDelegateForColumn(3, new SexDelegate(m_patientView));
    m_patientView->hideColumn(0);
    m_patientView->hideColumn(9);
    m_patientView->setColumnWidth(1, 190);
    m_patientView->setColumnWidth(2, 120);
    m_patientView->setColumnWidth(3, 70);
    m_patientView->setColumnWidth(4, 110);
    m_patientView->setColumnWidth(5, 90);
    m_patientView->setColumnWidth(6, 90);
    m_patientView->setColumnWidth(7, 130);
    m_patientView->setColumnWidth(8, 65);

    connect(m_patientModel, &QSqlTableModel::dataChanged, this,
            [this](const QModelIndex &, const QModelIndex &, const QList<int> &) {
        statusBar()->showMessage(QStringLiteral("表格存在待保存修改，请点击“保存表格修改”。"), 5000);
    });
    updatePatientCount();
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
    refreshPatients();
    m_stack->setCurrentWidget(m_patientPage);
}

void MainWindow::logout()
{
    if (!submitPendingChanges()) return;
    m_database->addHistory(m_currentUserId, QStringLiteral("用户退出登录"));
    m_currentUserId.clear();
    m_currentFullName.clear();
    m_passwordEdit->clear();
    m_stack->setCurrentWidget(m_loginPage);
}

void MainWindow::addPatient()
{
    if (!submitPendingChanges()) return;
    PatientDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted) return;

    QSqlQuery query(m_database->database());
    query.prepare(QStringLiteral(
        "INSERT INTO Patient(ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE, CREATEDTIMESTAMP) "
        "VALUES(:id, :card, :name, :sex, :dob, :height, :weight, :phone, :age, :created)"));
    query.bindValue(QStringLiteral(":id"), QStringLiteral("P") + QUuid::createUuid().toString(QUuid::WithoutBraces));
    query.bindValue(QStringLiteral(":card"), dialog.idCard());
    query.bindValue(QStringLiteral(":name"), dialog.patientName());
    query.bindValue(QStringLiteral(":sex"), dialog.sex());
    query.bindValue(QStringLiteral(":dob"), dialog.dob());
    query.bindValue(QStringLiteral(":height"), dialog.height());
    query.bindValue(QStringLiteral(":weight"), dialog.weight());
    query.bindValue(QStringLiteral(":phone"), dialog.mobilePhone());
    query.bindValue(QStringLiteral(":age"), dialog.age());
    query.bindValue(QStringLiteral(":created"), QDateTime::currentDateTime().toString(Qt::ISODate));

    if (!query.exec()) {
        showDatabaseError(QStringLiteral("新增患者失败（身份证号可能重复）"), query.lastError().text());
        return;
    }
    m_database->addHistory(m_currentUserId, QStringLiteral("新增患者：%1").arg(dialog.patientName()));
    refreshPatients();
    statusBar()->showMessage(QStringLiteral("患者记录新增成功。"), 4000);
}

bool MainWindow::selectedPatientRecord(QSqlRecord *record, QString *patientId) const
{
    if (!m_patientView || !m_proxyModel || !m_patientModel) return false;
    const QModelIndex proxyIndex = m_patientView->currentIndex();
    if (!proxyIndex.isValid()) return false;
    const QModelIndex sourceIndex = m_proxyModel->mapToSource(proxyIndex);
    if (!sourceIndex.isValid()) return false;

    const QSqlRecord currentRecord = m_patientModel->record(sourceIndex.row());
    if (record) *record = currentRecord;
    if (patientId) *patientId = currentRecord.value(QStringLiteral("ID")).toString();
    return true;
}

void MainWindow::editPatient()
{
    QSqlRecord record;
    QString patientId;
    if (!selectedPatientRecord(&record, &patientId)) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一条患者记录。"));
        return;
    }
    if (!submitPendingChanges()) return;

    QSqlQuery currentRecordQuery(m_database->database());
    currentRecordQuery.prepare(QStringLiteral("SELECT * FROM Patient WHERE ID = ?"));
    currentRecordQuery.addBindValue(patientId);
    if (!currentRecordQuery.exec() || !currentRecordQuery.next()) {
        showDatabaseError(QStringLiteral("读取待修改患者失败"), currentRecordQuery.lastError().text());
        return;
    }
    record = currentRecordQuery.record();

    PatientDialog dialog(this, record);
    if (dialog.exec() != QDialog::Accepted) return;

    QSqlQuery query(m_database->database());
    query.prepare(QStringLiteral(
        "UPDATE Patient SET ID_CARD=:card, NAME=:name, SEX=:sex, DOB=:dob, "
        "HEIGHT=:height, WEIGHT=:weight, MOBILEPHONE=:phone, AGE=:age WHERE ID=:id"));
    query.bindValue(QStringLiteral(":card"), dialog.idCard());
    query.bindValue(QStringLiteral(":name"), dialog.patientName());
    query.bindValue(QStringLiteral(":sex"), dialog.sex());
    query.bindValue(QStringLiteral(":dob"), dialog.dob());
    query.bindValue(QStringLiteral(":height"), dialog.height());
    query.bindValue(QStringLiteral(":weight"), dialog.weight());
    query.bindValue(QStringLiteral(":phone"), dialog.mobilePhone());
    query.bindValue(QStringLiteral(":age"), dialog.age());
    query.bindValue(QStringLiteral(":id"), patientId);

    if (!query.exec()) {
        showDatabaseError(QStringLiteral("修改患者失败（身份证号可能重复）"), query.lastError().text());
        return;
    }
    m_database->addHistory(m_currentUserId, QStringLiteral("修改患者：%1").arg(dialog.patientName()));
    refreshPatients();
    statusBar()->showMessage(QStringLiteral("患者信息修改成功，列表已刷新。"), 4000);
}

void MainWindow::deletePatient()
{
    QSqlRecord record;
    QString patientId;
    if (!selectedPatientRecord(&record, &patientId)) {
        QMessageBox::information(this, QStringLiteral("提示"), QStringLiteral("请先选择一条患者记录。"));
        return;
    }
    if (!submitPendingChanges()) return;

    QSqlQuery currentRecordQuery(m_database->database());
    currentRecordQuery.prepare(QStringLiteral("SELECT NAME FROM Patient WHERE ID = ?"));
    currentRecordQuery.addBindValue(patientId);
    if (!currentRecordQuery.exec() || !currentRecordQuery.next()) {
        showDatabaseError(QStringLiteral("读取待删除患者失败"), currentRecordQuery.lastError().text());
        return;
    }
    const QString patientName = currentRecordQuery.value(0).toString();
    const auto answer = QMessageBox::question(
        this, QStringLiteral("确认删除"),
        QStringLiteral("确定删除患者“%1”吗？该操作不可撤销。" ).arg(patientName),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes) return;

    QSqlQuery query(m_database->database());
    query.prepare(QStringLiteral("DELETE FROM Patient WHERE ID = ?"));
    query.addBindValue(patientId);
    if (!query.exec()) {
        showDatabaseError(QStringLiteral("删除患者失败"), query.lastError().text());
        return;
    }
    m_database->addHistory(m_currentUserId, QStringLiteral("删除患者：%1").arg(patientName));
    refreshPatients();
    statusBar()->showMessage(QStringLiteral("患者记录已删除，列表已刷新。"), 4000);
}

bool MainWindow::submitPendingChanges()
{
    if (!m_patientModel || !m_patientModel->isDirty())
        return true;
    if (!m_patientModel->submitAll()) {
        const QString error = m_patientModel->lastError().text();
        m_patientModel->revertAll();
        showDatabaseError(QStringLiteral("保存表格修改失败，未提交的修改已撤销"), error);
        return false;
    }
    m_database->addHistory(m_currentUserId, QStringLiteral("通过 TableView 保存患者字段修改"));
    m_patientModel->select();
    updatePatientCount();
    return true;
}

void MainWindow::saveTableChanges()
{
    if (submitPendingChanges())
        statusBar()->showMessage(QStringLiteral("表格修改已保存到数据库。"), 4000);
}

void MainWindow::refreshPatients()
{
    if (!m_patientModel) return;
    if (m_patientModel->isDirty()) {
        const auto answer = QMessageBox::question(
            this, QStringLiteral("存在未保存修改"),
            QStringLiteral("表格中存在尚未保存的修改，是否先保存？选择“否”将放弃这些修改。"),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, QMessageBox::Yes);
        if (answer == QMessageBox::Cancel) return;
        if (answer == QMessageBox::Yes && !submitPendingChanges()) return;
        if (answer == QMessageBox::No) m_patientModel->revertAll();
    }
    if (!m_patientModel->select()) {
        showDatabaseError(QStringLiteral("刷新患者列表失败"), m_patientModel->lastError().text());
        return;
    }
    if (m_proxyModel) m_proxyModel->invalidate();
    updatePatientCount();
}

void MainWindow::updatePatientCount()
{
    if (!m_patientCountLabel || !m_proxyModel) return;
    const int count = m_proxyModel->rowCount();
    if (count == 0) {
        m_patientCountLabel->setText(QStringLiteral("未找到符合条件的患者记录（共 0 条）"));
    } else {
        m_patientCountLabel->setText(QStringLiteral("当前显示 %1 条患者记录").arg(count));
    }
}

void MainWindow::showDatabaseError(const QString &operation, const QString &detail)
{
    QMessageBox::warning(this, operation, operation + QStringLiteral("：\n") + detail);
}
