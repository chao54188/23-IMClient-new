#pragma once

// AES-128-CBC 包加解密工具（Windows BCrypt 实现）
// 线格式：[16字节随机IV][PKCS#7填充后的密文]

// 加密：plain/plainLen -> out 写入 IV||密文，返回总长度；失败返回 -1
// outCap 需 >= plainLen + 32（IV 16 字节 + 填充最多 16 字节）
int aesEncryptPacket(const char* plain, int plainLen, char* out, int outCap);

// 解密：in/inLen（IV||密文）-> out 写入明文，返回明文长度；失败返回 -1
// outCap 需 >= inLen
int aesDecryptPacket(const char* in, int inLen, char* out, int outCap);
