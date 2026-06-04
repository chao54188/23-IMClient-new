/********************************************************************************
** Form generated from reading UI file 'chatwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.2.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHATWIDGET_H
#define UI_CHATWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChatWidget
{
public:
    QTextBrowser *tb_chat_record;
    QTextEdit *te_chatmsg;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *pb_file;
    QPushButton *pushButton_2;
    QPushButton *pb_members;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pb_send;
    QPushButton *pb_clear;

    void setupUi(QWidget *ChatWidget)
    {
        if (ChatWidget->objectName().isEmpty())
            ChatWidget->setObjectName(QString::fromUtf8("ChatWidget"));
        ChatWidget->resize(492, 380);
        tb_chat_record = new QTextBrowser(ChatWidget);
        tb_chat_record->setObjectName(QString::fromUtf8("tb_chat_record"));
        tb_chat_record->setGeometry(QRect(0, 30, 471, 221));
        QFont font;
        font.setFamilies({QString::fromUtf8("\346\245\267\344\275\223")});
        font.setPointSize(11);
        tb_chat_record->setFont(font);
        te_chatmsg = new QTextEdit(ChatWidget);
        te_chatmsg->setObjectName(QString::fromUtf8("te_chatmsg"));
        te_chatmsg->setGeometry(QRect(10, 270, 471, 61));
        te_chatmsg->setFont(font);
        layoutWidget = new QWidget(ChatWidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(0, 250, 250, 19));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pb_file = new QPushButton(layoutWidget);
        pb_file->setObjectName(QString::fromUtf8("pb_file"));
        pb_file->setFont(font);

        horizontalLayout->addWidget(pb_file);

        pushButton_2 = new QPushButton(layoutWidget);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setFont(font);

        horizontalLayout->addWidget(pushButton_2);

        pb_members = new QPushButton(layoutWidget);
        pb_members->setObjectName(QString::fromUtf8("pb_members"));
        pb_members->setFont(font);

        horizontalLayout->addWidget(pb_members);

        layoutWidget1 = new QWidget(ChatWidget);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(300, 340, 166, 19));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget1);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        pb_send = new QPushButton(layoutWidget1);
        pb_send->setObjectName(QString::fromUtf8("pb_send"));
        pb_send->setFont(font);

        horizontalLayout_2->addWidget(pb_send);

        pb_clear = new QPushButton(layoutWidget1);
        pb_clear->setObjectName(QString::fromUtf8("pb_clear"));
        pb_clear->setFont(font);

        horizontalLayout_2->addWidget(pb_clear);


        retranslateUi(ChatWidget);

        QMetaObject::connectSlotsByName(ChatWidget);
    } // setupUi

    void retranslateUi(QWidget *ChatWidget)
    {
        ChatWidget->setWindowTitle(QCoreApplication::translate("ChatWidget", "Form", nullptr));
        pb_file->setText(QCoreApplication::translate("ChatWidget", "\346\226\207\344\273\266\344\274\240\350\276\223", nullptr));
        pushButton_2->setText(QCoreApplication::translate("ChatWidget", "\350\241\250\346\203\205", nullptr));
        pb_members->setText(QCoreApplication::translate("ChatWidget", "\347\276\244\346\210\220\345\221\230", nullptr));
        pb_send->setText(QCoreApplication::translate("ChatWidget", "\345\217\221\351\200\201", nullptr));
        pb_clear->setText(QCoreApplication::translate("ChatWidget", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatWidget: public Ui_ChatWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHATWIDGET_H
