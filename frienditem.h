#ifndef FRIENDITEM_H
#define FRIENDITEM_H

#include "chatwidget.h"
#include <QWidget>

namespace Ui {
class FriendItem;
}

class FriendItem : public QWidget
{
    Q_OBJECT

public:
    explicit FriendItem(QWidget *parent = nullptr);
    ~FriendItem();
    void setFriendInfo(int imgid,int status,QString nick,QString feeling);
    void setFriendid(int friendid);
    void setChatInfo(QString);
    QString getNick(){return m_nick;}
    void setOffline();



public slots:
    void slots_showChatDialog();
    void slots_recvChatMsg(QString);
    void slots_recvFileSignal(QString);


signals:
    void signals_sendMsgToMain(int, QString);
    void signals_sendFileToMain(int, QString);
private:
    Ui::FriendItem *ui;
    int m_friendId;//朋友的id
    int m_imgid;//头像id
    int m_status;//状态
    QString m_nick;//昵称
    QString m_feeling;    //签名

    //定义聊天对话框的指针
    ChatWidget* m_pChat;


};

#endif // FRIENDITEM_H
