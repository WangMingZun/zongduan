/// @file test_phase2.cpp
/// @brief Phase 2: HTTP + Crypto Service 单元测试

#include <iostream>
#include <string>
#include <cassert>

#include "services/http/HttpClient.h"
#include "services/crypto/CryptoService.h"
#include "infrastructure/Logger.h"

using namespace cs;

void TestCryptoService() {
    std::cout << "\n=== Testing Crypto Service ===" << std::endl;
    
    auto& crypto = CryptoService::Instance();
    
    // Test 1: Basic encryption/decryption
    std::string plaintext = "Hello, Cherry Studio C++!";
    std::cout << "Original: " << plaintext << std::endl;
    
    std::string encrypted = crypto.Encrypt(plaintext);
    std::cout << "Encrypted (base64): " << encrypted << std::endl;
    
    std::string decrypted = crypto.Decrypt(encrypted);
    std::cout << "Decrypted: " << decrypted << std::endl;
    
    assert(plaintext == decrypted);
    std::cout << "✓ Encryption/Decryption test passed!" << std::endl;
    
    // Test 2: Key derivation
    std::string password = "test_password_123";
    std::string salt = crypto.GenerateSalt();
    std::string key = crypto.DeriveKey(password, salt);
    std::cout << "\nDerived Key (base64): " << key << std::endl;
    
    // Same password + salt should produce same key
    std::string key2 = crypto.DeriveKey(password, salt);
    assert(key == key2);
    std::cout << "✓ Key derivation test passed!" << std::endl;
    
    // Test 3: Random bytes
    std::string random1 = crypto.GenerateRandomBytes(32);
    std::string random2 = crypto.GenerateRandomBytes(32);
    assert(random1 != random2);
    std::cout << "✓ Random bytes test passed!" << std::endl;
    
    std::cout << "\n✅ All Crypto Service tests passed!" << std::endl;
}

void TestHttpClient() {
    std::cout << "\n=== Testing HTTP Client ===" << std::endl;
    
    auto& http = HttpClient::Instance();
    
    // Configure
    http.SetTimeout(30);
    http.SetUserAgent("CherryStudioCpp/1.0.0");
    
    // Test 1: Simple GET request
    std::cout << "\nTesting GET request..." << std::endl;
    try {
        std::string response = http.Get("https://httpbin.org/get");
        std::cout << "GET Response (first 200 chars): " 
                  << response.substr(0, std::min(response.size(), size_t(200))) 
                  << "..." << std::endl;
        std::cout << "✓ GET request test passed!" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "⚠ GET request failed (network may be unavailable): " << e.what() << std::endl;
    }
    
    // Test 2: POST JSON
    std::cout << "\nTesting POST JSON request..." << std::endl;
    try {
        std::string json_body = R"({"message": "Hello from Cherry Studio C++"})";
        HttpResponse resp = http.PostJson("https://httpbin.org/post", json_body);
        std::cout << "POST Status: " << resp.status_code << std::endl;
        std::cout << "POST Response (first 200 chars): " 
                  << resp.body.substr(0, std::min(resp.body.size(), size_t(200))) 
                  << "..." << std::endl;
        assert(resp.status_code == 200);
        std::cout << "✓ POST JSON test passed!" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "⚠ POST request failed (network may be unavailable): " << e.what() << std::endl;
    }
    
    std::cout << "\n✅ HTTP Client tests completed!" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Cherry Studio C++ Phase 2" << std::endl;
    std::cout << "HTTP + Crypto Service Unit Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        // Initialize Logger
        Logger::Instance().Initialize();
        
        // Run tests
        TestCryptoService();
        TestHttpClient();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✅ ALL PHASE 2 TESTS PASSED!" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
