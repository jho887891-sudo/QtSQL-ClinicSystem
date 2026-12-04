#include "sexdelegate.h"

#include <QComboBox>

SexDelegate::SexDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *SexDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &,
                                   const QModelIndex &) const
{
    auto *editor = new QComboBox(parent);
    editor->addItem(QStringLiteral("男"), 0);
    editor->addItem(QStringLiteral("女"), 1);
    return editor;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo) return;
    const int value = index.data(Qt::EditRole).toInt();
    combo->setCurrentIndex(combo->findData(value));
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo) return;
    model->setData(index, combo->currentData(), Qt::EditRole);
}

QString SexDelegate::displayText(const QVariant &value, const QLocale &) const
{
    return value.toInt() == 0 ? QStringLiteral("男") : QStringLiteral("女");
}
