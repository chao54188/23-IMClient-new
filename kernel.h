#ifndef KERNEL_H
#define KERNEL_H

#include <QObject>
#include<QFile>
#include<QMap>
#include<QDir>
#include"loginwidget.h"
#include "mainwidget.h"
#include<QTimer>
#include"./mediator/INetMediator.h"
#define DEAL_FUN_LEN  30
class Kernel : public QObject
{
    Q_OBJECT
public:
    explicit Kernel(QObject *parent = nullptr);
    //处理函数类型别名
    using P_DEAL_FUN =void(Kernel::*)(char*pbuf,int len,unsigned long);
    //处理函数的指针数组
   P_DEAL_FUN m_dealFunarr[DEAL_FUN_LEN];
    // GB2312 转 UTF-8
   QString gb2312ToUtf8 (char* src);
    // UTF-8 转 GB2312
   void utf8ToGb2312 (QString src, char* dst, int len);

public:
   //deal函数
    void dealProtRegisterRs(char*pbuf,int len,unsigned long);
    void dealProtLoginRs(char*pbuf,int len,unsigned long);
    void dealProtFriendInfo(char*pbuf,int len,unsigned long);
    void dealProtChatInfoRs(char*pbuf,int len,unsigned long);
    void dealProtChatInfoRq(char*pbuf,int len,unsigned long);
    void dealProtAddFriendRs(char*pbuf,int len,unsigned long);
    void dealProtAddFriendRq(char*pbuf,int len,unsigned long);
     void dealProtAddFriendOffline(char*pbuf,int len,unsigned long);
    void dealProtDeleteFriendRs(char*pbuf,int len,unsigned long);
    void dealProtFileTransferRq(char*pbuf,int len,unsigned long);
    void dealProtFileTransferRs(char*pbuf,int len,unsigned long);
    void dealProtFileData(char*pbuf,int len,unsigned long);
    void dealProtFileTransferEnd(char*pbuf,int len,unsigned long);
    void dealProtGroupCreateRs(char*pbuf,int len,unsigned long);
    void dealProtGroupList(char*pbuf,int len,unsigned long);
    void dealProtGroupMsgRq(char*pbuf,int len,unsigned long);
    void dealProtGroupMsgRs(char*pbuf,int len,unsigned long);
    void dealProtGroupMemberInfo(char*pbuf,int len,unsigned long);
    void dealProtGroupFileTransferRq(char*pbuf,int len,unsigned long);

signals:
    //模拟服务端，返回给客户端数据的信号
    void signals_sendDataToClient(char*pbuf,int len,unsigned long);


public slots:
    //统一接受服务端所有回复的数据
    void slots_recvServerData(char*pbuf,int len,unsigned long);


      //发送注册信息
    void slots_sendRgisterInfo(QString,QString,QString);
    //发送登录信息
    void slots_sendLoginInfo(QString,QString);
//
    void slot_MsgToSERVER(int, QString);
    //向服务端发送添加好友请求
    void slots_addFriend(QString);
    //向服务端发送删除好友请求
    void slots_deleteFriend(QString);
    //定时器，模拟别人向我发送好友请求
    void slots_addFriendTimer();
    //定时器，模拟好友上线
    void slots_FriendOnlineTimer();
    //定时器，模拟好友离线
    void slots_FriendOfflineTimer();
    //当前客户端下线
    void slots_offline();
    //回收资源
    void slots_quit();
    //发送文件
    void slots_sendFile(int friendId, QString filePath);
    //创建群聊
    void slots_createGroup(QString groupName);
    //加入群聊
    void slots_joinGroup(int groupId);
    //发送群消息
    void slots_sendGroupMsg(int groupId, QString msg);
    //请求群成员列表
    void slots_requestGroupMembers(int groupId);
    //发送群文件
    void slots_sendGroupFile(int groupId, QString filePath);

public:
    LoginWidget *m_login;
    MainWidget *m_pmainWidget;
    INetMediator*m_pMediator;
    QTimer m_addFriTimer;//模拟别人添加我为好友
    QTimer m_OnlineTimer;//模拟朋友定时上线
    QTimer m_OFFLine;//模拟某个朋友定时下线
    //文件传输状态
    QMap<int, QFile*> m_mapFileIdToFile;
    QMap<int, QString> m_mapFileIdToPath;
    QMap<int, QString> m_mapFileIdToName;
    QMap<int, int> m_mapFileIdToSize;
    QMap<int, int> m_mapFileIdToGroupId;

};

#endif // KERNEL_H








