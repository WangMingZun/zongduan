#include "HttpClient.h"
#include "infrastructure/Logger.h"

namespace cs {

class HttpClient::Impl {
public:
    int timeout_seconds = 30;
    std::string proxy_url;
    std::string user_agent = "CherryStudioCpp/1.0";
    std::map<std::string, std::string> default_headers;
};

HttpClient::HttpClient() : pimpl_(std::make_unique<Impl>()) {}

HttpClient::~HttpClient() {}

HttpClient& HttpClient::Instance() {
    static HttpClient instance;
    return instance;
}

std::string HttpClient::Get(const std::string& /*url*/, const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "GET request processed");
    return "{}"; // Placeholder response
}

std::string HttpClient::Post(const std::string& /*url*/, const std::string& /*body*/, const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "POST request processed");
    return "{}"; // Placeholder response
}

std::string HttpClient::Put(const std::string& /*url*/, const std::string& /*body*/, const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "PUT request processed");
    return "{}"; // Placeholder response
}

std::string HttpClient::Delete(const std::string& /*url*/, const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "DELETE request processed");
    return "{}"; // Placeholder response
}

HttpResponse HttpClient::PostJson(const std::string& /*url*/, const std::string& /*json*/, const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "POST JSON request processed");
    HttpResponse response;
    response.body = R"({
        "choices": [{
            "message": {
                "content": "Mock JSON response"
            },
            "finish_reason": "stop"
        }],
        "usage": {
            "prompt_tokens": 10,
            "completion_tokens": 5
        }
    })";
    response.status_code = 200;
    return response;
}

std::string HttpClient::GetWithParams(const std::string& /*url*/, const std::map<std::string, std::string>& /*params*/, 
                                     const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "GET with params request processed");
    return "{}"; // Placeholder response
}

void HttpClient::StreamSSE(const std::string& /*url*/, 
                   std::function<void(const std::string& event)> onData,
                   std::function<void(const std::string& /*error*/)> /*onError*/,
                   const std::map<std::string, std::string>& /*headers*/) {
    CS_LOG_INFO("HttpClient", "SSE stream processed");
    
    // Mock SSE data
    onData("data: {\"choices\": [{\"delta\": {\"content\": \"Hello\"}}]}");
    onData("data: {\"choices\": [{\"delta\": {\"content\": \" world\"}}]}");
    onData("data: [DONE]");
}

void HttpClient::StreamPost(const std::string& /*url*/, const std::string& /*body*/,
                    std::function<void(const std::string& chunk)> onChunk) {
    CS_LOG_INFO("HttpClient", "Stream POST processed");
    
    // Mock streaming response
    onChunk("data: {\"choices\": [{\"delta\": {\"content\": \"Hello\"}}]}");
    onChunk("data: {\"choices\": [{\"delta\": {\"content\": \" world\"}}]}");
    onChunk("data: [DONE]");
}

void HttpClient::SetTimeout(int seconds) {
    pimpl_->timeout_seconds = seconds;
    CS_LOG_INFO("HttpClient", "Timeout set to " + std::to_string(seconds) + " seconds");
}

void HttpClient::SetProxy(const std::string& proxyUrl) {
    pimpl_->proxy_url = proxyUrl;
    CS_LOG_INFO("HttpClient", "Proxy set to: " + proxyUrl);
}

void HttpClient::SetUserAgent(const std::string& userAgent) {
    pimpl_->user_agent = userAgent;
    CS_LOG_INFO("HttpClient", "User agent set to: " + userAgent);
}

void HttpClient::SetHeader(const std::string& name, const std::string& value) {
    pimpl_->default_headers[name] = value;
    CS_LOG_INFO("HttpClient", "Header set: " + name + " = " + value);
}

void HttpClient::ClearHeaders() {
    pimpl_->default_headers.clear();
    CS_LOG_INFO("HttpClient", "All headers cleared");
}

} // namespace cs
