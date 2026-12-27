# IM 即时通讯客户端

基于 C++17 与 Qt 的 Windows 即时通讯客户端，覆盖账号、好友、单聊、群聊、文件传输和通信加密等模块。

## 功能

- 注册、登录及结果提示。
- 好友列表、添加/删除好友、在线/离线状态。
- 单聊、群聊、创建/加入群聊、群成员与未读消息提示。
- 一对一文件传输、群文件传输：申请、分块发送、接收进度和结束通知。
- TCP/UDP 网络层封装，接收端使用独立线程与框架信号槽投递数据。

## 网络与安全实现

- `net/TcpClient.cpp`、`net/TcpServer.cpp`、`net/UDP.cpp`：WinSock 收发与线程管理。
- `def/def.h`：基于结构体的自定义协议定义，包括注册登录、聊天、好友、群聊、文件和群文件等报文。
- `crypto/aesutil.cpp`：使用 Windows BCrypt 实现 AES-128-CBC 加解密，报文使用随机 IV。
- `kernel.cpp`：协议分发、好友/群状态、聊天和文件收发业务逻辑。
- `mainwidget.cpp`、`chatwidget.cpp`、`loginwidget.cpp`：桌面端界面与交互。

> 说明：当前界面启动时使用 TCP 客户端连接服务端；`net/` 中也包含 TCP 服务端与 UDP 实现。AES 使用课程示例的固定 16 字节密钥，仅用于学习报文加密流程，**不应用于生产环境**，生产环境应使用安全的密钥协商与存储方案。

## 构建

- Windows 10/11、Qt 6（含 `core5compat`、Widgets）、MinGW 64-bit、C++17。
- 使用 Qt Creator 打开 `23-IMClient-new.pro`，配置 Kit 后构建。
- 链接库：`ws2_32`、`bcrypt`。

项目中的服务器地址、端口等配置需结合实际运行环境修改；若只需查看与复现客户端，请先准备与之协议匹配的 IM 服务端。

## 目录

```text
23-IMClient-new/
├── kernel.cpp / kernel.h        # 业务核心与协议分发
├── loginwidget.*                # 注册/登录界面
├── mainwidget.*                 # 主界面、好友/群聊窗口管理
├── chatwidget.*                 # 单聊与群聊窗口
├── frienditem.*                 # 好友列表项
├── def/def.h                    # 业务协议结构
├── net/                         # TCP/UDP 底层收发
├── mediator/                    # 网络中介层
├── crypto/                      # AES-CBC 报文加解密
├── images/, tx/                 # 界面图片资源
└── 23-IMClient-new.pro           # Qt 工程
```

## 说明

本项目为个人学习与实践项目，第三方组件及接口以各自许可为准。
