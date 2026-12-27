#include "TcpServerMediator.h"
#include"./net/TcpServer.h"
TcpServerMediator::~TcpServerMediator(){
	if (m_pNet) {
		delete m_pNet;
		m_pNet = nullptr;
	}
}

TcpServerMediator::TcpServerMediator()
{
	m_pNet = new TcpServer(this);

}

bool TcpServerMediator::openNet()
{
	return m_pNet->initNet();
}

void TcpServerMediator::closeNet()
{
	m_pNet->unInitNet();
}

void TcpServerMediator::transmitData(char* data, int len, unsigned long from)
{
	
	// 测试代码：打印接收到的数据，给客户端回一个消息
	cout << "TcpServerMediator::transmitData:" << data << endl;
	char s[] = "hahahah";
	sendData(s, sizeof(s), from);
}

bool TcpServerMediator::sendData(char* data, int len, unsigned long to)
{
	return m_pNet->sendData(data, len, to);
}
