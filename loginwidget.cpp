#include "loginwidget.h"
#include "./ui_loginwidget.h"
#include<QMessageBox>
#include<QMessageBox>
#include<QDebug>
#include<QWidget>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    //绑定注册的信号与槽

    connect(ui->pb_register, SIGNAL(clicked()), this, SLOT(slots_register()));
    connect(ui->pb_register_clear, SIGNAL(clicked()), this, SLOT(slots_register_clear()));
    //绑定登录的信号与槽

    connect(ui->pb_login, SIGNAL(clicked()), this, SLOT(slots_login()));
    connect(ui->pb_clear, SIGNAL(clicked()), this, SLOT(slots_login_clear()));

    //设置窗口标题

}

LoginWidget::~LoginWidget()
{
    delete ui;
    qDebug()<<"LoginWidget()";
}

//点击注册按钮，触发
void LoginWidget::slots_register()
{//获取所有的注册信息

    QString nick=       ui->le_register_nick->text();
    QString tel=        ui->le_register_tel->text();
    QString pass=       ui->le_register_pass->text();
    QString pass_again= ui->le_register_pass_again->text();

    //判空

    if(nick.isEmpty()||tel.isEmpty()||pass.isEmpty()||pass_again.isEmpty())
    {
        QMessageBox::warning(this,"警告","注册信息不能为空");
        return ;
    }

    //手机号，校验长度
    if(tel.size()!=11)
    {
        QMessageBox::warning(this,"警告","电话号码长度太短");
        return ;
    }

    //检验手机号是否是数字
    for(int i=0;i<11;i++)
    {
        if(tel[i]<'0'||tel[i]>'9')
        {
            QMessageBox::warning(this,"警告","电话号码含有非法字符");
            return ;
        }
    }

    if(pass!=pass_again)
    {
        QMessageBox::warning(this,"警告","两次输入的密码不一致");
        return ;
    }
//todo：将注册表信息全部发出去
    emit signals_sendRegister(nick,tel,pass);

}

//注册清空触发
void LoginWidget::slots_register_clear(){
    ui->le_register_nick->clear();
    ui->le_register_tel->clear();
    ui->le_register_pass->clear();
    ui->le_register_pass_again->clear();
}
void LoginWidget::slots_login(){
    //获取所有的登录信息

    QString tel=ui->le_tel->text();
    QString pass=ui->le_pass->text();

    //判断空

    if(tel.isEmpty()||pass.isEmpty())
    {
        QMessageBox::warning(this,"警告","登录信息不能为空");
        return ;
    }
    //手机号，校验长度
    if(tel.size()!=11)
    {
        QMessageBox::warning(this,"警告","电话号码长度太短");
        return ;
    }

    //检验手机号是否是数字
    for(int i=0;i<11;i++)
    {
        if(tel[i]<'0'||tel[i]>'9')
        {
            QMessageBox::warning(this,"警告","电话号码含有非法字符");
            return ;
        }
    }

    //todo:将登陆信息发送出去
    emit signals_sendLogin(tel,pass);



}
void LoginWidget::slots_login_clear(){
    ui->le_pass->clear();
    ui->le_tel->clear();
}

void LoginWidget::closeEvent(QCloseEvent*event){
    //通知kernel,程序退出了
    emit signals_quit();
}
