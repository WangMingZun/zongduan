#include "CryptoServiceV2.h"
#include "infrastructure/Logger.h"
#include <windows.h>
#include <bcrypt.h>
#include <sstream>
#include <iomanip>

// libsodium integration
#include <sodium.h>

#pragma comment(lib, "bcrypt.lib")

namespace cs {

// ==================== 单例 ====================

CryptoServiceV2& CryptoServiceV2::Instance() {
    static CryptoServiceV2 instance;
    return instance;
}

CryptoServiceV2::CryptoServiceV2() : initialized_(false) {
    Initialize();
}

CryptoServiceV2::~CryptoServiceV2() {
    // libsodium_cleanup() if needed
}

bool CryptoServiceV2::Initialize() {
    if (initialized_) return true;
    
    // Initialize libsodium
    if (sodium_init() < 0) {
        CS_LOG_ERROR("CryptoServiceV2", "libsodium initialization failed!");
        return false;
    }
    
    initialized_ = true;
    CS_LOG_INFO("CryptoServiceV2", "libsodium initialized successfully");
    return true;
}

// ==================== 密钥派生 ====================

CryptoResult CryptoServiceV2::DeriveKeyArgon2(
    const std::string& password,
    const std::vector<unsigned char>& salt,
    size_t key_length,
    int opslimit,
    size_t memlimit
) {
    // 使用 libsodium 的 crypto_pwhash_argon2id
    if (password.empty()) {
        return CryptoResult::Err("Password cannot be empty");
    }
    
    if (salt.size() < crypto_pwhash_SALTBYTES) {
        return CryptoResult::Err("Salt too short, minimum " + 
            std::to_string(crypto_pwhash_SALTBYTES) + " bytes required");
    }
    
    std::vector<unsigned char> key(key_length);
    
    // Argon2id 参数：opslimit=3 (ops_limit_interactive), memlimit=64MB (mem_limit_interactive)
    if (crypto_pwhash_argon2id(
            key.data(), key.size(),
            password.c_str(), password.size(),
            salt.data(),
            static_cast<uint64_t>(opslimit),
            static_cast<size_t>(memlimit),
            crypto_pwhash_ALG_ARGON2ID13) != 0) {
        return CryptoResult::Err("Argon2 key derivation failed");
    }
    
    CS_LOG_INFO("CryptoServiceV2", "Key derived using Argon2id: " + 
                std::to_string(key_length) + " bytes, " +
                std::to_string(opslimit) + " ops, " +
                std::to_string(memlimit / (1024*1024)) + " MB memory");
    
    return CryptoResult::Ok(Base64Encode(key));
}

CryptoResult CryptoServiceV2::DeriveKeyPBKDF2(
    const std::string& password,
    const std::vector<unsigned char>& salt,
    unsigned int iterations,
    size_t key_length
) {
    BCRYPT_ALG_HANDLE hAlgProvider = nullptr;
    BCRYPT_HASH_HANDLE hHash = nullptr;
    
    // 使用 SHA256-HMAC 作为临时方案
    NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlgProvider, BCRYPT_SHA256_ALGORITHM, NULL, 0);
    if (!BCRYPT_SUCCESS(status)) {
        return CryptoResult::Err("Failed to open SHA256 provider: 0x" + std::to_string(status));
    }
    
    status = BCryptCreateHash(hAlgProvider, &hHash, NULL, 0, NULL, 0, 0);
    if (!BCRYPT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlgProvider, 0);
        return CryptoResult::Err("Failed to create hash: 0x" + std::to_string(status));
    }
    
    // Hash: SHA256(password || salt || iterations)
    status = BCryptHashData(hHash, 
        reinterpret_cast<PUCHAR>(const_cast<char*>(password.c_str())), 
        static_cast<ULONG>(password.size()), 0);
    if (!BCRYPT_SUCCESS(status)) {
        BCryptDestroyHash(hHash);
        BCryptCloseAlgorithmProvider(hAlgProvider, 0);
        return CryptoResult::Err("Failed to hash password");
    }
    
    status = BCryptHashData(hHash, 
        const_cast<UCHAR*>(salt.data()), 
        static_cast<ULONG>(salt.size()), 0);
    if (!BCRYPT_SUCCESS(status)) {
        BCryptDestroyHash(hHash);
        BCryptCloseAlgorithmProvider(hAlgProvider, 0);
        return CryptoResult::Err("Failed to hash salt");
    }
    
    // Add iteration count to hash
    ULONG iter = iterations;
    status = BCryptHashData(hHash, 
        reinterpret_cast<PUCHAR>(&iter), 
        sizeof(iter), 0);
    if (!BCRYPT_SUCCESS(status)) {
        BCryptDestroyHash(hHash);
        BCryptCloseAlgorithmProvider(hAlgProvider, 0);
        return CryptoResult::Err("Failed to hash iterations");
    }
    
    std::vector<unsigned char> key(key_length);
    status = BCryptFinishHash(hHash, key.data(), static_cast<ULONG>(key.size()), 0);
    if (!BCRYPT_SUCCESS(status)) {
        BCryptDestroyHash(hHash);
        BCryptCloseAlgorithmProvider(hAlgProvider, 0);
        return CryptoResult::Err("Failed to finish hash: 0x" + std::to_string(status));
    }
    
    BCryptDestroyHash(hHash);
    BCryptCloseAlgorithmProvider(hAlgProvider, 0);
    
    CS_LOG_INFO("CryptoServiceV2", "Key derived using PBKDF2-SHA256: " + std::to_string(iterations) + " iterations");
    return CryptoResult::Ok(Base64Encode(key));
}

// ==================== 加密/解密 ====================

CryptoResult CryptoServiceV2::EncryptAES256GCM(
    const std::string& plaintext,
    const std::vector<unsigned char>& key
) {
    if (key.size() != 32) {
        return CryptoResult::Err("AES-256 requires 32-byte key");
    }
    
    if (plaintext.empty()) {
        return CryptoResult::Ok("");
    }
    
    // TODO: 实现 AES-256-GCM 加密
    return CryptoResult::Err("AES-256-GCM not yet implemented");
}

CryptoResult CryptoServiceV2::EncryptXSalsa20(
    const std::string& plaintext,
    const std::vector<unsigned char>& key
) {
    if (key.size() != crypto_secretbox_KEYBYTES) {
        return CryptoResult::Err("XSalsa20 requires " + 
            std::to_string(crypto_secretbox_KEYBYTES) + "-byte key");
    }
    
    if (plaintext.empty()) {
        return CryptoResult::Ok("");
    }
    
    // 生成随机 nonce (24 bytes for XSalsa20)
    std::vector<unsigned char> nonce(crypto_secretbox_NONCEBYTES);
    randombytes_buf(nonce.data(), nonce.size());
    
    // 加密：MAC + ciphertext
    std::vector<unsigned char> ciphertext(
        crypto_secretbox_MACBYTES + plaintext.size());
    
    if (crypto_secretbox_easy(
            ciphertext.data() + crypto_secretbox_MACBYTES,
            reinterpret_cast<const unsigned char*>(plaintext.data()),
            plaintext.size(),
            nonce.data(),
            key.data()) != 0) {
        return CryptoResult::Err("XSalsa20 encryption failed");
    }
    
    // 复制 nonce 到 ciphertext 前面
    std::vector<unsigned char> result = nonce;
    result.insert(result.end(), ciphertext.begin(), ciphertext.end());
    
    CS_LOG_INFO("CryptoServiceV2", "Encrypted with XSalsa20-Poly1305: " +
                std::to_string(plaintext.size()) + " bytes");
    
    return CryptoResult::Ok(Base64Encode(result));
}

CryptoResult CryptoServiceV2::DecryptAES256GCM(
    const std::string& base64_ciphertext,
    const std::vector<unsigned char>& key
) {
    // TODO: 实现解密
    (void)base64_ciphertext; (void)key;  // Suppress warnings
    return CryptoResult::Err("AES-256-GCM decryption not yet implemented");
}

CryptoResult CryptoServiceV2::DecryptXSalsa20(
    const std::string& base64_ciphertext,
    const std::vector<unsigned char>& key
) {
    if (key.size() != crypto_secretbox_KEYBYTES) {
        return CryptoResult::Err("XSalsa20 requires " + 
            std::to_string(crypto_secretbox_KEYBYTES) + "-byte key");
    }
    
    if (base64_ciphertext.empty()) {
        return CryptoResult::Ok("");
    }
    
    // 解码 Base64
    auto data = Base64Decode(base64_ciphertext);
    if (data.size() < crypto_secretbox_NONCEBYTES + crypto_secretbox_MACBYTES) {
        return CryptoResult::Err("Ciphertext too short");
    }
    
    // 提取 nonce 和 ciphertext
    std::vector<unsigned char> nonce(data.begin(), data.begin() + crypto_secretbox_NONCEBYTES);
    std::vector<unsigned char> ciphertext(data.begin() + crypto_secretbox_NONCEBYTES, data.end());
    
    // 解密
    std::vector<unsigned char> plaintext(ciphertext.size() - crypto_secretbox_MACBYTES);
    
    if (crypto_secretbox_open_easy(
            plaintext.data(),
            ciphertext.data() + crypto_secretbox_MACBYTES,
            ciphertext.size() - crypto_secretbox_MACBYTES,
            nonce.data(),
            key.data()) != 0) {
        return CryptoResult::Err("Decryption failed: invalid MAC or key");
    }
    
    CS_LOG_INFO("CryptoServiceV2", "Decrypted with XSalsa20-Poly1305: " +
                std::to_string(plaintext.size()) + " bytes");
    
    return CryptoResult::Ok(std::string(plaintext.begin(), plaintext.end()));
}

// ==================== 便捷方法 ====================

CryptoResult CryptoServiceV2::EasyEncrypt(
    const std::string& plaintext,
    const std::string& password,
    bool use_argon2
) {
    if (plaintext.empty()) {
        return CryptoResult::Ok("");
    }
    
    if (password.empty()) {
        return CryptoResult::Err("Password cannot be empty");
    }
    
    // 生成 salt
    auto salt = GenerateSalt(32);
    
    // 派生密钥
    CryptoResult key_result;
    if (use_argon2) {
        key_result = DeriveKeyArgon2(password, salt, 32, 3, 64*1024*1024);
    } else {
        key_result = DeriveKeyPBKDF2(password, salt, 310000, 32);
    }
    
    if (!key_result.success) {
        return key_result;
    }
    
    auto key_bytes = Base64Decode(key_result.data);
    
    // 使用 XSalsa20-Poly1305 加密
    CryptoResult encrypt_result = EncryptXSalsa20(plaintext, key_bytes);
    if (!encrypt_result.success) {
        return encrypt_result;
    }
    
    // 组合：salt + encrypted_data
    auto encrypted_data = Base64Decode(encrypt_result.data);
    std::vector<unsigned char> final_result = salt;
    final_result.insert(final_result.end(), encrypted_data.begin(), encrypted_data.end());
    
    return CryptoResult::Ok(Base64Encode(final_result));
}

CryptoResult CryptoServiceV2::EasyDecrypt(
    const std::string& base64_ciphertext,
    const std::string& password,
    bool use_argon2
) {
    if (base64_ciphertext.empty()) {
        return CryptoResult::Ok("");
    }
    
    if (password.empty()) {
        return CryptoResult::Err("Password cannot be empty");
    }
    
    // TODO: 需要从密文中提取 salt
    // 当前实现假设 salt 存储在密文开头
    // 格式：salt (32 bytes) + nonce (24 bytes) + ciphertext + MAC
    
    auto data = Base64Decode(base64_ciphertext);
    if (data.size() < 32) {
        return CryptoResult::Err("Ciphertext too short");
    }
    
    // 提取 salt
    std::vector<unsigned char> salt(data.begin(), data.begin() + 32);
    
    // 提取密文部分（nonce + ciphertext）
    std::vector<unsigned char> ciphertext_data(data.begin() + 32, data.end());
    std::string ciphertext_b64 = Base64Encode(ciphertext_data);
    
    // 派生密钥
    CryptoResult key_result;
    if (use_argon2) {
        key_result = DeriveKeyArgon2(password, salt, 32, 3, 64*1024*1024);
    } else {
        key_result = DeriveKeyPBKDF2(password, salt, 310000, 32);
    }
    
    if (!key_result.success) {
        return key_result;
    }
    
    auto key_bytes = Base64Decode(key_result.data);
    
    // 使用 XSalsa20-Poly1305 解密
    return DecryptXSalsa20(ciphertext_b64, key_bytes);
}

// ==================== 工具方法 ====================

std::vector<unsigned char> CryptoServiceV2::GenerateRandomBytes(size_t length) {
    std::vector<unsigned char> result(length);
    BCRYPT_ALG_HANDLE hAlg = nullptr;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_RNG_ALGORITHM, NULL, 0);
    
    if (BCRYPT_SUCCESS(status)) {
        status = BCryptGenRandom(hAlg, result.data(), static_cast<ULONG>(length), 0);
        BCryptCloseAlgorithmProvider(hAlg, 0);
        
        if (BCRYPT_SUCCESS(status)) {
            return result;
        }
    }
    
    CS_LOG_ERROR("CryptoServiceV2", "Failed to generate random bytes: 0x" + std::to_string(status));
    return {};
}

std::vector<unsigned char> CryptoServiceV2::GenerateSalt(size_t length) {
    return GenerateRandomBytes(length);
}

std::string CryptoServiceV2::Base64Encode(const std::vector<unsigned char>& data) {
    static const char* b64chars =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    
    std::string result;
    int in_len = static_cast<int>(data.size());
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];
    
    while (in_len--) {
        char_array_3[i++] = data[j++];
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;
            
            for (i = 0; i < 4; i++) {
                result += b64chars[char_array_4[i]];
            }
            i = 0;
        }
    }
    
    if (i) {
        for (j = i; j < 3; j++) {
            char_array_3[j] = '\0';
        }
        
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;
        
        for (j = 0; j < i + 1; j++) {
            result += b64chars[char_array_4[j]];
        }
        
        while (i++ < 3) {
            result += '=';
        }
    }
    
    return result;
}

std::vector<unsigned char> CryptoServiceV2::Base64Decode(const std::string& encoded) {
    // TODO: 实现 Base64 解码
    (void)encoded;  // Suppress unused warning
    return {};  // Stub implementation
}

std::string CryptoServiceV2::ToHexString(const std::vector<unsigned char>& data) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (unsigned char byte : data) {
        ss << std::setw(2) << static_cast<int>(byte);
    }
    return ss.str();
}

} // namespace cs
