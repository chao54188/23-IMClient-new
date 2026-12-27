#include "frienditem.h"
#include "def/def.h"
#include "ui_frienditem.h"
#include<QBitmap>
#include<QTime>
FriendItem::FriendItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FriendItem),m_pChat(new ChatWidget)
{
    ui->setupUi(this);
    connect(ui->p_img,SIGNAL(clicked()),this,SLOT(slots_showChatDialog()));
    connect(m_pChat,SIGNAL( signals_sendMsg(QString)),this,SLOT(slots_recvChatMsg(QString)));
    connect(m_pChat,SIGNAL( signals_sendFile(QString)),this,SLOT(slots_recvFileSignal(QString)));
}

FriendItem::~FriendItem()
{qDebug()<<"~FriendItem()";

    if(m_pChat)
    {
        delete m_pChat;
        m_pChat=nullptr;
    }
    delete ui;
}
void FriendItem::setFriendInfo(int imgid,int status,QString nick,QString feeling)
{
    //判断状态
    if(status==USER_STATUS_ONLINE)//彩色图
    {
         QIcon icon(QString(":/tx/%1.png").arg(imgid));
         ui->p_img->setIcon(icon);
    }
    else if(status==USER_STATUS_OFFLINE)//黑白图
    {

        QBitmap bit(QString(":/tx/%1.png").arg(imgid));
        ui->p_img->setIcon(bit);
    }
    //设置朋友的昵称签名
    ui->l_nick->setText(nick);       // 昵称显示到“昵称标签”（l_nick）
    ui->l_feeling->setText(feeling); // 个性签名显示到“签名标签”（l_feeling）
    //存储朋友的信息
    m_imgid=imgid;
    m_feeling=feeling;
    m_status=status;
    m_nick=nick;




}
void FriendItem::setFriendid(int friendid)

{
    m_friendId=friendid;
}
//点击朋友的头像之后，显示聊天框
void FriendItem::slots_showChatDialog()
    {//显示聊天框之前，显示与谁的聊天
    m_pChat->setWindowTitle("与"+m_nick+"的聊天");
        //显示聊天对话框

        m_pChat->show();
    }

    void FriendItem::slots_recvChatMsg(QString msg)
    {//附加一个id参数，继续向上传递给MainWidgt
        emit signals_sendMsgToMain(m_friendId,msg);    }
    void FriendItem::slots_recvFileSignal(QString filePath)
    {
        emit signals_sendFileToMain(m_friendId,filePath);
    }


    void FriendItem:: setChatInfo(QString msg)
    {QString s=QString( "<font color='gray'>"+m_nick+"[%1]"+msg+"</font>"  ).arg(QTime::currentTime().toString("hh:mm:ss"));
        m_pChat->setChatText(s);
    }

void FriendItem::setOffline()
    {
    QBitmap bit(QString(":/tx/%1.png").arg(m_imgid));
    ui->p_img->setIcon(bit);
    m_status=USER_STATUS_OFFLINE;
    }






