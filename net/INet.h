#pragma once

#define _WINSOCK_DEPRECATED_NO_WARNINGS 

#include <winsock2.h>   // 包含 inet_addr 所需的头文件
#pragma comment(lib, "ws2_32.lib")
#include<process.h>
#include"def.h"
#include<iostream>
using namespace std;

class INetMediator;
class INet {
public:
	INet():m_sock(INVALID_SOCKET),m_handle(nullptr),m_bRunning(true),m_pMediator(nullptr) {}
	virtual ~INet() {}
	//初始化网络
	virtual bool initNet() = 0;
	//关闭网络
	virtual void unInitNet() = 0;
	//接收数据
	virtual void recvData() = 0;
	//发送数据
	//发送数据
//data：要发送的数据内容
//len：发动数据的长度
//to：发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁
	
	virtual bool sendData(char* data, int len, unsigned long to) = 0;
protected:
	SOCKET m_sock; // 新增：UDP套接字
	HANDLE m_handle;
	bool m_bRunning;
	INetMediator* m_pMediator;
};