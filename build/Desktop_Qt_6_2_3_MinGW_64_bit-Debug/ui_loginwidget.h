/********************************************************************************
** Form generated from reading UI file 'loginwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.2.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWIDGET_H
#define UI_LOGINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWidget
{
public:
    QLabel *label;
    QTabWidget *tabWidget;
    QWidget *tab_login;
    QWidget *layoutWidget;
    QGridLayout *gridLayout_2;
    QLabel *l_tel;
    QLineEdit *le_tel;
    QLabel *l_pass;
    QLineEdit *le_pass;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout;
    QPushButton *pb_login;
    QSpacerItem *horizontalSpacer;
    QPushButton *pb_clear;
    QWidget *tab_register;
    QWidget *layoutWidget2;
    QGridLayout *gridLayout_3;
    QLabel *l_register_nick;
    QLineEdit *le_register_nick;
    QLabel *l_register_tel;
    QLineEdit *le_register_tel;
    QLabel *l_register_pass;
    QLineEdit *le_register_pass;
    QLabel *l_register_pass_again;
    QLineEdit *le_register_pass_again;
    QWidget *layoutWidget3;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *pb_register;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *pb_register_clear;

    void setupUi(QWidget *LoginWidget)
    {
        if (LoginWidget->objectName().isEmpty())
            LoginWidget->setObjectName(QString::fromUtf8("LoginWidget"));
        LoginWidget->resize(481, 381);
        label = new QLabel(LoginWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(0, 0, 231, 381));
        label->setPixmap(QPixmap(QString::fromUtf8(":/images/login.png")));
        label->setScaledContents(true);
        tabWidget = new QTabWidget(LoginWidget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(230, 0, 251, 381));
        QFont font;
        font.setFamilies({QString::fromUtf8("\345\215\216\346\226\207\346\245\267\344\275\223")});
        font.setPointSize(11);
        tabWidget->setFont(font);
        tab_login = new QWidget();
        tab_login->setObjectName(QString::fromUtf8("tab_login"));
        layoutWidget = new QWidget(tab_login);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(20, 70, 201, 61));
        gridLayout_2 = new QGridLayout(layoutWidget);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        l_tel = new QLabel(layoutWidget);
        l_tel->setObjectName(QString::fromUtf8("l_tel"));
        l_tel->setFont(font);

        gridLayout_2->addWidget(l_tel, 0, 0, 1, 1);

        le_tel = new QLineEdit(layoutWidget);
        le_tel->setObjectName(QString::fromUtf8("le_tel"));

        gridLayout_2->addWidget(le_tel, 0, 1, 1, 1);

        l_pass = new QLabel(layoutWidget);
        l_pass->setObjectName(QString::fromUtf8("l_pass"));
        l_pass->setFont(font);

        gridLayout_2->addWidget(l_pass, 1, 0, 1, 1);

        le_pass = new QLineEdit(layoutWidget);
        le_pass->setObjectName(QString::fromUtf8("le_pass"));
        le_pass->setEchoMode(QLineEdit::Password);

        gridLayout_2->addWidget(le_pass, 1, 1, 1, 1);

        layoutWidget1 = new QWidget(tab_login);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(20, 210, 201, 22));
        horizontalLayout = new QHBoxLayout(layoutWidget1);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pb_login = new QPushButton(layoutWidget1);
        pb_login->setObjectName(QString::fromUtf8("pb_login"));
        pb_login->setFont(font);

        horizontalLayout->addWidget(pb_login);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pb_clear = new QPushButton(layoutWidget1);
        pb_clear->setObjectName(QString::fromUtf8("pb_clear"));
        pb_clear->setFont(font);

        horizontalLayout->addWidget(pb_clear);

        tabWidget->addTab(tab_login, QString());
        tab_register = new QWidget();
        tab_register->setObjectName(QString::fromUtf8("tab_register"));
        layoutWidget2 = new QWidget(tab_register);
        layoutWidget2->setObjectName(QString::fromUtf8("layoutWidget2"));
        layoutWidget2->setGeometry(QRect(20, 40, 201, 131));
        gridLayout_3 = new QGridLayout(layoutWidget2);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(0, 0, 0, 0);
        l_register_nick = new QLabel(layoutWidget2);
        l_register_nick->setObjectName(QString::fromUtf8("l_register_nick"));

        gridLayout_3->addWidget(l_register_nick, 0, 0, 1, 1);

        le_register_nick = new QLineEdit(layoutWidget2);
        le_register_nick->setObjectName(QString::fromUtf8("le_register_nick"));

        gridLayout_3->addWidget(le_register_nick, 0, 1, 1, 1);

        l_register_tel = new QLabel(layoutWidget2);
        l_register_tel->setObjectName(QString::fromUtf8("l_register_tel"));

        gridLayout_3->addWidget(l_register_tel, 1, 0, 1, 1);

        le_register_tel = new QLineEdit(layoutWidget2);
        le_register_tel->setObjectName(QString::fromUtf8("le_register_tel"));

        gridLayout_3->addWidget(le_register_tel, 1, 1, 1, 1);

        l_register_pass = new QLabel(layoutWidget2);
        l_register_pass->setObjectName(QString::fromUtf8("l_register_pass"));

        gridLayout_3->addWidget(l_register_pass, 2, 0, 1, 1);

        le_register_pass = new QLineEdit(layoutWidget2);
        le_register_pass->setObjectName(QString::fromUtf8("le_register_pass"));
        le_register_pass->setEchoMode(QLineEdit::Password);

        gridLayout_3->addWidget(le_register_pass, 2, 1, 1, 1);

        l_register_pass_again = new QLabel(layoutWidget2);
        l_register_pass_again->setObjectName(QString::fromUtf8("l_register_pass_again"));

        gridLayout_3->addWidget(l_register_pass_again, 3, 0, 1, 1);

        le_register_pass_again = new QLineEdit(layoutWidget2);
        le_register_pass_again->setObjectName(QString::fromUtf8("le_register_pass_again"));
        le_register_pass_again->setEchoMode(QLineEdit::Password);

        gridLayout_3->addWidget(le_register_pass_again, 3, 1, 1, 1);

        layoutWidget3 = new QWidget(tab_register);
        layoutWidget3->setObjectName(QString::fromUtf8("layoutWidget3"));
        layoutWidget3->setGeometry(QRect(30, 230, 178, 25));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget3);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        pb_register = new QPushButton(layoutWidget3);
        pb_register->setObjectName(QString::fromUtf8("pb_register"));

        horizontalLayout_2->addWidget(pb_register);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        pb_register_clear = new QPushButton(layoutWidget3);
        pb_register_clear->setObjectName(QString::fromUtf8("pb_register_clear"));

        horizontalLayout_2->addWidget(pb_register_clear);

        tabWidget->addTab(tab_register, QString());

        retranslateUi(LoginWidget);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(LoginWidget);
    } // setupUi

    void retranslateUi(QWidget *LoginWidget)
    {
        LoginWidget->setWindowTitle(QCoreApplication::translate("LoginWidget", "LoginWidget", nullptr));
        label->setText(QString());
        l_tel->setText(QCoreApplication::translate("LoginWidget", "\346\211\213\346\234\272\345\217\267", nullptr));
        le_tel->setText(QCoreApplication::translate("LoginWidget", "12345678909", nullptr));
        l_pass->setText(QCoreApplication::translate("LoginWidget", "\345\257\206\347\240\201", nullptr));
        le_pass->setText(QCoreApplication::translate("LoginWidget", "123", nullptr));
        pb_login->setText(QCoreApplication::translate("LoginWidget", "\347\231\273\345\275\225", nullptr));
        pb_clear->setText(QCoreApplication::translate("LoginWidget", "\346\270\205\347\251\272", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_login), QCoreApplication::translate("LoginWidget", "\347\231\273\345\275\225", nullptr));
        l_register_nick->setText(QCoreApplication::translate("LoginWidget", "\346\230\265\347\247\260", nullptr));
        l_register_tel->setText(QCoreApplication::translate("LoginWidget", "\346\211\213\346\234\272\345\217\267", nullptr));
        l_register_pass->setText(QCoreApplication::translate("LoginWidget", "\345\257\206\347\240\201", nullptr));
        l_register_pass_again->setText(QCoreApplication::translate("LoginWidget", "\347\241\256\350\256\244\345\257\206\347\240\201", nullptr));
        pb_register->setText(QCoreApplication::translate("LoginWidget", "\346\263\250\345\206\214", nullptr));
        pb_register_clear->setText(QCoreApplication::translate("LoginWidget", "\346\270\205\347\251\272", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_register), QCoreApplication::translate("LoginWidget", "\346\263\250\345\206\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWidget: public Ui_LoginWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWIDGET_H
