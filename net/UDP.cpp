# pragma once

#include"Udp.h"
#include "../mediator/INetMediator.h"

using namespace std;

	Udp::Udp(INetMediator* p)
	{
		m_pMediator = p;
	}
	Udp::~Udp()
	{
		unInitNet();
	}
	// 初始化网络（加载库、创建UDP套接字、绑定IP和端口号）
	bool Udp::initNet()
	{
		//1、加载库
		WORD version = MAKEWORD(2, 2);
		WSADATA data = {};
		int err = WSAStartup(version, &data);
		if (0 != err) {
			cout << "WSA Startup fail" << endl;
			return true;
		}
		if (2 != HIBYTE(data.wVersion) || 2 != LOBYTE(data.wVersion)) {
			cout << "WSAStartup version error" << endl;
			return false;
		}
		else {
			cout << "WSAStartup success" << endl;
		}


		//2、创建UDP套接字
		m_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
		if (INVALID_SOCKET == m_sock) {
			cout << "socket error:" << WSAGetLastError() << endl;
			return false;
		}
		else {
			cout << "socket success" << endl;
		}

		//3、绑定ip和端口号
		sockaddr_in addr = {};
		addr.sin_family = AF_INET;
		//魔鬼数字：数字会增加代码阅读和理解的难度，把数字定义成宏
		addr.sin_port = htons(UDP_PORT);
		addr.sin_addr.S_un.S_addr = ADDR_ANY;
		err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
		if (SOCKET_ERROR == err) {
			cout << "bind error:" << WSAGetLastError() << endl;
			return false;
		}
		else {
			cout << "bind success" << endl;
		}
		//4、创建接收数据的线程
//CreateThread()和ExitThread()是一对，如果在线程中使用了C++运行时库(例如strcpy)
//申请空间不释放，ExitThread()也不会释放空，就会造成内存泄漏
//_beginthreadex()和_endthreadex()是一对,_endthreadex()会先回收空间，再调用ExitThread()
		_beginthreadex(nullptr/*线程的安全级别，nullptr代表使用默认的安全级别*/,
			0/*线程堆栈大小，0代表使用默认堆栈大小，1M*/,
			&recvThread/*线程函数的起始地址，线程函数就是线程要执行的代码所在的函数*/,
			this/*线程函数的参数列表*/,0/*线程初始化标志位，0代表创建即运行，另一种是挂起*/,
			nullptr/*输出参数，创建线程以后，操作系统给线程配的id*/);
		return true;
	}
	
		 //线程函数(接收数据，调用recvData())
		 unsigned _stdcall Udp::recvThread(void* lpVoid)
		 {
		 Udp * pThis = (Udp*)lpVoid;
		 pThis->recvData();
		 return 1;
		 }
	
	// 关闭网络（关闭套接字、卸载库）
	void Udp::unInitNet()
	{
		//关闭网络(关闭套接字、卸载库)
	//1、关闭套接字
			if (m_sock && INVALID_SOCKET != m_sock) {
				closesocket(m_sock);
			}
			//2、卸载库
			WSACleanup();

			//3、回收线程资源
//创建线程的时候，操作系统会给每个线程分配3个资源：线程id，句柄，内核对象，使用计数器是2
//回收线程资源就是让计数器变成0：1、结束线程工作；2、关闭句柄
			if (m_handle) {
				//1、结束线程工作
				m_bRunning = false;
				//等一会，判断线程是否推出循环
				if (WAIT_TIMEOUT/*等待超时，等待线程5000ms以后还没有退出*/ 
					== WaitForSingleObject(m_handle, 5000/*等多长时间，单位是ms*/))
				{
					//强制杀死线程(不要一开始就强制杀死线程)
					TerminateThread(m_handle, -1);
				}
				//2、关闭句柄
				CloseHandle(m_handle);
				m_handle = nullptr;
			}
	}



		//接收数据
	void Udp::recvData()
	{
		int nRecvNum = 0;
		char recvBuf[4096] = "";
		sockaddr_in addrFrom = {};
		int addrSize = sizeof(addrFrom);
		//循环接收数据
		while (m_bRunning) {
			nRecvNum = recvfrom(m_sock, recvBuf, sizeof(recvBuf), 0, (sockaddr*)&addrFrom, &addrSize);
			if (nRecvNum > 0) {
				//接收数据成功，按照数据的长度申请一个新的空间
				char* packBuf = new char[nRecvNum];
				//把接收到的数据拷贝到新空间中
				memcpy(packBuf, recvBuf, nRecvNum);
				//：把新空间的数据传给中介者类transmitData(新空间在kernel类中回收)
				m_pMediator->transmitData(packBuf, nRecvNum, addrFrom.sin_addr.S_un.S_addr);
			}
			else {
				cout << "Udp::recvData error:" << endl;
				break;
			}
		}
	}
	// 发送数据
	// data: 要发送的数据内容
	// len: 发动数据的长度
	// to: 发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁，是uint类型
	bool Udp::sendData(char* data, int len, unsigned long to)
	{
		//1、判断参数合法性
		if (!data || len <= 0) {
			cout << "Udp::sendData paramater error" << endl;
			return false;
		}
		//2、发送数据
		sockaddr_in addrTo = {};
		addrTo.sin_family = AF_INET;
		addrTo.sin_port = htons(UDP_PORT);
		addrTo.sin_addr.S_un.S_addr = to;
		int nSendNum = sendto(m_sock, data, len, 0, (sockaddr*)&addrTo, sizeof(addrTo));
		if (SOCKET_ERROR == nSendNum) {
			cout << "Udp::sendData error:" << WSAGetLastError() << endl;
			return false;
		}
		return true;
	}