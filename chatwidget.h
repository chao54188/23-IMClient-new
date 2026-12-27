#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>

namespace Ui {
class ChatWidget;
}

class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWidget(QWidget *parent = nullptr);
    ~ChatWidget();
    void setChatText(QString);
    void setGroupMode(int groupId);
    void setWidgetTitle(QString title);
public slots:
    void slots_sendChatmsg();
    void slots_clearChatmsg();
    void slots_sendFile();
    void slots_showMembers();
    void slots_onAnchorClicked(const QUrl& url);

signals:
    void signals_sendMsg(QString );
    void signals_sendFile(QString filePath);
    void signals_sendGroupMsg(int groupId,QString msg);
    void signals_signalRequestMembers(int groupId);
    void signals_sendGroupFile(int groupId,QString filePath);

private:
    Ui::ChatWidget *ui;
    int m_groupId;
    bool m_isGroupChat;
};

#endif // CHATWIDGET_H
