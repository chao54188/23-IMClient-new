#include "chatwidget.h"
#include "ui_chatwidget.h"
#include <qmessagebox.h>
#include<QTime>
#include<QFileDialog>
#include<QDesktopServices>
#include<QUrl>

ChatWidget::ChatWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ChatWidget),m_groupId(0),m_isGroupChat(false)
{
    ui->setupUi(this);
    ui->tb_chat_record->setOpenLinks(false);
    connect(ui->pb_send,SIGNAL(clicked()),this,SLOT(slots_sendChatmsg()));
    connect(ui->pb_clear,SIGNAL(clicked()),this,SLOT(slots_clearChatmsg()));
    connect(ui->pb_file,SIGNAL(clicked()),this,SLOT(slots_sendFile()));
    ui->pb_members->hide();
    connect(ui->tb_chat_record,&QTextBrowser::anchorClicked,this,&ChatWidget::slots_onAnchorClicked);
}

ChatWidget::~ChatWidget()
{qDebug()<<"~ChatWidget()";
    delete ui;
}
void ChatWidget::slots_sendChatmsg()
{//获取输入框的内容
    QString msg=ui->te_chatmsg->toPlainText();
    if(msg.isEmpty())
    {
        QMessageBox::warning(this,"警告","消息不能为空");
        return;
    }
    //获取带有格式的文本
    QString msgHtml=ui->te_chatmsg->toHtml();



   QString s= QString ("<font color='gray'>我[%1]</font><p font size='5' > %2</p>").arg(QTime::currentTime().toString("hh:mm:ss")).arg(msgHtml);
    ui->tb_chat_record->append(s);//追加文本
   ui->te_chatmsg->setText("");
//向上层传递聊天内容字符串msgHtml
    if(m_isGroupChat)
        emit signals_sendGroupMsg(m_groupId,msgHtml);
    else
        emit signals_sendMsg(msgHtml);


}
void ChatWidget::slots_clearChatmsg()
{
    ui->te_chatmsg->clear();//清空内容
}

 void ChatWidget::setChatText(QString s)
{
     ui->tb_chat_record->append(s);
}
void ChatWidget::slots_sendFile()
{
    QString filePath=QFileDialog::getOpenFileName(this,"选择文件");
    if(filePath.isEmpty())
        return;
    if(m_isGroupChat)
        emit signals_sendGroupFile(m_groupId,filePath);
    else
        emit signals_sendFile(filePath);
}
void ChatWidget::setGroupMode(int groupId)
{
    m_isGroupChat=true;
    m_groupId=groupId;
    ui->pb_members->setText("群成员");
    ui->pb_members->show();
    connect(ui->pb_members,SIGNAL(clicked()),this,SLOT(slots_showMembers()));
}
void ChatWidget::setWidgetTitle(QString title)
{
    setWindowTitle(title);
}
void ChatWidget::slots_showMembers()
{
    emit signals_signalRequestMembers(m_groupId);
}
void ChatWidget::slots_onAnchorClicked(const QUrl& url)
{
    if(url.isLocalFile())
        QDesktopServices::openUrl(url);
}











