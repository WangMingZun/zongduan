#pragma once

#include <string>
#include <memory>
#include <map>
#include <functional>
#include <nlohmann/json.hpp>
#undef function
#undef map

namespace cs {

struct HttpResponse {
    std::string body;
    int status_code;
    std::map<std::string, std::string> headers;
    
    HttpResponse() : status_code(200) {}
};

class HttpClient {
public:
    static HttpClient& Instance();

    // Basic HTTP methods
    std::string Get(const std::string& url, const std::map<std::string, std::string>& headers = {});
    std::string Post(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers = {});
    std::string Put(const std::string& url, const std::string& body, const std::map<std::string, std::string>& headers = {});
    std::string Delete(const std::string& url, const std::map<std::string, std::string>& headers = {});

    // Specialized methods for common use cases
    HttpResponse PostJson(const std::string& url, const std::string& json, const std::map<std::string, std::string>& headers = {});
    std::string GetWithParams(const std::string& url, const std::map<std::string, std::string>& params, 
                             const std::map<std::string, std::string>& headers = {});

    // Streaming support for SSE
    void StreamSSE(const std::string& url, 
                   std::function<void(const std::string& event)> onData,
                   std::function<void(const std::string& error)> onError,
                   const std::map<std::string, std::string>& headers = {});
    
    // Streaming support for LLM providers
    void StreamPost(const std::string& url, const std::string& body,
                    std::function<void(const std::string& chunk)> onChunk);

    // Configuration
    void SetTimeout(int seconds);
    void SetProxy(const std::string& proxyUrl);
    void SetUserAgent(const std::string& userAgent);
    
    // Header management
    void SetHeader(const std::string& name, const std::string& value);
    void ClearHeaders();

private:
    HttpClient();
    ~HttpClient();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs