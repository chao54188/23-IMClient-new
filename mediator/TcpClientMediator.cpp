#include "TcpClientMediator.h"
#include"./net/TcpClient.h"
TcpClientMediator::TcpClientMediator()
{
	m_pNet = new TcpClient(this);
}

TcpClientMediator::~TcpClientMediator()
{
	if (m_pNet) {
		delete m_pNet;
		m_pNet = nullptr;
	}
}

bool TcpClientMediator::openNet()
{
	return m_pNet->initNet();
}

void TcpClientMediator::closeNet()
{
	m_pNet->unInitNet();
}

void TcpClientMediator::transmitData(char* data, int len, unsigned long from)
{
    emit  signals_recvServerData(data,len,from);
}

bool TcpClientMediator::sendData(char* data, int len, unsigned long to)
{
	return m_pNet->sendData(data, len, to);
}
