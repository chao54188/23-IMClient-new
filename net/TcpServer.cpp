# pragma once
#include "TcpServer.h"
#include "../mediator/INetMediator.h"
#include "../crypto/aesutil.h"

using namespace std;
TcpServer::TcpServer(INetMediator* p)
{
    m_pMediator = p;
}

TcpServer::~TcpServer()
{
}
// 初始化网络
bool TcpServer::initNet()
{
    // 1. 加载Winsock库
    WORD version = MAKEWORD(2, 2);
    WSADATA data = {};
    int err = WSAStartup(version, &data);
    if (err != 0) {
        cout << "WSA Startup fail" << endl;
        return false;
    }
    if (HIBYTE(data.wVersion) != 2 || LOBYTE(data.wVersion) != 2) {
        cout << "WSAStartup version error" << endl;
        WSACleanup();
        return false;
    }
    cout << "WSAStartup success" << endl;

    // 2. 创建TCP套接字
    m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_sock == INVALID_SOCKET) {
        cout << "socket error:" << WSAGetLastError() << endl;
        WSACleanup();
        return false;
    }
    cout << "socket success" << endl;

    // 3. 绑定IP和端口号
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(TCP_PORT);
    addr.sin_addr.S_un.S_addr = INADDR_ANY; // 监听所有网卡
    err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
    if (err == SOCKET_ERROR) {
        cout << "bind error:" << WSAGetLastError() << endl;
        closesocket(m_sock);
        
        return false;
    }
    cout << "bind success" << endl;

    // 4. 监听连接
    err = listen(m_sock, TCP_LISTEN_MAX); 
    if (err == SOCKET_ERROR) {
        cout << "listen error:" << WSAGetLastError() << endl;

        return false;
    }
    cout << "listen success, waiting for client..." << endl;

    // 5. 创建接受连接的线程
    m_handle = (HANDLE)_beginthreadex(nullptr, 0, &acceptThread, this, 0, nullptr);
    return true;

}
//接收链接的线程函数(循环接受链接)
unsigned _stdcall TcpServer::acceptThread(void* lpVoid) {
    TcpServer* pThis = (TcpServer*)lpVoid;
    unsigned int threadId = 0;
    HANDLE handle = nullptr;

    SOCKET sock = INVALID_SOCKET;
    sockaddr_in addrClient = {};
    int sizeAddr = sizeof(addrClient);
    while (pThis->m_bRunning) {
        //循环，每次连接成功都会产生一个socket，只能跟当前客户端通信
        sock = accept(pThis->m_sock, (sockaddr*)&addrClient, &sizeAddr);
        if (INVALID_SOCKET == sock) {
            //接受链接失败
            cout << "TcpServer::acceptThread error:" << endl;
        }
        else {
            //接受链接成功——打印出这个日志，才说明客户端和服务端连接成功
            cout << "TcpServer::acceptThread success" << inet_ntoa(addrClient.sin_addr) << endl;
            //给当前客户端创建一个接收数据的线程
           handle = (HANDLE)_beginthreadex(nullptr, 0, &recvThread, pThis, 0, &threadId);
            //保存线程id和socket
            pThis->m_mapThreadIdToSocket[threadId] = sock;
            //保存线程句柄
            pThis->m_listHandle.push_back(handle);
        }
    }
    return 1;
}
//接受数据的线程函数
unsigned _stdcall TcpServer::recvThread(void* lpVoid)
{
    TcpServer* pThis = (TcpServer*)lpVoid;
    pThis->recvData();
    return 1;
}
// 关闭网络
void TcpServer::unInitNet()
{
    // 通知 accept 线程退出循环，防止在已关闭的 socket 上死循环
    m_bRunning = false;

    // 关闭监听套接字
    if (m_sock != INVALID_SOCKET) {
        closesocket(m_sock);
        m_sock = INVALID_SOCKET;
    }

    // 回收线程资源
    if (m_handle != nullptr) {
        if (WaitForSingleObject(m_handle, 5000) == WAIT_TIMEOUT) {
            TerminateThread(m_handle, -1);
        }
        CloseHandle(m_handle);
        m_handle = nullptr;
    }

    // 卸载Winsock库
    WSACleanup();
    cout << "server uninit success" << endl;
}
// 接收数据
void TcpServer::recvData()
{//休眠5秒给创建recvTHread线程的代码把socket保存到map中一点时间
    Sleep(5);
    // 从map中取出当前线程对应的socket

// 获取当前线程的id
    unsigned int threadId = GetCurrentThreadId();
    // 根据id取出socket
    SOCKET sock = INVALID_SOCKET;
    if (m_mapThreadIdToSocket.count(threadId) > 0) {
        sock = m_mapThreadIdToSocket[threadId];
    }
    else {
        cout << "TcpServer::recvData error" << endl;
        return;
    }
    int nRecvNum = 0; //存储实际接收数据的长度
    int packSize = 0; //存储数据包长度
    int nOffset = 0;	//记录一个包累计接收的数据长度
    while (m_bRunning) {
        //一个包累计接收的数据长度
        nOffset = 0;
        //先接收数据长度
        nRecvNum = recv(sock, (char*)&packSize, sizeof(int), 0);
        if (nRecvNum > 0) {
            //校验长度合法性：至少一个IV，去掉IV后必须是16的倍数，且不超过上限
            if (packSize < 16 || (packSize - 16) % 16 != 0 || packSize > MAX_PACK_SIZE) {
                cout << "TcpServer::recvData invalid packSize:" << packSize << endl;
                break;
            }
            //接收数据内容(IV+密文)
            //按照数据包的长度先new一个接收数据的空间
            char* packBuf = new char[packSize];
            //接收数据内容
            while (packSize > 0) {
                nRecvNum /*一次接收数据的长度*/ = recv(sock, packBuf + nOffset,/*写入空间的起始地址*/
                    packSize - nOffset,/*剩余多少空间*/ 0);
                if (nRecvNum > 0)
                {
                    nOffset += nRecvNum;
                    packSize -= nRecvNum;
                }
                else {
                    cout << "TcpServer::recvData error2:" << WSAGetLastError() << endl;
                    break;
                }
            }
            //解密：明文缓冲由kernel负责回收，密文缓冲在此回收
            char* plainBuf = new char[nOffset];
            int plainLen = aesDecryptPacket(packBuf, nOffset, plainBuf, nOffset);
            delete[] packBuf;
            if (plainLen <= 0) {
                delete[] plainBuf;
                cout << "TcpServer::recvData decrypt fail, drop packet" << endl;
                continue;
            }
            //把解密后的明文传给中介者类
            m_pMediator->transmitData(plainBuf, plainLen, sock);
        }
        else {
            cout << "TcpServer::recvData error1:" << WSAGetLastError() << endl;
            break;
        }
    }
}
// 发送数据
	// data: 要发送的数据内容
	// len: 发动数据的长度
	// to: 发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁，是uint类型
bool TcpServer::sendData(char* data, int len, unsigned long to)
{// 1. 校验参数合法性
    if (!data || len <= 0 || to == INVALID_SOCKET) {
        cout << "TcpServer::sendData parameter error" << endl;
        return false;
    }

    // 2. 加密：用临时缓冲，不修改调用方的数据
    char* encBuf = new char[len + 32];
    int encLen = aesEncryptPacket(data, len, encBuf, len + 32);
    if (encLen <= 0) {
        delete[] encBuf;
        cout << "TcpServer::sendData encrypt error" << endl;
        return false;
    }

    // 3. 先发加密后数据的长度encLen
    int nSendNum = send(to, (char*)&encLen, sizeof(int), 0);
    if (nSendNum == SOCKET_ERROR) {
        delete[] encBuf;
        cout << "TcpServer::sendData error0:" << WSAGetLastError() << endl;
        return false;
    }

    // 4. 再发数据内容（IV+密文）
    int nSendNum1 = send(to, encBuf, encLen, 0);
    delete[] encBuf;
    if (nSendNum1 == SOCKET_ERROR) {
        cout << "TcpServer::sendData error1:" << WSAGetLastError() << endl;
        return false;
    }

	return true;
}
