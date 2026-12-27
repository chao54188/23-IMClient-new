#include "UdpMediator.h"
#include"./net/Udp.h"

UdpMediator::UdpMediator() 
{
	m_pNet = new Udp(this);
	
}
UdpMediator::~UdpMediator() {
	if (m_pNet) {
		delete m_pNet;
		m_pNet = nullptr;
	}
}
//打开网络
bool UdpMediator::openNet()
{
	return m_pNet->initNet() ;
}

void UdpMediator::closeNet()
{
	m_pNet->unInitNet();
}

void UdpMediator::transmitData(char* data, int len, unsigned long from)
{	//测试代码，打印收到的数据
	cout << "UdpMediator::recvData " << data << endl;
}

bool UdpMediator::sendData(char* data, int len, unsigned long to)
{
	return m_pNet->sendData(data,len,to);
}
