#include "mainwidget.h"
#include "frienditem.h"
#include "ui_mainwidget.h"
#include "def/def.h"
#include<QMenu>
#include <qmessagebox.h>
#include<QInputDialog>
#include<QTime>
#include<QDesktopServices>
#include<QUrl>
#include<QDir>
#include<QDialog>
#include<QVBoxLayout>
#include<QLabel>
#include<QListWidget>
#define ADD_FRI "添加好友"
#define DEL_FRI "删除好友"
#define SYS_SET "系统设置"
#define CREATE_GROUP "创建群聊"
#define JOIN_GROUP "加入群聊"

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
    ,m_pMenu(new QMenu)
{
    ui->setupUi(this);
    //设置主聊天窗口标题
    setWindowTitle("主聊天窗口");
    connect(ui->pb_menu,&QPushButton::clicked,this,& MainWidget:: slots_showMenu);
    //为菜单添加两个行为
    m_pMenu->addAction(ADD_FRI);
    m_pMenu->addAction(DEL_FRI);
    m_pMenu->addAction(SYS_SET);

    connect(m_pMenu,&QMenu::triggered,this,&MainWidget::slots_triggerMenu);
    //群聊菜单
    m_pGroupMenu=new QMenu;
    m_pGroupMenu->addAction(CREATE_GROUP);
    m_pGroupMenu->addAction(JOIN_GROUP);
    connect(m_pGroupMenu,&QMenu::triggered,this,&MainWidget::slots_triggerGroupMenu);
    //群聊按钮
    connect(ui->pb_groupMenu,&QPushButton::clicked,this,&MainWidget::slots_showGroupMenu);
    //群列表点击
    connect(ui->lw_grouplist,&QListWidget::itemClicked,this,&MainWidget::slots_groupItemClicked);
    //文件历史按钮
    ui->pushButton_2->setIcon(QIcon(":/images/history.png"));
    connect(ui->pushButton_2,&QPushButton::clicked,this,&MainWidget::slots_showReceivedFiles);
}

MainWidget::~MainWidget()
{ qDebug()<<":~MainWidget()";
    delete ui;
   //回收菜单

    if(m_pMenu)
    {
        delete m_pMenu;
        m_pMenu=nullptr;
    }
    if(m_pGroupMenu)
    {
        delete m_pGroupMenu;
        m_pGroupMenu=nullptr;
    }
    for(auto it=m_mapGroupIdToChat.begin();it!=m_mapGroupIdToChat.end();++it)
    {
        if(it.value())
        {
            it.value()->close();
            delete it.value();
        }
    }
    m_mapGroupIdToChat.clear();
    for(pair<int,FriendItem*>pr:m_friendItemMap)
{
        if(pr.second)
        {
            delete pr.second;
        }
}
}


void MainWidget::setUserInfo(int imgid,QString nick,QString feeling)

{//设置头像
    QIcon icon(QString(":/tx/%1.png").arg(imgid));
    ui->pb_img->setIcon(icon);
    //设置昵称和签名
    ui->l_nick->setText(nick);
    ui->le_feeling->setText(feeling);

    //储存自己的信息

    m_userNick=nick;
    m_feeling=feeling;
    m_imgId=imgid;

}
void MainWidget::setFriendInfo(int friendid,int imgid,int status,QString nick,QString feeling)
 {
//既要满足新朋友的添加，也要支持已经存在朋友的修改
    //判断是否已经是好友
if(m_friendItemMap.count(friendid))
{
    //朋友信息的修改
    m_friendItemMap[friendid]->setFriendInfo(imgid,status,nick,feeling);
}

else{

    FriendItem* pFriItem=new FriendItem;
    pFriItem->setFriendInfo(imgid,status,nick,feeling);//设置朋友显示的信息
    pFriItem->setFriendid(friendid); //单独设置朋友的id

    QListWidgetItem* pitem=new QListWidgetItem;

    ui->lw_friendlist->addItem(pitem);
    ui->lw_friendlist->setItemWidget(pitem,pFriItem);
    //设置QListWidgetItem和FriendItem的高度一样

    QRect rect=pFriItem->geometry();

    pitem->setSizeHint(QSize( rect.width(),rect.height()));
    connect(pFriItem,SIGNAL(signals_sendMsgToMain(int,QString)),this,SIGNAL(signals_sendMsgToKernal(int,QString)));
    connect(pFriItem,SIGNAL(signals_sendFileToMain(int,QString)),this,SIGNAL(signals_sendFile(int,QString)));
    m_friendItemMap.insert(pair<int,FriendItem*>(friendid,pFriItem));
}
}
void MainWidget::setChatInfoRs(int friendid,QString msg)
{
    if(m_friendItemMap.count(friendid))//判断好友是否存在在map中
    {
        m_friendItemMap[friendid]->setChatInfo(msg);

    }
}
 void MainWidget:: slots_showMenu()
{//获取鼠标坐标点（基于当前屏幕）
     QPoint po=QCursor::pos();
    //获取菜单的大小
     QSize size=m_pMenu->sizeHint();
     //减去菜单高度重新设置Y的值
     po.setY(po.y()-size.height());
    //显示悬浮式菜单
    m_pMenu->exec(po);
}
void MainWidget:: slots_triggerMenu(QAction *pAction)
{//判断点击了哪个菜单项
    if(pAction->text()==ADD_FRI)
    {
       QString nick= QInputDialog::getText(this,"添加好友","请输入好友昵称");

        nick=nick.trimmed();//去掉两边的空白符，空格 Tab,\r\n
        if(nick.isEmpty())
       {
           QMessageBox::information(this,"提示","好友昵称不能为空");
            return ;
        }
        //判断是否已经是好友
        for(pair<int,FriendItem*> pr:m_friendItemMap)
        {
            if(pr.second->getNick()==nick)
            {
                QMessageBox::information(this,"提示",nick+"已经是你好友了");
                return;
            }
        }
        //是否是自己
        if(m_userNick==nick)
        {
            QMessageBox::information(this,"提示","不能添加自己为好友");
            return;
        }
        //通过信号传递到Kernal
        emit signals_addFriend(nick);



    }
    else if(pAction->text()==SYS_SET)
    {
        QMessageBox::information(this,"提示","功能有待实现");
    }
    else if(pAction->text()==DEL_FRI)
    {
        QString nick= QInputDialog::getText(this,"删除好友","请输入好友昵称");
        nick=nick.trimmed();
        if(nick.isEmpty())
        {
            QMessageBox::information(this,"提示","好友昵称不能为空");
            return;
        }
        if(m_userNick==nick)
        {
            QMessageBox::information(this,"提示","不能删除自己");
            return;
        }
        emit signals_deleteFriend(nick);
    }
}
 void MainWidget:: setFriOffLine(int friendid)
{
     if(m_friendItemMap.count(friendid))//如果好友存在，通过键值取实值
        {
            m_friendItemMap[friendid]->setOffline();
     }
    }
void  MainWidget::closeEvent(QCloseEvent*event)
    {
        //通知kernal,客户端下线了
        emit signals_offLine();
    }
void MainWidget::slots_showGroupMenu()
{
    QPoint po=QCursor::pos();
    QSize size=m_pGroupMenu->sizeHint();
    po.setY(po.y()-size.height());
    m_pGroupMenu->exec(po);
}
void MainWidget::slots_triggerGroupMenu(QAction *pAction)
{
    if(pAction->text()==CREATE_GROUP)
    {
        QString name=QInputDialog::getText(this,"创建群聊","群名称:");
        if(name.isEmpty())
        {
            QMessageBox::information(this,"提示","群名称不能为空");
            return;
        }
        emit signals_createGroup(name);
    }
    else if(pAction->text()==JOIN_GROUP)
    {
        QString idStr=QInputDialog::getText(this,"加入群聊","请输入群ID（可从群聊列表中查看）:");
        if(idStr.isEmpty())
            return;
        bool ok;
        int groupId=idStr.toInt(&ok);
        if(!ok||groupId<=0)
        {
            QMessageBox::information(this,"提示","群ID无效，请输入数字");
            return;
        }
        emit signals_joinGroup(groupId);
    }
}
void MainWidget::slots_groupItemClicked(QListWidgetItem *item)
{
    int groupId=item->data(Qt::UserRole).toInt();
    QString gname=m_mapGroupInfo.value(groupId).first;
    //清除未读标记
    m_mapGroupUnread[groupId]=0;
    int memberCount=m_mapGroupInfo.value(groupId).second;
    QString display=QString("[ID:%1] %2 (%3人)").arg(groupId).arg(gname).arg(memberCount);
    item->setText(display);
    if(!m_mapGroupIdToChat.contains(groupId))
    {
        ChatWidget* chat=new ChatWidget;
        chat->setGroupMode(groupId);
        chat->setWidgetTitle(QString("群聊 - %1 [ID:%2]").arg(gname).arg(groupId));
        connect(chat,SIGNAL(signals_sendGroupMsg(int,QString)),this,SIGNAL(signals_sendGroupMsg(int,QString)));
        connect(chat,SIGNAL(signals_sendGroupFile(int,QString)),this,SIGNAL(signals_sendGroupFile(int,QString)));
        connect(chat,&ChatWidget::signals_signalRequestMembers,this,[this](int gId){
            clearGroupMembers(gId);
            showMemberDialog(gId);
            emit signals_requestGroupMembers(gId);
        });
        connect(chat,&QObject::destroyed,this,[this,groupId](){m_mapGroupIdToChat.remove(groupId);});
        m_mapGroupIdToChat[groupId]=chat;
    }
    m_mapGroupIdToChat[groupId]->show();
    m_mapGroupIdToChat[groupId]->raise();
}
void MainWidget::setGroupInfo(int groupId,QString groupName,int memberCount,int creatorId)
{
    Q_UNUSED(creatorId)
    m_mapGroupInfo[groupId]=qMakePair(groupName,memberCount);
    QString display=QString("[ID:%1] %2 (%3人)").arg(groupId).arg(groupName).arg(memberCount);
    bool found=false;
    for(int i=0;i<ui->lw_grouplist->count();i++)
    {
        QListWidgetItem* item=ui->lw_grouplist->item(i);
        if(item->data(Qt::UserRole).toInt()==groupId)
        {
            item->setText(display);
            found=true;
            break;
        }
    }
    if(!found)
    {
        QListWidgetItem* item=new QListWidgetItem(display);
        item->setData(Qt::UserRole,groupId);
        ui->lw_grouplist->addItem(item);
    }
    else if(m_mapGroupUnread.value(groupId,0)>0) //保持未读标记
    {
        for(int i=0;i<ui->lw_grouplist->count();i++)
        {
            QListWidgetItem* item=ui->lw_grouplist->item(i);
            if(item->data(Qt::UserRole).toInt()==groupId)
            {
                item->setText(QString("[ID:%1] %2 (%3人) [%4条新消息]")
                    .arg(groupId).arg(groupName).arg(memberCount).arg(m_mapGroupUnread[groupId]));
                break;
            }
        }
    }
}
void MainWidget::setGroupMsg(int groupId,int fromId,QString msg,QString fromName)
{
    Q_UNUSED(fromId)
    if(!m_mapGroupIdToChat.contains(groupId))
    {
        QString gname=m_mapGroupInfo.value(groupId).first;
        ChatWidget* chat=new ChatWidget;
        chat->setGroupMode(groupId);
        chat->setWidgetTitle(QString("群聊 - %1 [ID:%2]").arg(gname).arg(groupId));
        connect(chat,SIGNAL(signals_sendGroupMsg(int,QString)),this,SIGNAL(signals_sendGroupMsg(int,QString)));
        connect(chat,SIGNAL(signals_sendGroupFile(int,QString)),this,SIGNAL(signals_sendGroupFile(int,QString)));
        connect(chat,&ChatWidget::signals_signalRequestMembers,this,[this](int gId){
            clearGroupMembers(gId);
            showMemberDialog(gId);
            emit signals_requestGroupMembers(gId);
        });
        connect(chat,&QObject::destroyed,this,[this,groupId](){m_mapGroupIdToChat.remove(groupId);});
        m_mapGroupIdToChat[groupId]=chat;
        chat->show();
    }
    m_mapGroupIdToChat[groupId]->setChatText(
        QString("<font color='gray'>%1[%2]:</font>%3")
            .arg(fromName).arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg));
    //未读消息提示
    if(!m_mapGroupIdToChat[groupId]->isVisible())
    {
        m_mapGroupUnread[groupId]++;
        QString gname=m_mapGroupInfo.value(groupId).first;
        int memberCount=m_mapGroupInfo.value(groupId).second;
        for(int i=0;i<ui->lw_grouplist->count();i++)
        {
            QListWidgetItem* item=ui->lw_grouplist->item(i);
            if(item->data(Qt::UserRole).toInt()==groupId)
            {
                item->setText(QString("[ID:%1] %2 (%3人) [%4条新消息]")
                    .arg(groupId).arg(gname).arg(memberCount).arg(m_mapGroupUnread[groupId]));
                break;
            }
        }
    }
}
void MainWidget::setGroupSysMsg(int groupId,QString msg)
{
    if(!m_mapGroupIdToChat.contains(groupId))
    {
        QString gname=m_mapGroupInfo.value(groupId).first;
        ChatWidget* chat=new ChatWidget;
        chat->setGroupMode(groupId);
        chat->setWidgetTitle(QString("群聊 - %1 [ID:%2]").arg(gname).arg(groupId));
        connect(chat,SIGNAL(signals_sendGroupMsg(int,QString)),this,SIGNAL(signals_sendGroupMsg(int,QString)));
        connect(chat,SIGNAL(signals_sendGroupFile(int,QString)),this,SIGNAL(signals_sendGroupFile(int,QString)));
        connect(chat,&ChatWidget::signals_signalRequestMembers,this,[this](int gId){
            clearGroupMembers(gId);
            showMemberDialog(gId);
            emit signals_requestGroupMembers(gId);
        });
        connect(chat,&QObject::destroyed,this,[this,groupId](){m_mapGroupIdToChat.remove(groupId);});
        m_mapGroupIdToChat[groupId]=chat;
        chat->show();
    }
    m_mapGroupIdToChat[groupId]->setChatText(
        QString("<font color='blue'><b>[系统消息 %1]</b></font> %2")
            .arg(QTime::currentTime().toString("hh:mm:ss")).arg(msg));
    //未读消息提示
    if(!m_mapGroupIdToChat[groupId]->isVisible())
    {
        m_mapGroupUnread[groupId]++;
        QString gname=m_mapGroupInfo.value(groupId).first;
        int memberCount=m_mapGroupInfo.value(groupId).second;
        for(int i=0;i<ui->lw_grouplist->count();i++)
        {
            QListWidgetItem* item=ui->lw_grouplist->item(i);
            if(item->data(Qt::UserRole).toInt()==groupId)
            {
                item->setText(QString("[ID:%1] %2 (%3人) [%4条新消息]")
                    .arg(groupId).arg(gname).arg(memberCount).arg(m_mapGroupUnread[groupId]));
                break;
            }
        }
    }
}
void MainWidget::clearGroupMembers(int groupId)
{
    if(m_mapMemberDialogs.contains(groupId))
    {
        QDialog* dlg=m_mapMemberDialogs[groupId];
        delete dlg;
        m_mapMemberDialogs.remove(groupId);
    }
}
void MainWidget::showMemberDialog(int groupId)
{
    QDialog* dlg=new QDialog(this);
    dlg->setWindowTitle(QString("群成员列表 - [ID:%1]").arg(groupId));
    dlg->resize(250,350);
    QVBoxLayout* lay=new QVBoxLayout(dlg);
    QListWidget* lw=new QListWidget(dlg);
    lw->setObjectName("lw_members");
    lay->addWidget(lw);
    dlg->setLayout(lay);
    dlg->show();
    m_mapMemberDialogs[groupId]=dlg;
}
void MainWidget::addGroupMember(int groupId,int userId,QString nick,int imgid,int status)
{
    QDialog* dlg=m_mapMemberDialogs.value(groupId,nullptr);
    if(!dlg) return;
    QListWidget* lw=dlg->findChild<QListWidget*>("lw_members");
    if(!lw) return;
    QString statusStr=(status==USER_STATUS_ONLINE)?"在线":"离线";
    QListWidgetItem* item=new QListWidgetItem(
        QString("%1 [ID:%2] %3").arg(nick).arg(userId).arg(statusStr));
    if(imgid>0)
        item->setIcon(QIcon(QString(":/tx/%1.png").arg(imgid)));
    lw->addItem(item);
}
void MainWidget::slots_showReceivedFiles()
{
    QDir dir("received");
    if(!dir.exists())
        dir.mkpath(".");
    QString path=dir.absolutePath();
    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
}
void MainWidget::removeFriend(int friendid)
{
    if(m_friendItemMap.count(friendid))
    {
        FriendItem* pItem=m_friendItemMap[friendid];
        //从QListWidget中移除对应的QListWidgetItem
        for(int i=0;i<ui->lw_friendlist->count();i++)
        {
            QListWidgetItem* pLwItem=ui->lw_friendlist->item(i);
            if(ui->lw_friendlist->itemWidget(pLwItem)==pItem)
            {
                delete ui->lw_friendlist->takeItem(i);
                break;
            }
        }
        delete pItem;
        m_friendItemMap.erase(friendid);
    }
}
