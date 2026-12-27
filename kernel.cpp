#include "kernel.h"

#include<QDebug>
#include<QMessageBox>
#include<QFileInfo>
#include<QDateTime>
#include<QDesktopServices>
#include<QUrl>
#include<QPushButton>

#include "def/def.h"
#include "./mediator/INetMediator.h"
#include "mediator/TcpClientMediator.h"

#define SENDDATATOCLIENT(PTOT_TYEE,PROT_NAME)\
{int size=sizeof(PTOT_TYEE);\
char* pbuf=new  char[size];\
memcpy(pbuf,&PROT_NAME,size);/*内存的拷贝*/\
emit signals_sendDataToClient(pbuf,size,0);}





Kernel::Kernel(QObject *parent)
    : QObject{parent},m_login(new LoginWidget),m_pmainWidget(new MainWidget)
{
    qDebug()<<__func__;
    //显示登录框
    m_login->show();
    //绑定注册回复处理函数
    m_dealFunarr[DEF_PROT_REGISTER_RS-DEF_PROT_BASE]=&Kernel::dealProtRegisterRs;
    //绑定登录回复处理函数
    m_dealFunarr[DEF_PROT_LOGIN_RS-DEF_PROT_BASE]=&Kernel::dealProtLoginRs;

    m_dealFunarr[DEF_PROT_FRIENG_INFO-DEF_PROT_BASE]=&Kernel::dealProtFriendInfo;
    m_dealFunarr[DEF_PROT_CHAT_INFO_RS-DEF_PROT_BASE]=&Kernel::dealProtChatInfoRs;
    m_dealFunarr[DEF_PROT_CHAT_INFO_RQ-DEF_PROT_BASE]=&Kernel::dealProtChatInfoRq;
    m_dealFunarr[DEF_PROT_ADD_FRIEND_RS-DEF_PROT_BASE]=&Kernel::dealProtAddFriendRs;
    m_dealFunarr[DEF_PROT_ADD_FRIEND_RQ-DEF_PROT_BASE]=&Kernel::dealProtAddFriendRq;
    m_dealFunarr[DEF_PROT_FRIEND_OFFLINE-DEF_PROT_BASE]=&Kernel::dealProtAddFriendOffline;
    m_dealFunarr[DEF_PROT_DELETE_FRIEND_RS-DEF_PROT_BASE]=&Kernel::dealProtDeleteFriendRs;
    m_dealFunarr[DEF_PROT_FILE_TRANSFER_RQ-DEF_PROT_BASE]=&Kernel::dealProtFileTransferRq;
    m_dealFunarr[DEF_PROT_FILE_TRANSFER_RS-DEF_PROT_BASE]=&Kernel::dealProtFileTransferRs;
    m_dealFunarr[DEF_PROT_FILE_DATA-DEF_PROT_BASE]=&Kernel::dealProtFileData;
    m_dealFunarr[DEF_PROT_FILE_TRANSFER_END-DEF_PROT_BASE]=&Kernel::dealProtFileTransferEnd;
    m_dealFunarr[DEF_PROT_GROUP_CREATE_RS-DEF_PROT_BASE]=&Kernel::dealProtGroupCreateRs;
    m_dealFunarr[DEF_PROT_GROUP_LIST-DEF_PROT_BASE]=&Kernel::dealProtGroupList;
    m_dealFunarr[DEF_PROT_GROUP_MSG_RQ-DEF_PROT_BASE]=&Kernel::dealProtGroupMsgRq;
    m_dealFunarr[DEF_PROT_GROUP_MSG_RS-DEF_PROT_BASE]=&Kernel::dealProtGroupMsgRs;
    m_dealFunarr[DEF_PROT_GROUP_MEMBER_INFO-DEF_PROT_BASE]=&Kernel::dealProtGroupMemberInfo;
    m_dealFunarr[DEF_PROT_GROUP_FILE_TRANSFER_RQ-DEF_PROT_BASE]=&Kernel::dealProtGroupFileTransferRq;
    //connect(this,SIGNAL(signals_sendDataToClient(char*,int ,unsigned long)),this ,SLOT(slots_recvServerData(char*,int ,unsigned long)));


    //登录和绑定注册kernel的注册登录信息
    connect(m_login,SIGNAL(signals_sendRegister(QString,QString,QString)),this,SLOT(slots_sendRgisterInfo(QString,QString,QString)));
    connect(m_login,SIGNAL(signals_sendLogin(QString,QString)),this,SLOT(slots_sendLoginInfo(QString,QString)));
    connect(m_login,SIGNAL(signals_quit()),this,SLOT(slots_quit()));
   // connect(this,SIGNAL(signals_sendMsgToKernal(int,QString)),this,SLOT(slot_MsgToSERVER(int,QString)));
    connect(m_pmainWidget,&MainWidget::signals_addFriend,this,&Kernel::slots_addFriend);
    connect(m_pmainWidget,&MainWidget::signals_deleteFriend,this,&Kernel::slots_deleteFriend);
    connect(m_pmainWidget,&MainWidget::signals_offLine,this,&Kernel::slots_offline);
    connect(m_pmainWidget, SIGNAL(signals_sendMsgToKernal(int,QString)),
            this, SLOT(slot_MsgToSERVER(int,QString)));
    connect(m_pmainWidget, SIGNAL(signals_sendFile(int,QString)),
            this, SLOT(slots_sendFile(int,QString)));
    connect(m_pmainWidget, SIGNAL(signals_createGroup(QString)),
            this, SLOT(slots_createGroup(QString)));
    connect(m_pmainWidget, SIGNAL(signals_joinGroup(int)),
            this, SLOT(slots_joinGroup(int)));
    connect(m_pmainWidget, SIGNAL(signals_sendGroupMsg(int,QString)),
            this, SLOT(slots_sendGroupMsg(int,QString)));
    connect(m_pmainWidget, SIGNAL(signals_requestGroupMembers(int)),
            this, SLOT(slots_requestGroupMembers(int)));
    connect(m_pmainWidget, SIGNAL(signals_sendGroupFile(int,QString)),
            this, SLOT(slots_sendGroupFile(int,QString)));

    //——————————绑定定时器相关的信号和槽——————————————————
    // connect(&m_addFriTimer,&QTimer::timeout,this,&Kernel::slots_addFriendTimer);
    // connect(&m_OnlineTimer,&QTimer::timeout,this,&Kernel::slots_FriendOnlineTimer);
    // connect(&m_OFFLine,&QTimer::timeout,this,&Kernel::slots_FriendOfflineTimer);

        // 打开客户端网络
        m_pMediator = new TcpClientMediator;
    if (!m_pMediator->openNet()) {
        QMessageBox:: about(m_login, "提示", "打开网络失败");
        exit(-1);
    }
    // 测试代码：
   // m_pMediator->sendData("hello Server", sizeof("hello Server"), 4);
    //连接处理所有接收到数据的信号和槽函数
    connect(m_pMediator,SIGNAL(signals_recvServerData(char*,int,unsigned long)),
            this,SLOT(slots_recvServerData(char*,int,unsigned long)));
    //创建接收文件目录
    QDir dir;
    dir.mkpath("received");
}

// GB2312转UTF-8
QString Kernel::gb2312ToUtf8(char *src)
{
    if (src == nullptr) return ""; // 空指针校验，防止崩溃
    return QString::fromLocal8Bit(src); // Qt6原生方法，替代QTextCodec
}

// UTF-8转GB2312
void Kernel::utf8ToGb2312(QString src, char *dst, int len)
{
    if (dst == nullptr || len <= 0) return; // 空指针/长度校验，防止越界
    QByteArray ba = src.toLocal8Bit();      // Qt6原生方法，替代QTextCodec
    strcpy_s(dst, len, ba.data());
}
//统一接受服务端所有回复的数据
void Kernel::slots_recvServerData(char*pbuf,int len,unsigned long ulong)

{
    qDebug()<<__func__;

    //解析，取协议类型
    prottype pt =*(prottype*)pbuf;
    qDebug()<<"pt:"<<pt;

    //注册回复
    // if(pt==DEF_PROT_REGISTER_RS)
    // {
    //     dealProtLoginRs();
    // }
    // //登录回复
    // else if(pt==DEF_PROT_LOGIN_RS)
    // {
    //     dealProtLoginRs();
    //m_dealFunarr[pt-DEF_PROT_BASE]==处理函数地址
    //（对象.*p)(传参)
    //（指针对象->*p）(传参)
    if(pt>=DEF_PROT_BASE)
    {

        (this->* m_dealFunarr[pt-DEF_PROT_BASE])(pbuf,len,ulong);
    }
    else
    {
        QMessageBox::information(nullptr,"警告","解析的协议类型非法");
    }

    if(pbuf)
    {
        delete []pbuf;//回收new 的数据缓冲区
    }
}

void Kernel:: dealProtRegisterRs(char*pbuf,int len,unsigned long){
     qDebug()<<__func__;
    PROT_REGISTER_RS*pRegisterRs=( PROT_REGISTER_RS*)pbuf;//强转成真正的协议类型
     if(pRegisterRs->result == REGISTER_RESULT_SUCC) {
         QMessageBox::information(nullptr,"提示","注册成功");
     } else if(pRegisterRs->result == REGISTER_RESULT_FAIL_NAME) {
         QMessageBox::information(nullptr,"提示","注册失败，昵称已被注册");
     } else if(pRegisterRs->result == REGISTER_RESULT_FAIL_TEL) {
         QMessageBox::information(nullptr,"提示","注册失败，电话号码已被注册");
     }
}

void Kernel::dealProtLoginRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_LOGIN_RS* pLoginRs=( PROT_LOGIN_RS*)pbuf;//强转成真正的协议类型
    if(pLoginRs->result==LOGIN_SUCC)//登录成功
    {
        qDebug()<<"登录成功";
        //先存储用户idsetUserId(int id)
        m_pmainWidget->setUserId(pLoginRs->userid);


        //显示主聊天窗口 show()
        m_pmainWidget->show();


        //隐藏主聊天窗口
        m_login->hide();
        //登录成功之后3秒触发
        // m_addFriTimer.start(3000);
        // m_addFriTimer.setSingleShot(true);//使得定时器单次生效

        // m_OnlineTimer.start(5000);
        // m_OnlineTimer.setSingleShot(true);

        // m_OFFLine.start(8000);
        // m_OFFLine.setSingleShot(true);
    }

    //用户不存在
    else if(pLoginRs->result==LOGIN_NOTEXIST)
    {
        QMessageBox::information(nullptr,"提示","用户不存在");
    }
    //密码错误
    else if(pLoginRs->result==LOGIN_PASSERROR)
    {
        QMessageBox::information(nullptr,"提示","密码错误");
    }


}

void Kernel::dealProtFriendInfo(char*pbuf,int len,unsigned long)

{  qDebug()<<__func__;
    PROT_FRIENG_INFO* pFriInfo=(PROT_FRIENG_INFO*)pbuf;
    // 从gb2312转utf8
    QString nick = gb2312ToUtf8(pFriInfo->nick);
    QString feeling = gb2312ToUtf8(pFriInfo->feeling);

    if (pFriInfo->userid == m_pmainWidget->getUserId()) {
        // 判断是否是自己的信息
        qDebug() << "自己的信息";
        m_pmainWidget->setUserInfo(pFriInfo->imgid, nick, feeling);
    } else {
        // 如果是朋友的信息
        qDebug() << "朋友的信息";
        m_pmainWidget->setFriendInfo(pFriInfo->userid, pFriInfo->imgid, pFriInfo->status, nick, feeling);
    }
}

void Kernel::dealProtChatInfoRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_CHAT_INFO_RS *pChatRs=(PROT_CHAT_INFO_RS*)pbuf;

        if(pChatRs->result==CHAT_RESULT_SUCC)//成功，则好友在线
        {
        m_pmainWidget->setChatInfoRs(pChatRs->myid,"已送达");

        }
       else if(pChatRs->result==CHAT_RESULT_FULL)//失败，好友离线
        {
             m_pmainWidget->setChatInfoRs(pChatRs->myid,"已离线");
        }
}

 void Kernel::dealProtChatInfoRq(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
     PROT_CHAT_INFO_RQ* pChatRq=(PROT_CHAT_INFO_RQ*)pbuf;

     m_pmainWidget->setChatInfoRs(pChatRq->myid,
        QString("<p><font size=5 color='black'>")+gb2312ToUtf8(pChatRq->msg)+"</font></p>");


}


void Kernel:: dealProtAddFriendRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;


        qDebug() << __func__;
        PROT_ADD_FRIEND_RS* pFriRs = (PROT_ADD_FRIEND_RS*)pbuf;
        QString nick = gb2312ToUtf8(pFriRs->destnick);

        if(pFriRs->result == ADDFRI_RESULT_AGREE){
            QMessageBox::information(nullptr,"提示",QString("【%1】已经同意了你的好友申请").arg(pFriRs->destnick));
        }else if(pFriRs->result == ADDFRI_RESULT_REJECT){
            QMessageBox::information(nullptr,"提示",QString("【%1】拒绝了你的好友申请").arg(pFriRs->destnick));
        }else if(pFriRs->result == ADDFRI_RESULT_OFFLINE){
            QMessageBox::information(nullptr,"提示",QString("【%1】处于离线状态，无法回复").arg(nick));
        }else if(pFriRs->result == ADDFRI_RESULT_NOEXIST){
            QMessageBox::information(nullptr,"提示",QString("【%1】不存在").arg(nick));
        }
    }

void Kernel::dealProtAddFriendRq(char*pbuf,int len,unsigned long)
    {  qDebug()<<__func__;
    PROT_ADD_FRIEND_RQ* pAddFriRq=(PROT_ADD_FRIEND_RQ*)pbuf;

        auto but=QMessageBox::information(nullptr,"提示",QString(pAddFriRq->mynick)+"请求添加好友，是否同意",QMessageBox::Yes|QMessageBox::No);
        PROT_ADD_FRIEND_RS addFriRs;


            if(but==QMessageBox::Yes)
            {
                addFriRs.result=ADDFRI_RESULT_AGREE;


            }
            else if(but==QMessageBox::No)
            {
                addFriRs.result=ADDFRI_RESULT_REJECT;
            }
            addFriRs.myid=pAddFriRq->myid;
            strcpy_s(addFriRs.mynick,30,pAddFriRq->mynick);
            addFriRs.destid=m_pmainWidget->getUserId();
            strcpy_s(addFriRs.destnick,30,m_pmainWidget->getUserNick().toStdString().c_str());

    //addFriRs发送给服务端
            m_pMediator->sendData((char*)&addFriRs,sizeof(addFriRs),6);


    }
    void Kernel::dealProtAddFriendOffline(char*pbuf,int len,unsigned long)
    {  qDebug()<<__func__;
        PROT_FRIEND_OFFLINE* pFriOff=(PROT_FRIEND_OFFLINE*)pbuf;

        m_pmainWidget->setFriOffLine( pFriOff->userid);


    }
void Kernel::dealProtDeleteFriendRs(char*pbuf,int len,unsigned long)
    {  qDebug()<<__func__;
    PROT_DELETE_FRIEND_RS* pDelRs=(PROT_DELETE_FRIEND_RS*)pbuf;
    QString nick=gb2312ToUtf8(pDelRs->frinick);
    if(pDelRs->result==DELFRI_RESULT_SUCC)
    {
        m_pmainWidget->removeFriend(pDelRs->friendid);
        QMessageBox::information(nullptr,"提示",QString("已成功删除好友【%1】").arg(nick));
    }
    else if(pDelRs->result==DELFRI_RESULT_FAIL)
    {
        QMessageBox::information(nullptr,"提示",QString("【%1】不是你的好友，无法删除").arg(nick));
    }
    else if(pDelRs->result==DELFRI_RESULT_NOEXIST)
    {
        QMessageBox::information(nullptr,"提示",QString("【%1】不存在").arg(nick));
    }
    }

void Kernel:: slots_sendRgisterInfo(QString nick,QString tel,QString pass)
{  qDebug()<<__func__;
    // qDebug()<<"nick"<<nick;
    // qDebug()<<"tel"<<tel;
    // qDebug()<<"pass"<<pass;

    //nick.toStdString():Qstring->string
    //nick.toStdString().c_str():string->const*char

    //定义注册请求
    PROT_REGISTER_RQ registerRq;
     this->utf8ToGb2312(nick, registerRq.nick, 30);
    strcpy_s(registerRq.tel,15,tel.toStdString().c_str());
    strcpy_s(registerRq.pass,20,pass.toStdString().c_str());


    // 通过网络发送给服务端(模拟)
    m_pMediator->sendData((char*)&registerRq, sizeof(registerRq), 6);
}
//发送登录信息
void Kernel::slots_sendLoginInfo(QString tel,QString pass)
{  qDebug()<<__func__;

    //登录请求协议结构
    PROT_LOGIN_RQ loginRq;
    strcpy_s(loginRq.tel,15,tel.toStdString().c_str());
    strcpy_s(loginRq.pass,20,pass.toStdString().c_str());

  m_pMediator->sendData((char*)&loginRq, sizeof(loginRq), 6);

}

void  Kernel::slot_MsgToSERVER(int friendid,QString msg)
{  qDebug()<<__func__;
    qDebug()<<"id:"<<friendid<<"msg:"<<msg;
    PROT_CHAT_INFO_RQ chatRq;
    chatRq.myid=m_pmainWidget->getUserId();
    chatRq.friendid=friendid;
    //strcpy_s(chatRq.msg,MSG_LEN,msg.toStdString().c_str());
    this->utf8ToGb2312(msg, chatRq.msg, MSG_LEN);
    m_pMediator->sendData((char*)&chatRq, sizeof(chatRq), 6);
}

void  Kernel::slots_addFriend(QString nick)
    {  qDebug()<<__func__;
    PROT_ADD_FRIEND_RQ addFriRq;

     addFriRq.myid=m_pmainWidget->getUserId();

    strcpy_s(addFriRq.mynick,30,m_pmainWidget->getUserNick().toStdString().c_str());
   // strcpy_s(addFriRq.frinick,30,nick.toStdString().c_str());
    utf8ToGb2312(nick,addFriRq.frinick,30);
    //模拟服务器
    qDebug()<<QString("服务器收到了%1(%2)添加%3的好友请求").arg(addFriRq.myid).arg(addFriRq.mynick).arg(addFriRq.frinick);
     m_pMediator->sendData((char*)&addFriRq, sizeof(addFriRq), 6);
    }
void  Kernel::slots_deleteFriend(QString nick)
    {  qDebug()<<__func__;
    PROT_DELETE_FRIEND_RQ delFriRq;
    delFriRq.myid=m_pmainWidget->getUserId();
    strcpy_s(delFriRq.mynick,30,m_pmainWidget->getUserNick().toStdString().c_str());
    utf8ToGb2312(nick,delFriRq.frinick,30);
    qDebug()<<QString("服务器收到了%1(%2)删除%3的好友请求").arg(delFriRq.myid).arg(delFriRq.mynick).arg(delFriRq.frinick);
    m_pMediator->sendData((char*)&delFriRq, sizeof(delFriRq), 6);
    }
  void Kernel::slots_addFriendTimer()
        {  qDebug()<<__func__;
      PROT_ADD_FRIEND_RQ addFriRq;
            addFriRq.myid=23;
      strcpy_s(addFriRq.mynick,30,"棉花糖");
      strcpy_s(addFriRq.frinick,30,"张三三");
      SENDDATATOCLIENT(PROT_ADD_FRIEND_RQ,addFriRq);


        }

void  Kernel::slots_FriendOnlineTimer()
        {  qDebug()<<__func__;
    PROT_FRIENG_INFO  friInfo;//王二麻子上线了
            friInfo.userid=11;
       friInfo.imgid=30;//头像有改动
            friInfo.status=USER_STATUS_ONLINE;
            strcpy_s(friInfo.nick,30,"王二麻子");//昵称没有改动
            strcpy_s(friInfo.feeling,30,"小小麻子就是我");
    SENDDATATOCLIENT(PROT_FRIENG_INFO,friInfo)

        }

void Kernel::slots_FriendOfflineTimer()
        {  qDebug()<<__func__;
       PROT_FRIEND_OFFLINE friOff;
            friOff.userid=13;

       SENDDATATOCLIENT(PROT_FRIEND_OFFLINE,friOff);
        }

 void Kernel::slots_offline()
        {  qDebug()<<__func__;
     PROT_FRIEND_OFFLINE myoff;
            myoff.userid=m_pmainWidget->getUserId();
     myoff.userid = m_pmainWidget->getUserId();

     // 把下线请求发给服务端
     m_pMediator->sendData((char*)&myoff, sizeof (myoff), 8);

     slots_quit();

        }
void Kernel::slots_quit()
        {  qDebug()<<__func__;
    //关闭文件传输中的文件
    for(auto it=m_mapFileIdToFile.begin();it!=m_mapFileIdToFile.end();++it)
    {
        if(it.value())
        {
            it.value()->close();
            delete it.value();
        }
    }
    m_mapFileIdToFile.clear();
    m_mapFileIdToPath.clear();
    m_mapFileIdToName.clear();
    m_mapFileIdToSize.clear();
    m_mapFileIdToGroupId.clear();
    if(m_login)
    {
        delete m_login;
        m_login=nullptr;
    }
    if(m_pmainWidget)
    {   delete m_pmainWidget;
        m_pmainWidget=nullptr;

    }
        }
//收到文件传输请求
void Kernel::dealProtFileTransferRq(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_FILE_TRANSFER_RQ* pRq=(PROT_FILE_TRANSFER_RQ*)pbuf;
    QString fileName=gb2312ToUtf8(pRq->fileName);
    int fileId=pRq->fileId;
    auto but=QMessageBox::information(nullptr,"文件传输",
        QString("收到来自用户%1的文件:\n%2 (%3字节)\n是否接收?")
            .arg(pRq->myid).arg(fileName).arg(pRq->fileSize),
        QMessageBox::Yes|QMessageBox::No);
    PROT_FILE_TRANSFER_RS rs;
    rs.myid=m_pmainWidget->getUserId();
    rs.friendid=pRq->myid;
    rs.fileId=fileId;
    if(but==QMessageBox::Yes)
    {
        rs.result=0;
        QString savePath=QFileInfo(QString("received/%1").arg(fileName)).absoluteFilePath();
        QFile* pFile=new QFile(savePath);
        if(!pFile->open(QIODevice::WriteOnly))
        {
            QMessageBox::information(nullptr,"提示","创建文件失败");
            delete pFile;
            rs.result=1;
        }
        else
        {
            m_mapFileIdToFile[fileId]=pFile;
            m_mapFileIdToPath[fileId]=savePath;
            m_mapFileIdToName[fileId]=fileName;
            m_mapFileIdToSize[fileId]=pRq->fileSize;
        }
    }
    else
    {
        rs.result=1;
    }
    m_pMediator->sendData((char*)&rs,sizeof(rs),6);
}
//收到文件传输回复
void Kernel::dealProtFileTransferRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_FILE_TRANSFER_RS* pRs=(PROT_FILE_TRANSFER_RS*)pbuf;
    int fileId=pRs->fileId;
    if(pRs->result==0)
    {
        if(!m_mapFileIdToPath.contains(fileId))
        {
            QMessageBox::information(nullptr,"提示","文件信息丢失");
            return;
        }
        QString filePath=m_mapFileIdToPath[fileId];
        QFile* pFile=new QFile(filePath);
        if(!pFile->open(QIODevice::ReadOnly))
        {
            QMessageBox::information(nullptr,"提示","打开文件失败");
            delete pFile;
            return;
        }
        m_mapFileIdToFile[fileId]=pFile;
        int chunkIndex=0;
        while(!pFile->atEnd())
        {
            PROT_FILE_DATA data;
            data.myid=m_pmainWidget->getUserId();
            data.friendid=pRs->myid;
            data.fileId=fileId;
            data.chunkIndex=chunkIndex;
            QByteArray ba=pFile->read(MSG_LEN);
            data.dataLen=ba.size();
            memcpy(data.data,ba.data(),ba.size());
            m_pMediator->sendData((char*)&data,sizeof(data),6);
            chunkIndex++;
        }
        pFile->close();
        delete pFile;
        QString fname=m_mapFileIdToName.value(fileId);
        m_mapFileIdToFile.remove(fileId);
        m_mapFileIdToPath.remove(fileId);
        m_mapFileIdToName.remove(fileId);
        m_mapFileIdToSize.remove(fileId);
        PROT_FILE_TRANSFER_END endPkg;
        endPkg.myid=m_pmainWidget->getUserId();
        endPkg.friendid=pRs->myid;
        endPkg.fileId=fileId;
        m_pMediator->sendData((char*)&endPkg,sizeof(endPkg),6);
        bool isGroupFile=m_mapFileIdToGroupId.contains(fileId);
        int groupId=m_mapFileIdToGroupId.value(fileId);
        m_mapFileIdToGroupId.remove(fileId);
        if(isGroupFile)
        {
            m_pmainWidget->setGroupMsg(groupId,m_pmainWidget->getUserId(),
                QString("<table border='1' cellpadding='4' cellspacing='0' bgcolor='#E8F5E9'><tr>"
                "<td><img src=':/images/file.ico' width='32' height='32'></td>"
                "<td><b>文件已发送至群聊</b><br>"
                "<a href='file:///%1' style='color:#1565C0;font-weight:bold;text-decoration:none;'>%2</a></td></tr></table>")
                .arg(QString(filePath).replace('\\','/')).arg(fname),m_pmainWidget->getUserNick());
        }
        else
        {
            m_pmainWidget->setChatInfoRs(pRs->myid,
                QString("<table border='1' cellpadding='4' cellspacing='0' bgcolor='#E8F5E9'><tr>"
                "<td><img src=':/images/file.ico' width='32' height='32'></td>"
                "<td><b>文件已发送</b><br>"
                "<a href='file:///%1' style='color:#1565C0;font-weight:bold;text-decoration:none;'>%2</a></td></tr></table>")
                .arg(QString(filePath).replace('\\','/')).arg(fname));
        }
        QMessageBox::information(nullptr,"提示",QString("文件 %1 发送完成").arg(fname));
    }
    else
    {
        QMessageBox::information(nullptr,"提示","对方拒绝了文件传输");
        m_mapFileIdToPath.remove(fileId);
        m_mapFileIdToName.remove(fileId);
        m_mapFileIdToSize.remove(fileId);
    }
}
//收到文件数据块
void Kernel::dealProtFileData(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_FILE_DATA* pData=(PROT_FILE_DATA*)pbuf;
    int fileId=pData->fileId;
    if(m_mapFileIdToFile.contains(fileId))
    {
        QFile* pFile=m_mapFileIdToFile[fileId];
        pFile->write(pData->data,pData->dataLen);
    }
}
//收到文件传输结束
void Kernel::dealProtFileTransferEnd(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_FILE_TRANSFER_END* pEnd=(PROT_FILE_TRANSFER_END*)pbuf;
    int fileId=pEnd->fileId;
    if(m_mapFileIdToFile.contains(fileId))
    {
        QFile* pFile=m_mapFileIdToFile[fileId];
        pFile->close();
        delete pFile;
        m_mapFileIdToFile.remove(fileId);
        QString fname=m_mapFileIdToName.value(fileId);
        QString fpath=m_mapFileIdToPath.value(fileId);
        // show file in chat as clickable button
        m_pmainWidget->setChatInfoRs(pEnd->myid,
            QString("<table border='1' cellpadding='4' cellspacing='0' bgcolor='#E3F2FD'><tr>"
            "<td><img src=':/images/file.ico' width='32' height='32'></td>"
            "<td><a href='file:///%1' style='color:#1565C0;font-weight:bold;text-decoration:none;'>%2</a><br>"
            "<font size='1' color='gray'>点击打开文件</font></td></tr></table>")
            .arg(QString(fpath).replace('\\','/')).arg(fname));
        m_mapFileIdToPath.remove(fileId);
        m_mapFileIdToName.remove(fileId);
        m_mapFileIdToSize.remove(fileId);
        // ask if user wants to open the file
        QMessageBox msgBox;
        msgBox.setWindowTitle("文件接收完毕");
        msgBox.setText(QString("文件 %1 接收完毕！\n保存位置: %2").arg(fname).arg(fpath));
        QPushButton* btnOpen=msgBox.addButton("打开文件",QMessageBox::AcceptRole);
        QPushButton* btnFolder=msgBox.addButton("打开文件夹",QMessageBox::ActionRole);
        msgBox.addButton("关闭",QMessageBox::RejectRole);
        msgBox.exec();
        QAbstractButton* pClicked=msgBox.clickedButton();
        if(pClicked==static_cast<QAbstractButton*>(btnOpen))
            QDesktopServices::openUrl(QUrl::fromLocalFile(fpath));
        else if(pClicked==static_cast<QAbstractButton*>(btnFolder))
            QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(fpath).absolutePath()));
    }
}
//创建群聊回复
void Kernel::dealProtGroupCreateRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_GROUP_CREATE_RS* pRs=(PROT_GROUP_CREATE_RS*)pbuf;
    if(pRs->result==0)
        QMessageBox::information(nullptr,"提示","群聊创建成功");
    else
        QMessageBox::information(nullptr,"提示","群聊创建失败");
}
//群列表信息
void Kernel::dealProtGroupList(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_GROUP_INFO* pInfo=(PROT_GROUP_INFO*)pbuf;
    QString groupName=gb2312ToUtf8(pInfo->groupName);
    m_pmainWidget->setGroupInfo(pInfo->groupId,groupName,pInfo->memberCount,pInfo->creatorId);
}
//收到群消息
void Kernel::dealProtGroupMsgRq(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_GROUP_MSG_RQ* pMsg=(PROT_GROUP_MSG_RQ*)pbuf;
    QString msg=gb2312ToUtf8(pMsg->msg);
    QString fromName=gb2312ToUtf8(pMsg->mynick);
    if(pMsg->myid==0)
        m_pmainWidget->setGroupSysMsg(pMsg->groupId,msg);
    else
        m_pmainWidget->setGroupMsg(pMsg->groupId,pMsg->myid,msg,fromName);
}
//群消息回复
void Kernel::dealProtGroupMsgRs(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
}
//发送文件
void Kernel::slots_sendFile(int friendId,QString filePath)
{  qDebug()<<__func__;
    QFileInfo fi(filePath);
    int fileId=QDateTime::currentSecsSinceEpoch();
    PROT_FILE_TRANSFER_RQ rq;
    rq.myid=m_pmainWidget->getUserId();
    rq.friendid=friendId;
    rq.fileId=fileId;
    rq.fileSize=fi.size();
    utf8ToGb2312(fi.fileName(),rq.fileName,DEF_FILENAME_LEN);
    m_mapFileIdToPath[fileId]=filePath;
    m_mapFileIdToName[fileId]=fi.fileName();
    m_mapFileIdToSize[fileId]=fi.size();
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//创建群聊
void Kernel::slots_createGroup(QString groupName)
{  qDebug()<<__func__;
    PROT_GROUP_CREATE_RQ rq;
    rq.userId=m_pmainWidget->getUserId();
    utf8ToGb2312(groupName,rq.groupName,DEF_GROUP_NAME_LEN);
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//加入群聊
void Kernel::slots_joinGroup(int groupId)
{  qDebug()<<__func__;
    PROT_GROUP_JOIN_RQ rq;
    rq.userId=m_pmainWidget->getUserId();
    rq.groupId=groupId;
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//发送群消息
void Kernel::slots_sendGroupMsg(int groupId,QString msg)
{  qDebug()<<__func__;
    PROT_GROUP_MSG_RQ rq;
    rq.groupId=groupId;
    rq.myid=m_pmainWidget->getUserId();
    utf8ToGb2312(m_pmainWidget->getUserNick(),rq.mynick,DEF_INFO_LEN);
    utf8ToGb2312(msg,rq.msg,MSG_LEN);
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//收到群成员信息
void Kernel::dealProtGroupMemberInfo(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
    PROT_GROUP_MEMBER_INFO* pInfo=(PROT_GROUP_MEMBER_INFO*)pbuf;
    QString nick=gb2312ToUtf8(pInfo->nick);
    m_pmainWidget->addGroupMember(pInfo->groupId,pInfo->userId,nick,pInfo->imgid,pInfo->status);
}
//请求群成员列表
void Kernel::slots_requestGroupMembers(int groupId)
{  qDebug()<<__func__;
    PROT_GROUP_MEMBER_LIST_RQ rq;
    rq.userId=m_pmainWidget->getUserId();
    rq.groupId=groupId;
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//发送群文件
void Kernel::slots_sendGroupFile(int groupId, QString filePath)
{  qDebug()<<__func__;
    QFileInfo fi(filePath);
    int fileId=QDateTime::currentSecsSinceEpoch();
    PROT_GROUP_FILE_TRANSFER_RQ rq;
    rq.userId=m_pmainWidget->getUserId();
    rq.groupId=groupId;
    rq.fileId=fileId;
    rq.fileSize=fi.size();
    utf8ToGb2312(fi.fileName(),rq.fileName,DEF_FILENAME_LEN);
    m_mapFileIdToPath[fileId]=filePath;
    m_mapFileIdToName[fileId]=fi.fileName();
    m_mapFileIdToSize[fileId]=fi.size();
    m_mapFileIdToGroupId[fileId]=groupId;
    m_pMediator->sendData((char*)&rq,sizeof(rq),6);
}
//收到群文件传输请求(服务端转发来的普通文件传输请求，无需额外处理，由dealProtFileTransferRq统一处理)
void Kernel::dealProtGroupFileTransferRq(char*pbuf,int len,unsigned long)
{  qDebug()<<__func__;
}
