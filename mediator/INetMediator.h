# pragma once
#include<QObject>
class INet;
class INetMediator:public QObject  {
    Q_OBJECT
    public:
         INetMediator();
        virtual~INetMediator();
			// 打开网络
			virtual bool openNet() = 0;
			// 关闭网络
			virtual void closeNet() = 0;
			// 转发数据（把net接收到的数据转给kernel）
			// data: 要转发的数据是什么
			// len: 转发的数据的长度
			// from: 数据从哪来的，在UDP中IP决定了数据从哪来，是ulong类型，在TCP中SOCKET决定了数据从哪来，是uin virtual void transmitData(char* data, int len, unsigned long from)=0;
			// 发送数据
			// data: 要发送的数据内容
			// len: 发送数据的长度
			
			
		 virtual	void transmitData(char* data, int len, unsigned long from)=0;
			//发送数据
			//data:要发送的数据内容
			//len:发送数据的长度
			//to:发给谁，在UDP中IP决定了发给谁，是ulong类型，在TCP中SOCKET决定了发给谁，是uint类型
			virtual bool sendData(char* data, int len, unsigned long to) = 0;
protected:
				INet* m_pNet;

		};
