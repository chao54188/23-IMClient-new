# pragma once
#include "INet.h"
class TcpClient : public INet {
public:
	TcpClient (INetMediator* p);
	~TcpClient();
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
	// 线程函数（接收数据，调用 recvData()）
	static unsigned __stdcall recvThread(void* lpVoid);
};