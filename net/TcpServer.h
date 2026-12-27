# pragma once
#include "INet.h"
#include <vector>
#include<map>
#include<list>
using namespace std;
class TcpServer : public INet {
public:
	TcpServer(INetMediator* p);
	~TcpServer();
	// 初始化网络
	bool initNet();
	// 关闭网络
	void unInitNet();
	// 接收数据
	void recvData();
	// 发送数据
	// data: 要发送的数据内容
	// len: 发动数据的长度
	// to: 发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁，是uint类型
	bool sendData(char* data, int len, unsigned long to);
	// 接受连接的线程函数
	static unsigned __stdcall acceptThread(void* lpVoid);
	//接受数据的线程函数
;
	static unsigned __stdcall recvThread(void* lpVoid);
private:
	// 保存线程id和socket
	map<unsigned int, SOCKET> m_mapThreadIdToSocket;
	// 保存线程句柄
	list<HANDLE> m_listHandle;
};