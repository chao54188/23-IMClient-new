/********************************************************************************
** Form generated from reading UI file 'frienditem.ui'
**
** Created by: Qt User Interface Compiler version 6.2.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRIENDITEM_H
#define UI_FRIENDITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FriendItem
{
public:
    QPushButton *p_img;
    QLabel *l_feeling;
    QLabel *l_nick;

    void setupUi(QWidget *FriendItem)
    {
        if (FriendItem->objectName().isEmpty())
            FriendItem->setObjectName(QString::fromUtf8("FriendItem"));
        FriendItem->resize(281, 43);
        p_img = new QPushButton(FriendItem);
        p_img->setObjectName(QString::fromUtf8("p_img"));
        p_img->setGeometry(QRect(20, 0, 41, 41));
        p_img->setIconSize(QSize(41, 41));
        l_feeling = new QLabel(FriendItem);
        l_feeling->setObjectName(QString::fromUtf8("l_feeling"));
        l_feeling->setGeometry(QRect(70, 20, 201, 21));
        QFont font;
        font.setPointSize(9);
        l_feeling->setFont(font);
        l_nick = new QLabel(FriendItem);
        l_nick->setObjectName(QString::fromUtf8("l_nick"));
        l_nick->setGeometry(QRect(70, 0, 191, 21));
        QFont font1;
        font1.setPointSize(11);
        l_nick->setFont(font1);

        retranslateUi(FriendItem);

        QMetaObject::connectSlotsByName(FriendItem);
    } // setupUi

    void retranslateUi(QWidget *FriendItem)
    {
        FriendItem->setWindowTitle(QCoreApplication::translate("FriendItem", "Form", nullptr));
        p_img->setText(QString());
        l_feeling->setText(QString());
        l_nick->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class FriendItem: public Ui_FriendItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRIENDITEM_H
