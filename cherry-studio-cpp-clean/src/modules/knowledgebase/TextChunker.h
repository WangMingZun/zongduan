#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

struct TextChunk {
    std::string id;
    std::string content;
    std::vector<float> embedding;  // Optional, may be empty initially
    int chunk_index = 0;
    int page_number = 0;  // For documents with pages
    std::string source;   // Source document ID or URL
    std::string metadata_json;  // Additional metadata as JSON
};

class TextChunker {
public:
    static TextChunker& Instance();

    std::vector<TextChunk> ChunkText(const std::string& text, int chunkSize = 1000, int overlap = 100) const;
    std::vector<TextChunk> ChunkBySemanticBoundaries(const std::string& text, int maxChunkSize = 1000) const;
    TextChunk MergeChunks(const std::vector<TextChunk>& chunks, int maxChunkSize = 2000) const;

private:
    TextChunker();
    ~TextChunker();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs