#pragma once

#ifndef _DEF_H
#define _DEF_H


#define DEF_PROT_BASE  1000
//注册请求
#define DEF_PROT_REGISTER_RQ    (DEF_PROT_BASE+0)
//注册回复
#define DEF_PROT_REGISTER_RS    (DEF_PROT_BASE+1)
//登录请求
#define DEF_PROT_LOGIN_RQ       (DEF_PROT_BASE+2)
//登录回复
#define DEF_PROT_LOGIN_RS       (DEF_PROT_BASE+3)
//用户/朋友信息
#define DEF_PROT_FRIENG_INFO        (DEF_PROT_BASE+4)
//聊天请求
#define DEF_PROT_CHAT_INFO_RQ       (DEF_PROT_BASE+5)
//聊天回复
#define DEF_PROT_CHAT_INFO_RS      (DEF_PROT_BASE+6)
//添加好友请求
#define DEF_PROT_ADD_FRIEND_RQ     (DEF_PROT_BASE+7)
//回复好友请求
#define DEF_PROT_ADD_FRIEND_RS     (DEF_PROT_BASE+8)
//好友离线
#define DEF_PROT_FRIEND_OFFLINE    (DEF_PROT_BASE+9)
//文件传输请求
#define DEF_PROT_FILE_TRANSFER_RQ   (DEF_PROT_BASE+10)
//文件传输回复
#define DEF_PROT_FILE_TRANSFER_RS   (DEF_PROT_BASE+11)
//文件数据块
#define DEF_PROT_FILE_DATA          (DEF_PROT_BASE+12)
//文件传输结束
#define DEF_PROT_FILE_TRANSFER_END  (DEF_PROT_BASE+13)
//创建群聊请求
#define DEF_PROT_GROUP_CREATE_RQ    (DEF_PROT_BASE+14)
//创建群聊回复
#define DEF_PROT_GROUP_CREATE_RS    (DEF_PROT_BASE+15)
//群列表信息
#define DEF_PROT_GROUP_LIST         (DEF_PROT_BASE+16)
//群消息请求
#define DEF_PROT_GROUP_MSG_RQ       (DEF_PROT_BASE+17)
//群消息回复
#define DEF_PROT_GROUP_MSG_RS       (DEF_PROT_BASE+18)
//加入群聊请求
#define DEF_PROT_GROUP_JOIN_RQ      (DEF_PROT_BASE+19)
//群成员信息
#define DEF_PROT_GROUP_MEMBER_INFO  (DEF_PROT_BASE+20)
//群文件传输请求
#define DEF_PROT_GROUP_FILE_TRANSFER_RQ  (DEF_PROT_BASE+21)
//删除好友请求
#define DEF_PROT_DELETE_FRIEND_RQ   (DEF_PROT_BASE+22)
//删除好友回复
#define DEF_PROT_DELETE_FRIEND_RS   (DEF_PROT_BASE+23)



//注册成功
#define REGISTER_RESULT_SUCC     0
//注册失败
#define REGISTER_RESULT_FAIL_NAME  1
#define REGISTER_RESULT_FAIL_TEL   2
//登录失败
#define LOGIN_SUCC  0
//用户不存在
#define LOGIN_NOTEXIST  1
//密码错误
#define LOGIN_PASSERROR  2
//用户状态，在线
#define USER_STATUS_ONLINE  0
//用户状态，离线
#define USER_STATUS_OFFLINE  1
//聊天长度，最大4k
#define MSG_LEN  1024*4
//信息长度
#define DEF_INFO_LEN  20
//文件名长度
#define DEF_FILENAME_LEN  256
//群名长度
#define DEF_GROUP_NAME_LEN  50
//聊天发送的结果，成功还是失败
#define  CHAT_RESULT_SUCC   0
#define  CHAT_RESULT_FULL   1
//添加好友回复，同意
#define ADDFRI_RESULT_AGREE 0
//添加好友回复，拒绝
#define ADDFRI_RESULT_REJECT 1
//添加好友回复，离线
#define ADDFRI_RESULT_OFFLINE 2

//添加好友回复，用户不存在
#define ADDFRI_RESULT_NOEXIST 3

//删除好友结果
#define DELFRI_RESULT_SUCC     0
#define DELFRI_RESULT_FAIL     1
#define DELFRI_RESULT_NOEXIST  2


using prottype=unsigned int;
//注册请求
struct PROT_REGISTER_RQ
{
    prottype prot_type;//协议类型
    char nick[30];//注册昵称
    char tel[15];//注册的电话号码
    char pass[20];//注册密码
    PROT_REGISTER_RQ():prot_type( DEF_PROT_REGISTER_RQ),
        nick{0},tel{0},pass{0}{}
};
//注册回复
struct PROT_REGISTER_RS
{
    prottype prot_type;//协议类型
    int result;//返回注册结果
    PROT_REGISTER_RS():prot_type( DEF_PROT_REGISTER_RS),result(REGISTER_RESULT_SUCC){}
};
//登录请求
struct PROT_LOGIN_RQ
{
    prottype prot_type;//协议类型
    char tel[15];//登录的电话号码
    char pass[20];//登录密码
    PROT_LOGIN_RQ():prot_type(DEF_PROT_LOGIN_RQ ),tel{0},pass{0}{}
};

//登录回复
struct PROT_LOGIN_RS
{
    prottype prot_type;//协议类型
    int userid;//用户的id
    int result;//登录结果
    PROT_LOGIN_RS():prot_type(DEF_PROT_LOGIN_RS ),userid(0),result(LOGIN_SUCC){}
};
//朋友和自己协议类型
struct PROT_FRIENG_INFO
{
     prottype prot_type;//协议类型
   int userid;//
     int imgid;
    int status;
     char nick[30];
    char feeling[100];

     PROT_FRIENG_INFO():prot_type(DEF_PROT_FRIENG_INFO),
                       userid(0),imgid(0),status(USER_STATUS_ONLINE),
                       nick{0},feeling{0}
    {}
};
//聊天请求协议
struct PROT_CHAT_INFO_RQ
{
     prottype prot_type;//协议类型
    int myid;
     int friendid;
    char msg[MSG_LEN];
     PROT_CHAT_INFO_RQ():prot_type(DEF_PROT_CHAT_INFO_RQ),
        myid(0),friendid(0),msg{0}{}
};

//聊天回复协议
struct PROT_CHAT_INFO_RS
{
    prottype prot_type;//协议类型
    int myid;
    int friendid;
    int result;
    PROT_CHAT_INFO_RS():prot_type(DEF_PROT_CHAT_INFO_RS),
        myid(0),friendid(0),result(CHAT_RESULT_SUCC){}
};
//添加好友请求
struct PROT_ADD_FRIEND_RQ
{
   prottype prot_type;//协议类型
    int myid;
   char mynick[30];
    char frinick[30];
   PROT_ADD_FRIEND_RQ():prot_type(DEF_PROT_ADD_FRIEND_RQ),myid(0),mynick{0},frinick{0}{}
};
//回复好友请求
struct PROT_ADD_FRIEND_RS
{
     prottype prot_type;//协议类型
    int result;
     int destid;
    char destnick[30];
     int myid;
    char mynick[30];


    PROT_ADD_FRIEND_RS():prot_type(DEF_PROT_ADD_FRIEND_RS),result(ADDFRI_RESULT_AGREE),
        destid(0),destnick{0},myid(0),mynick{0}{}

};
//好友离线
struct PROT_FRIEND_OFFLINE
{
    prottype prot_type;//协议类型
    int userid;
    int status;
    PROT_FRIEND_OFFLINE():prot_type(DEF_PROT_FRIEND_OFFLINE),userid(0),
        status(USER_STATUS_OFFLINE){}
};
//文件传输请求
struct PROT_FILE_TRANSFER_RQ
{
    prottype prot_type;//协议类型
    int myid;
    int friendid;
    int fileId;
    char fileName[DEF_FILENAME_LEN];
    int fileSize;
    PROT_FILE_TRANSFER_RQ():prot_type(DEF_PROT_FILE_TRANSFER_RQ),
        myid(0),friendid(0),fileId(0),fileName{0},fileSize(0){}
};
//文件传输回复
struct PROT_FILE_TRANSFER_RS
{
    prottype prot_type;//协议类型
    int myid;
    int friendid;
    int fileId;
    int result;
    PROT_FILE_TRANSFER_RS():prot_type(DEF_PROT_FILE_TRANSFER_RS),
        myid(0),friendid(0),fileId(0),result(0){}
};
//文件数据块
struct PROT_FILE_DATA
{
    prottype prot_type;//协议类型
    int myid;
    int friendid;
    int fileId;
    int chunkIndex;
    int dataLen;
    char data[MSG_LEN];
    PROT_FILE_DATA():prot_type(DEF_PROT_FILE_DATA),
        myid(0),friendid(0),fileId(0),chunkIndex(0),dataLen(0),data{0}{}
};
//文件传输结束
struct PROT_FILE_TRANSFER_END
{
    prottype prot_type;//协议类型
    int myid;
    int friendid;
    int fileId;
    PROT_FILE_TRANSFER_END():prot_type(DEF_PROT_FILE_TRANSFER_END),
        myid(0),friendid(0),fileId(0){}
};
//创建群聊请求
struct PROT_GROUP_CREATE_RQ
{
    prottype prot_type;//协议类型
    int userId;
    char groupName[DEF_GROUP_NAME_LEN];
    PROT_GROUP_CREATE_RQ():prot_type(DEF_PROT_GROUP_CREATE_RQ),
        userId(0),groupName{0}{}
};
//创建群聊回复
struct PROT_GROUP_CREATE_RS
{
    prottype prot_type;//协议类型
    int groupId;
    int result;
    char groupName[DEF_GROUP_NAME_LEN];
    PROT_GROUP_CREATE_RS():prot_type(DEF_PROT_GROUP_CREATE_RS),
        groupId(0),result(0),groupName{0}{}
};
//群信息
struct PROT_GROUP_INFO
{
    prottype prot_type;//协议类型
    int groupId;
    char groupName[DEF_GROUP_NAME_LEN];
    int memberCount;
    int creatorId;
    PROT_GROUP_INFO():prot_type(DEF_PROT_GROUP_LIST),
        groupId(0),groupName{0},memberCount(0),creatorId(0){}
};
//群消息请求
struct PROT_GROUP_MSG_RQ
{
    prottype prot_type;//协议类型
    int groupId;
    int myid;
    char mynick[DEF_INFO_LEN];
    char msg[MSG_LEN];
    PROT_GROUP_MSG_RQ():prot_type(DEF_PROT_GROUP_MSG_RQ),
        groupId(0),myid(0),mynick{0},msg{0}{}
};
//群消息回复
struct PROT_GROUP_MSG_RS
{
    prottype prot_type;//协议类型
    int groupId;
    int myid;
    int result;
    PROT_GROUP_MSG_RS():prot_type(DEF_PROT_GROUP_MSG_RS),
        groupId(0),myid(0),result(0){}
};
//加入群聊请求
struct PROT_GROUP_JOIN_RQ
{
    prottype prot_type;//协议类型
    int userId;
    int groupId;
    PROT_GROUP_JOIN_RQ():prot_type(DEF_PROT_GROUP_JOIN_RQ),
        userId(0),groupId(0){}
};
//群成员列表请求
struct PROT_GROUP_MEMBER_LIST_RQ
{
    prottype prot_type;//协议类型
    int userId;
    int groupId;
    PROT_GROUP_MEMBER_LIST_RQ():prot_type(DEF_PROT_GROUP_MEMBER_INFO),
        userId(0),groupId(0){}
};
//群成员信息
struct PROT_GROUP_MEMBER_INFO
{
    prottype prot_type;//协议类型
    int groupId;
    int userId;
    char nick[30];
    int imgid;
    int status;
    PROT_GROUP_MEMBER_INFO():prot_type(DEF_PROT_GROUP_MEMBER_INFO),
        groupId(0),userId(0),nick{0},imgid(0),status(0){}
};
//群文件传输请求
struct PROT_GROUP_FILE_TRANSFER_RQ
{
    prottype prot_type;//协议类型
    int userId;
    int groupId;
    int fileId;
    char fileName[DEF_FILENAME_LEN];
    int fileSize;
    PROT_GROUP_FILE_TRANSFER_RQ():prot_type(DEF_PROT_GROUP_FILE_TRANSFER_RQ),
        userId(0),groupId(0),fileId(0),fileName{0},fileSize(0){}
};
//删除好友请求
struct PROT_DELETE_FRIEND_RQ
{
    prottype prot_type;
    int myid;
    char mynick[30];
    char frinick[30];
    PROT_DELETE_FRIEND_RQ():prot_type(DEF_PROT_DELETE_FRIEND_RQ),
        myid(0),mynick{0},frinick{0}{}
};
//删除好友回复
struct PROT_DELETE_FRIEND_RS
{
    prottype prot_type;
    int result;
    int myid;
    char mynick[30];
    int friendid;
    char frinick[30];
    PROT_DELETE_FRIEND_RS():prot_type(DEF_PROT_DELETE_FRIEND_RS),
        result(DELFRI_RESULT_SUCC),myid(0),mynick{0},friendid(0),frinick{0}{}
};


#endif




























