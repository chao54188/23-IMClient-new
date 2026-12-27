#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include "frienditem.h"
#include "chatwidget.h"
#include <QWidget>
#include<map>
#include<QMenu>
#include<QListWidget>
#include<QPair>
#include<QDialog>
#include<QVBoxLayout>
#include<QLabel>
using namespace  std;

namespace Ui {
class MainWidget;
}

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainWidget(QWidget *parent = nullptr);
    ~MainWidget();
    int getUserId(){return m_userid;}
    void setUserId(int id){m_userid=id;}
    //设置用户自己的信息
    void setUserInfo(int imgid,QString nick,QString feeling);
     void setFriendInfo(int friendid,int imgid,int status,QString nick,QString feeling);
    //设置好友回复
    void setChatInfoRs(int friendid,QString);
     //显示菜单
    void slots_showMenu();
    //触发菜单
    void slots_triggerMenu(QAction *action);
    //显示群菜单
    void slots_showGroupMenu();
    //触发群菜单
    void slots_triggerGroupMenu(QAction *action);
    //群列表点击
    void slots_groupItemClicked(QListWidgetItem *item);
//根据参数中的int 设置指定朋友离线
    void setFriOffLine(int friendid);
    //设置群信息
    void setGroupInfo(int groupId,QString groupName,int memberCount,int creatorId);
    //设置群消息
    void setGroupMsg(int groupId,int fromId,QString msg,QString fromName);
    //设置群系统消息
    void setGroupSysMsg(int groupId,QString msg);
    //添加群成员到列表
    void addGroupMember(int groupId,int userId,QString nick,int imgid,int status);
    //清空群成员列表
    void clearGroupMembers(int groupId);
    //移除好友
    void removeFriend(int friendid);
    //显示群成员对话框
    void showMemberDialog(int groupId);
    //显示已接收文件
    void slots_showReceivedFiles();

    QString getUserNick(){return m_userNick;}

signals:
        void signals_sendMsgToKernal(int,QString);
        void signals_addFriend(QString);
        void signals_deleteFriend(QString);
        void signals_offLine();
        void signals_sendFile(int,QString);
        void signals_createGroup(QString);
        void signals_joinGroup(int);
        void signals_sendGroupMsg(int,QString);
        void signals_requestGroupMembers(int);
        void signals_sendGroupFile(int,QString);

   public://重写的虚函数，事件处理
   virtual void closeEvent(QCloseEvent*event)override;
private:
    Ui::MainWidget *ui;
    int m_userid;//当前登录用户的id
    QString m_userNick;//用户昵称
    QString m_feeling;//签名
    int m_imgId;    //头像的id
    map<int,FriendItem*> m_friendItemMap;
    QMenu *m_pMenu;
    QMenu *m_pGroupMenu;
    QMap<int,QPair<QString,int>> m_mapGroupInfo;
    QMap<int,ChatWidget*> m_mapGroupIdToChat;
    QMap<int,int> m_mapGroupUnread;
    QMap<int,QDialog*> m_mapMemberDialogs;
};

#endif // MAINWIDGET_H
