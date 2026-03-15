/**
 * CryptoService V2 - 使用 libsodium 优化加密服务
 * 
 * 改进点:
 * 1. 使用 Argon2id 密钥派生 (比 PBKDF2 更安全)
 * 2. 支持 XSalsa20-Poly1305 认证加密
 * 3. 更好的随机数生成
 * 4. 完整的错误处理
 */

#pragma once

#include <string>
#include <vector>
#include <optional>

namespace cs {

struct CryptoResult {
    bool success;
    std::string data;
    std::string error_message;
    
    static CryptoResult Ok(const std::string& data) {
        return {true, data, ""};
    }
    
    static CryptoResult Err(const std::string& msg) {
        return {false, "", msg};
    }
};

class CryptoServiceV2 {
public:
    static CryptoServiceV2& Instance();
    
    // ==================== 密钥派生 ====================
    
    /**
     * 使用 Argon2id 派生密钥 (推荐)
     * @param password 密码
     * @param salt Salt (建议 32 字节)
     * @param key_length 密钥长度 (默认 32 字节 = 256 位)
     * @param opslimit 操作次数 (libsodium_PSENSITIVE_INTERACTIVE 到 _SENSITIVE_MODERATE)
     * @param memlimit 内存限制 (bytes)
     */
    CryptoResult DeriveKeyArgon2(
        const std::string& password,
        const std::vector<unsigned char>& salt,
        size_t key_length = 32,
        int opslimit = 3,
        size_t memlimit = 67108864  // 64MB
    );
    
    /**
     * 使用 PBKDF2-HMAC-SHA256 派生密钥
     * @param password 密码
     * @param salt Salt
     * @param iterations 迭代次数 (建议 310000+)
     * @param key_length 密钥长度
     */
    CryptoResult DeriveKeyPBKDF2(
        const std::string& password,
        const std::vector<unsigned char>& salt,
        unsigned int iterations = 310000,
        size_t key_length = 32
    );
    
    // ==================== 认证加密 ====================
    
    /**
     * AES-256-GCM 加密 (标准方案)
     * @param plaintext 明文
     * @param key 密钥 (32 字节)
     * @return base64 编码的密文 (nonce + ciphertext + tag)
     */
    CryptoResult EncryptAES256GCM(
        const std::string& plaintext,
        const std::vector<unsigned char>& key
    );
    
    /**
     * XSalsa20-Poly1305 加密 (libsodium 推荐)
     * @param plaintext 明文
     * @param key 密钥 (32 字节)
     * @return base64 编码的密文 (nonce + ciphertext + mac)
     */
    CryptoResult EncryptXSalsa20(
        const std::string& plaintext,
        const std::vector<unsigned char>& key
    );
    
    // ==================== 解密 ====================
    
    /**
     * AES-256-GCM 解密
     * @param base64_ciphertext base64 编码的密文
     * @param key 密钥
     * @return 明文
     */
    CryptoResult DecryptAES256GCM(
        const std::string& base64_ciphertext,
        const std::vector<unsigned char>& key
    );
    
    /**
     * XSalsa20-Poly1305 解密
     */
    CryptoResult DecryptXSalsa20(
        const std::string& base64_ciphertext,
        const std::vector<unsigned char>& key
    );
    
    // ==================== 便捷方法 ====================
    
    /**
     * 高级加密接口 (自动处理密钥派生)
     * @param plaintext 明文
     * @param password 密码
     * @param use_argon2 是否使用 Argon2 (否则用 PBKDF2)
     * @return base64 密文 (salt + nonce + ciphertext + tag)
     */
    CryptoResult EasyEncrypt(
        const std::string& plaintext,
        const std::string& password,
        bool use_argon2 = true
    );
    
    /**
     * 高级解密接口
     */
    CryptoResult EasyDecrypt(
        const std::string& base64_ciphertext,
        const std::string& password,
        bool use_argon2 = true
    );
    
    // ==================== 工具方法 ====================
    
    /**
     * 生成安全随机数
     */
    std::vector<unsigned char> GenerateRandomBytes(size_t length);
    
    /**
     * 生成安全的 Salt
     */
    std::vector<unsigned char> GenerateSalt(size_t length = 32);
    
    /**
     * Base64 编码
     */
    std::string Base64Encode(const std::vector<unsigned char>& data);
    
    /**
     * Base64 解码
     */
    std::vector<unsigned char> Base64Decode(const std::string& encoded);
    
    /**
     * Hex 编码 (用于调试)
     */
    std::string ToHexString(const std::vector<unsigned char>& data);
    
private:
    CryptoServiceV2();
    ~CryptoServiceV2();
    
    // 初始化 libsodium
    bool Initialize();
    
    bool initialized_ = false;
};

} // namespace cs
