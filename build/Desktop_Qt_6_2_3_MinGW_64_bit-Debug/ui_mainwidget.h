/********************************************************************************
** Form generated from reading UI file 'mainwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.2.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWIDGET_H
#define UI_MAINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWidget
{
public:
    QPushButton *pb_img;
    QTabWidget *tabWidget;
    QWidget *tab_space;
    QWidget *tab_friend;
    QListWidget *lw_friendlist;
    QWidget *tab_msg;
    QListWidget *lw_grouplist;
    QWidget *layoutWidget;
    QVBoxLayout *verticalLayout;
    QLabel *l_nick;
    QLineEdit *le_feeling;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout;
    QPushButton *pb_menu;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton_2;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *pb_groupMenu;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *pushButton_4;

    void setupUi(QWidget *MainWidget)
    {
        if (MainWidget->objectName().isEmpty())
            MainWidget->setObjectName(QString::fromUtf8("MainWidget"));
        MainWidget->resize(277, 431);
        pb_img = new QPushButton(MainWidget);
        pb_img->setObjectName(QString::fromUtf8("pb_img"));
        pb_img->setGeometry(QRect(20, 10, 51, 51));
        pb_img->setIconSize(QSize(51, 51));
        tabWidget = new QTabWidget(MainWidget);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setGeometry(QRect(0, 80, 271, 301));
        tab_space = new QWidget();
        tab_space->setObjectName(QString::fromUtf8("tab_space"));
        tabWidget->addTab(tab_space, QString());
        tab_friend = new QWidget();
        tab_friend->setObjectName(QString::fromUtf8("tab_friend"));
        lw_friendlist = new QListWidget(tab_friend);
        lw_friendlist->setObjectName(QString::fromUtf8("lw_friendlist"));
        lw_friendlist->setGeometry(QRect(0, 0, 271, 281));
        tabWidget->addTab(tab_friend, QString());
        tab_msg = new QWidget();
        tab_msg->setObjectName(QString::fromUtf8("tab_msg"));
        lw_grouplist = new QListWidget(tab_msg);
        lw_grouplist->setObjectName(QString::fromUtf8("lw_grouplist"));
        lw_grouplist->setGeometry(QRect(0, 0, 271, 281));
        tabWidget->addTab(tab_msg, QString());
        layoutWidget = new QWidget(MainWidget);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(90, 10, 161, 41));
        verticalLayout = new QVBoxLayout(layoutWidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        l_nick = new QLabel(layoutWidget);
        l_nick->setObjectName(QString::fromUtf8("l_nick"));
        QFont font;
        font.setFamilies({QString::fromUtf8("\345\215\216\346\226\207\350\241\214\346\245\267")});
        font.setPointSize(12);
        l_nick->setFont(font);

        verticalLayout->addWidget(l_nick);

        le_feeling = new QLineEdit(layoutWidget);
        le_feeling->setObjectName(QString::fromUtf8("le_feeling"));
        le_feeling->setEnabled(false);

        verticalLayout->addWidget(le_feeling);

        layoutWidget1 = new QWidget(MainWidget);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(20, 390, 250, 22));
        horizontalLayout = new QHBoxLayout(layoutWidget1);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        pb_menu = new QPushButton(layoutWidget1);
        pb_menu->setObjectName(QString::fromUtf8("pb_menu"));

        horizontalLayout->addWidget(pb_menu);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton_2 = new QPushButton(layoutWidget1);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));

        horizontalLayout->addWidget(pushButton_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);

        pb_groupMenu = new QPushButton(layoutWidget1);
        pb_groupMenu->setObjectName(QString::fromUtf8("pb_groupMenu"));

        horizontalLayout->addWidget(pb_groupMenu);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);

        pushButton_4 = new QPushButton(layoutWidget1);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));

        horizontalLayout->addWidget(pushButton_4);


        retranslateUi(MainWidget);

        tabWidget->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(MainWidget);
    } // setupUi

    void retranslateUi(QWidget *MainWidget)
    {
        MainWidget->setWindowTitle(QCoreApplication::translate("MainWidget", "Form", nullptr));
        pb_img->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tab_space), QCoreApplication::translate("MainWidget", "\347\251\272\351\227\264", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_friend), QCoreApplication::translate("MainWidget", "\346\234\213\345\217\213", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_msg), QCoreApplication::translate("MainWidget", "\347\276\244\350\201\212", nullptr));
        l_nick->setText(QCoreApplication::translate("MainWidget", "\345\267\245\350\241\214\345\273\272\350\241\214v\345\217\202\345\212\240", nullptr));
        pb_menu->setText(QCoreApplication::translate("MainWidget", "\350\217\234\345\215\225", nullptr));
        pushButton_2->setText(QString());
#if QT_CONFIG(tooltip)
        pushButton_2->setToolTip(QCoreApplication::translate("MainWidget", "\346\211\223\345\274\200\345\267\262\346\216\245\346\224\266\346\226\207\344\273\266\347\233\256\345\275\225", nullptr));
#endif // QT_CONFIG(tooltip)
        pb_groupMenu->setText(QCoreApplication::translate("MainWidget", "\347\276\244\350\201\212", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWidget", "\345\212\237\350\203\2753 ", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWidget: public Ui_MainWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWIDGET_H
