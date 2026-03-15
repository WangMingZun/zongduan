#pragma once

#include <string>
#include <memory>
#include <functional>

namespace cs {

struct StreamChunk {
    std::string content;
    std::string thinking_content;  // For reasoning models
    bool is_done = false;
    std::string finish_reason;
    std::string tool_calls_json;
    int prompt_tokens = 0;
    int completion_tokens = 0;
    int total_tokens = 0;
};

class StreamProcessor {
public:
    using ChunkCallback = std::function<void(const StreamChunk& chunk)>;
    using CompletionCallback = std::function<void()>;
    using ErrorCallback = std::function<void(const std::string& error)>;

    static StreamProcessor& Instance();

    void ProcessStream(const std::string& streamData, ChunkCallback chunkCb, 
                      CompletionCallback completeCb, ErrorCallback errorCb);

private:
    StreamProcessor();
    ~StreamProcessor();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs