#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QSqlRecord>

class QLineEdit;
class QComboBox;
class QDateEdit;
class QDoubleSpinBox;

class PatientDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PatientDialog(QWidget *parent = nullptr, const QSqlRecord &record = QSqlRecord());

    QString idCard() const;
    QString patientName() const;
    int sex() const;
    QString dob() const;
    double height() const;
    double weight() const;
    QString mobilePhone() const;
    int age() const;

private slots:
    void validateAndAccept();

private:
    QLineEdit *m_idCardEdit;
    QLineEdit *m_nameEdit;
    QComboBox *m_sexCombo;
    QDateEdit *m_dobEdit;
    QDoubleSpinBox *m_heightSpin;
    QDoubleSpinBox *m_weightSpin;
    QLineEdit *m_phoneEdit;
};

#endif // PATIENTDIALOG_H
