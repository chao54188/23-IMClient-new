#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class LoginWidget;
}
QT_END_NAMESPACE

class LoginWidget : public QWidget
{
    Q_OBJECT

public:
    LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();

private:
    Ui::LoginWidget *ui;

public slots:
    //注册界面的槽
    void slots_register();
    void slots_register_clear();
//登录界面的槽
    void slots_login();
    void slots_login_clear();
signals:

    //发射注册信息的信号
    void signals_sendRegister(QString,QString,QString);
    //发射登录信息的信号
    void signals_sendLogin(QString,QString);
    //通知kernel退出，回收资源
    void signals_quit();
public://重写的虚函数，事件处理
    virtual void closeEvent(QCloseEvent*event)override;


};

#endif // LOGINWIDGET_H

