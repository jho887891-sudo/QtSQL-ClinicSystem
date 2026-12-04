#include "patientdialog.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QVBoxLayout>

PatientDialog::PatientDialog(QWidget *parent, const QSqlRecord &record)
    : QDialog(parent),
      m_idCardEdit(new QLineEdit(this)),
      m_nameEdit(new QLineEdit(this)),
      m_sexCombo(new QComboBox(this)),
      m_dobEdit(new QDateEdit(this)),
      m_heightSpin(new QDoubleSpinBox(this)),
      m_weightSpin(new QDoubleSpinBox(this)),
      m_phoneEdit(new QLineEdit(this))
{
    const bool editing = record.isEmpty() == false;
    setWindowTitle(editing ? QStringLiteral("修改患者信息") : QStringLiteral("新增患者信息"));
    setMinimumWidth(420);

    m_idCardEdit->setMaxLength(32);
    m_nameEdit->setMaxLength(40);
    m_phoneEdit->setMaxLength(24);
    m_sexCombo->addItem(QStringLiteral("男"), 0);
    m_sexCombo->addItem(QStringLiteral("女"), 1);

    m_dobEdit->setCalendarPopup(true);
    m_dobEdit->setDisplayFormat(QStringLiteral("yyyy-MM-dd"));
    m_dobEdit->setDateRange(QDate(1900, 1, 1), QDate::currentDate());
    m_dobEdit->setDate(QDate(1995, 1, 1));

    m_heightSpin->setRange(0.0, 250.0);
    m_heightSpin->setDecimals(1);
    m_heightSpin->setSuffix(QStringLiteral(" cm"));
    m_weightSpin->setRange(0.0, 300.0);
    m_weightSpin->setDecimals(1);
    m_weightSpin->setSuffix(QStringLiteral(" kg"));

    auto *form = new QFormLayout;
    form->addRow(QStringLiteral("身份证号："), m_idCardEdit);
    form->addRow(QStringLiteral("患者姓名："), m_nameEdit);
    form->addRow(QStringLiteral("性别："), m_sexCombo);
    form->addRow(QStringLiteral("出生日期："), m_dobEdit);
    form->addRow(QStringLiteral("身高："), m_heightSpin);
    form->addRow(QStringLiteral("体重："), m_weightSpin);
    form->addRow(QStringLiteral("联系电话："), m_phoneEdit);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &PatientDialog::validateAndAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    if (editing) {
        m_idCardEdit->setText(record.value(QStringLiteral("ID_CARD")).toString());
        m_nameEdit->setText(record.value(QStringLiteral("NAME")).toString());
        m_sexCombo->setCurrentIndex(m_sexCombo->findData(record.value(QStringLiteral("SEX")).toInt()));
        const QDate date = QDate::fromString(record.value(QStringLiteral("DOB")).toString(), Qt::ISODate);
        if (date.isValid()) m_dobEdit->setDate(date);
        m_heightSpin->setValue(record.value(QStringLiteral("HEIGHT")).toDouble());
        m_weightSpin->setValue(record.value(QStringLiteral("WEIGHT")).toDouble());
        m_phoneEdit->setText(record.value(QStringLiteral("MOBILEPHONE")).toString());
    }
}

void PatientDialog::validateAndAccept()
{
    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("信息不完整"), QStringLiteral("患者姓名不能为空。"));
        m_nameEdit->setFocus();
        return;
    }
    if (m_idCardEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("信息不完整"), QStringLiteral("身份证号不能为空。"));
        m_idCardEdit->setFocus();
        return;
    }
    if (m_dobEdit->date() > QDate::currentDate()) {
        QMessageBox::warning(this, QStringLiteral("日期错误"), QStringLiteral("出生日期不能晚于今天。"));
        return;
    }
    accept();
}

QString PatientDialog::idCard() const { return m_idCardEdit->text().trimmed(); }
QString PatientDialog::patientName() const { return m_nameEdit->text().trimmed(); }
int PatientDialog::sex() const { return m_sexCombo->currentData().toInt(); }
QString PatientDialog::dob() const { return m_dobEdit->date().toString(Qt::ISODate); }
double PatientDialog::height() const { return m_heightSpin->value(); }
double PatientDialog::weight() const { return m_weightSpin->value(); }
QString PatientDialog::mobilePhone() const { return m_phoneEdit->text().trimmed(); }

int PatientDialog::age() const
{
    const QDate today = QDate::currentDate();
    const QDate birth = m_dobEdit->date();
    int result = today.year() - birth.year();
    if (today.month() < birth.month() || (today.month() == birth.month() && today.day() < birth.day()))
        --result;
    return result;
}
