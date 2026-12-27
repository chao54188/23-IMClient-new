#include "TcpClient.h"
#include "../mediator/INetMediator.h"
#include "../crypto/aesutil.h"

using namespace std;

TcpClient::TcpClient(INetMediator* p)
{

		m_pMediator = p;
}

TcpClient::~TcpClient()
{
}
//初始化网络(加载库、创建TCP套接字、连接服务端、创建接收数据的线程)
bool TcpClient::initNet()
{//1、加载库
	WORD version = MAKEWORD(2, 2);
	WSADATA data = {};
	int err = WSAStartup(version, &data);
	if (0 != err) {
		cout << "WSA Startup fail" << endl;
		return false;
	}
	if (2 != HIBYTE(data.wVersion) || 2 != LOBYTE(data.wVersion)) {
		cout << "WSAStartup version error" << endl;
		return false;
	}
	else {
		cout << "WSAStartup success" << endl;
	}


	//2、创建TCP套接字
	m_sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (INVALID_SOCKET == m_sock) {
		cout << "socket error:" << WSAGetLastError() << endl;
		return false;
	}
	else {
		cout << "socket success" << endl;
	}
	//3、绑定ip和端口号
	sockaddr_in serverAddr = {};
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(TCP_PORT); // 服务端端口（和服务端保持一致）
	serverAddr.sin_addr.S_un.S_addr = inet_addr("127.0.0.1");
	err = connect(m_sock, (sockaddr*)&serverAddr, sizeof(serverAddr));
	if (err == SOCKET_ERROR) {
		cout << "connect error:" << WSAGetLastError() << endl;
		return false;
	}
	else {
		cout << "connect success" << endl;
	}

	m_handle = (HANDLE)_beginthreadex(nullptr/*线程的安全级别，nullptr代表使用默认的安全级别*/,
		0/*线程堆栈大小，0代表使用默认堆栈大小，1M*/,
		&recvThread/*线程函数的起始地址，线程函数就是线程要执行的代码所在的函数*/,
		this/*线程函数的参数列表*/, 0/*线程初始化标志位，0代表创建即运行，另一种是挂起*/,
		nullptr/*输出参数，创建线程以后，操作系统给线程配的id*/);
    return true;
}

//接受数据的函数
 //线程函数(接收数据，调用recvData())
unsigned _stdcall TcpClient::recvThread(void* lpVoid)
{
	TcpClient* pThis = (TcpClient*)lpVoid;
	pThis->recvData();
	return 1;
}
// 关闭网络（关闭套接字，卸载库，回收线程资源）
void TcpClient::unInitNet()
{	//关闭网络(关闭套接字、卸载库)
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
// 接收数据

void TcpClient::recvData()
{
	int nRecvNum = 0; //存储实际接收数据的长度
	int packSize = 0; //存储数据包长度
	int nOffset = 0;	//记录一个包累计接收的数据长度
	while (m_bRunning) {
        //一个包累计接收的数据长度
        nOffset = 0;
		//先接收数据长度
		nRecvNum = recv(m_sock, (char*)&packSize, sizeof(int), 0);
		if (nRecvNum > 0) {
			//校验长度合法性：至少一个IV，去掉IV后必须是16的倍数，且不超过上限
			if (packSize < 16 || (packSize - 16) % 16 != 0 || packSize > MAX_PACK_SIZE) {
				cout << "TcpClient::recvData invalid packSize:" << packSize << endl;
				break;
			}
			//接收数据内容(IV+密文)
			//按照数据包的长度先new一个接收数据的空间
			char* packBuf = new char[packSize];
			//接收数据内容
			while (packSize > 0) {
				nRecvNum /*一次接收数据的长度*/ = recv(m_sock, packBuf + nOffset,/*写入空间的起始地址*/
					packSize - nOffset,/*剩余多少空间*/ 0);
				if (nRecvNum > 0)
				{
					nOffset += nRecvNum;
					packSize -= nRecvNum;
				}
				else {
					cout << "TcpClient::recvData error2:" << WSAGetLastError() << endl;
					break;
				}
			}
			//解密：明文缓冲由kernel负责回收，密文缓冲在此回收
			char* plainBuf = new char[nOffset];
			int plainLen = aesDecryptPacket(packBuf, nOffset, plainBuf, nOffset);
			delete[] packBuf;
			if (plainLen <= 0) {
				delete[] plainBuf;
				cout << "TcpClient::recvData decrypt fail, drop packet" << endl;
				continue;
			}
			//把解密后的明文传给中介者类
			m_pMediator->transmitData(plainBuf, plainLen, m_sock);

		}
		else {
			cout << "TcpClient::recvData error1:" << WSAGetLastError() << endl;
			break;
		}
	}
}
	
// 发送数据
// data: 要发送的数据内容
// len: 发动数据的长度
// to: 发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁，是uint类型
bool TcpClient::sendData(char* data, int len, unsigned long to)
{
	//1、校验参数合法性
	if (!data || len <= 0) {
		cout << "TcpClient::sendData paramater error" << endl;
		return false;
	}
	//2、加密：用临时缓冲，不修改调用方的数据
	char* encBuf = new char[len + 32];
	int encLen = aesEncryptPacket(data, len, encBuf, len + 32);
	if (encLen <= 0) {
		delete[] encBuf;
		cout << "TcpClient::sendData encrypt error" << endl;
		return false;
	}
	//3、先发加密后数据的长度encLen
	int nSendNum = send(m_sock, (char*)&encLen, sizeof(int), 0);
	if (SOCKET_ERROR == nSendNum) {
		delete[] encBuf;
		cout << "TcpClient::sendData error0:" << WSAGetLastError() << endl;
		return false;
	}
	//4.再发数据内容（IV+密文）

	int nSendNum1 = send(m_sock, encBuf, encLen, 0);
	delete[] encBuf;
	if (SOCKET_ERROR == nSendNum1) {
		cout << "TcpClient::sendData error1:" << WSAGetLastError() << endl;
		return false;
	}
    return true;
}
