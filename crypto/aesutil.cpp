#include "aesutil.h"
#include <windows.h>
#include <bcrypt.h>
#include <mutex>
#include <cstring>

// 固定对称密钥（16 字节 = AES-128），客户端与服务器必须保持一致。
// 课程项目简化处理；生产环境应在登录时协商会话密钥。
static const unsigned char AES_KEY[16] = {
    0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
    0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
};

static BCRYPT_ALG_HANDLE g_alg = nullptr;
static BCRYPT_KEY_HANDLE g_key = nullptr;
// 发送在 GUI 线程、接收在 recv 线程，共享密钥句柄需要加锁
static std::mutex g_mutex;

// 进程内惰性初始化：算法句柄（AES/CBC）+ 密钥句柄，进程结束由系统回收
static bool initCrypto()
{
    if (g_alg && g_key) return true;

    if (BCryptOpenAlgorithmProvider(&g_alg, BCRYPT_AES_ALGORITHM, nullptr, 0) != 0) {
        g_alg = nullptr;
        return false;
    }
    if (BCryptSetProperty(g_alg, BCRYPT_CHAINING_MODE,
                          (PUCHAR)BCRYPT_CHAIN_MODE_CBC,
                          sizeof(BCRYPT_CHAIN_MODE_CBC), 0) != 0) {
        BCryptCloseAlgorithmProvider(g_alg, 0);
        g_alg = nullptr;
        return false;
    }
    if (BCryptGenerateSymmetricKey(g_alg, &g_key, nullptr, 0,
                                   (PUCHAR)AES_KEY, sizeof(AES_KEY), 0) != 0) {
        BCryptCloseAlgorithmProvider(g_alg, 0);
        g_alg = nullptr;
        g_key = nullptr;
        return false;
    }
    return true;
}

int aesEncryptPacket(const char* plain, int plainLen, char* out, int outCap)
{
    if (!plain || plainLen < 0 || !out || outCap < plainLen + 32)
        return -1;

    std::lock_guard<std::mutex> lock(g_mutex);
    if (!initCrypto()) return -1;

    // 每个包生成随机 IV：同一明文两次加密密文不同
    unsigned char iv[16] = { 0 };
    if (BCryptGenRandom(nullptr, iv, sizeof(iv), BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0)
        return -1;

    // IV 随密文一起发送（IV 可公开，但必须随机）
    memcpy(out, iv, sizeof(iv));

    // BCryptEncrypt 会原地推进传入的 pbIV，必须用工作副本，
    // 否则 out 里的 IV 会被改写成最后一个密文块
    unsigned char ivWork[16];
    memcpy(ivWork, iv, sizeof(iv));

    ULONG ctLen = 0;
    NTSTATUS st = BCryptEncrypt(g_key, (PUCHAR)plain, (ULONG)plainLen, nullptr,
                                ivWork, sizeof(ivWork),
                                (PUCHAR)out + 16, (ULONG)(outCap - 16),
                                &ctLen, BCRYPT_BLOCK_PADDING);
    if (st != 0) return -1;
    return 16 + (int)ctLen;
}

int aesDecryptPacket(const char* in, int inLen, char* out, int outCap)
{
    if (!in || inLen < 16 || !out || outCap < inLen)
        return -1;

    std::lock_guard<std::mutex> lock(g_mutex);
    if (!initCrypto()) return -1;

    unsigned char ivWork[16];
    memcpy(ivWork, in, 16);

    ULONG plainLen = 0;
    // 输入长度不是 16 的倍数时返回 STATUS_INVALID_BUFFER_SIZE，天然充当完整性校验
    NTSTATUS st = BCryptDecrypt(g_key, (PUCHAR)in + 16, (ULONG)(inLen - 16), nullptr,
                                ivWork, sizeof(ivWork),
                                (PUCHAR)out, (ULONG)outCap,
                                &plainLen, BCRYPT_BLOCK_PADDING);
    if (st != 0) return -1;
    return (int)plainLen;
}
