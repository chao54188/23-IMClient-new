QT       += core gui core5compat

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
 LIBS += -lws2_32 -lbcrypt
SOURCES += \
    chatwidget.cpp \
    crypto/aesutil.cpp \
    frienditem.cpp \
    kernel.cpp \
    loginwidget.cpp \
    main.cpp \
    mainwidget.cpp \
    mediator/INetMediator.cpp \
    mediator/TcpClientMediator.cpp \
    mediator/TcpServerMediator.cpp \
    mediator/UDPMediator.cpp \
    net/TcpClient.cpp \
    net/TcpServer.cpp \
    net/UDP.cpp

HEADERS += \
    chatwidget.h \
    crypto/aesutil.h \
    def/def.h \
    frienditem.h \
    kernel.h \
    loginwidget.h \
    mainwidget.h \
    mediator/INetMediator.h \
    mediator/TcpClientMediator.h \
    mediator/TcpServerMediator.h \
    mediator/UdpMediator.h \
    net/INet.h \
    net/TcpClient.h \
    net/TcpServer.h \
    net/Udp.h \
    net/def.h

FORMS += \
    chatwidget.ui \
    frienditem.ui \
    loginwidget.ui \
    mainwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc

DISTFILES += \
    im客户端图片资源.zip \
    tx/0.png \
    tx/1.png \
    tx/10.png \
    tx/11.png \
    tx/12.png \
    tx/13.png \
    tx/14.png \
    tx/15.png \
    tx/16.png \
    tx/17.png \
    tx/18.png \
    tx/19.png \
    tx/2.png \
    tx/20.png \
    tx/21.png \
    tx/22.png \
    tx/23.png \
    tx/24.png \
    tx/25.png \
    tx/26.png \
    tx/27.png \
    tx/28.png \
    tx/29.png \
    tx/3.png \
    tx/30.png \
    tx/31.png \
    tx/32.png \
    tx/33.png \
    tx/34.png \
    tx/35.png \
    tx/4.png \
    tx/5.png \
    tx/6.png \
    tx/7.png \
    tx/8.png \
    tx/9.png
