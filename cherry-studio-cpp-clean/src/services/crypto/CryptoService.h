#pragma once

#include <string>
#include <vector>
#include <memory>

namespace cs {

class CryptoService {
public:
    static CryptoService& Instance();

    // AES-256-GCM Encryption/Decryption
    std::string Encrypt(const std::string& plaintext);
    std::string Decrypt(const std::string& ciphertext);
    
    // Key derivation
    std::string DeriveKey(const std::string& password, const std::string& salt);
    
    // Random
    std::string GenerateRandomBytes(size_t length);
    std::string GenerateSalt(size_t length = 32);

    ~CryptoService();

private:
    CryptoService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
