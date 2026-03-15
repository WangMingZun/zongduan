#include "TextChunker.h"
#include "infrastructure/Logger.h"
#include <sstream>
#include <algorithm>

namespace cs {

class TextChunker::Impl {
public:
    // Helper function to find the best split point in a text
    size_t FindBestSplitPoint(const std::string& text, size_t startPos, size_t maxPos) const {
        // Prefer splitting at sentence boundaries, then paragraphs, then whitespace
        std::vector<char> delimiters = {'.', '!', '?', ';', '\n', '\r', '\t', ' '};
        
        // Search backwards from maxPos to find the best split point
        for (auto delimiter : delimiters) {
            for (size_t i = maxPos; i > startPos; --i) {
                if (text[i] == delimiter && i < text.length() - 1) {
                    // Make sure we're not splitting in the middle of a sentence
                    if (delimiter == '.' || delimiter == '!' || delimiter == '?') {
                        // Skip any spaces after punctuation
                        size_t nextNonSpace = i + 1;
                        while (nextNonSpace < text.length() && 
                               (text[nextNonSpace] == ' ' || text[nextNonSpace] == '\t')) {
                            nextNonSpace++;
                        }
                        // If next character is uppercase, it's likely a new sentence
                        if (nextNonSpace < text.length() && 
                            (text[nextNonSpace] >= 'A' && text[nextNonSpace] <= 'Z')) {
                            return i + 1; // Split after the punctuation
                        }
                    }
                    return i + 1; // Split after the delimiter
                }
            }
        }
        
        // If no good split point found, split at maxPos
        return maxPos;
    }
};

TextChunker::TextChunker() : pimpl_(std::make_unique<Impl>()) {}

TextChunker::~TextChunker() {}

TextChunker& TextChunker::Instance() {
    static TextChunker instance;
    return instance;
}

std::vector<TextChunk> TextChunker::ChunkText(const std::string& text, int chunkSize, int overlap) const {
    CS_LOG_INFO("TextChunker", "Chunking text of size %zu with chunk size %d and overlap %d", 
                text.length(), chunkSize, overlap);
    
    std::vector<TextChunk> chunks;
    if (text.empty()) return chunks;
    
    size_t textPos = 0;
    int chunkIndex = 0;
    
    while (textPos < text.length()) {
        size_t chunkEnd = std::min(textPos + chunkSize, text.length());
        
        // Find a good split point to avoid breaking sentences
        if (chunkEnd < text.length()) {
            chunkEnd = pimpl_->FindBestSplitPoint(text, textPos, chunkEnd);
        }
        
        std::string chunkContent = text.substr(textPos, chunkEnd - textPos);
        
        if (!chunkContent.empty()) {
            TextChunk chunk;
            chunk.id = "chunk_" + std::to_string(chunkIndex);
            chunk.content = chunkContent;
            chunk.chunk_index = chunkIndex;
            chunks.push_back(chunk);
        }
        
        // Move to next position, considering overlap
        textPos = chunkEnd - overlap;
        if (overlap > 0 && textPos <= textPos + 1) {
            // If overlap is too large, just move forward by one chunk
            textPos = chunkEnd;
        }
        
        chunkIndex++;
        
        // Safety check to prevent infinite loops
        if (chunkEnd <= textPos) {
            break;
        }
    }
    
    CS_LOG_INFO("TextChunker", "Created %zu chunks", chunks.size());
    return chunks;
}

std::vector<TextChunk> TextChunker::ChunkBySemanticBoundaries(const std::string& text, int maxChunkSize) const {
    CS_LOG_INFO("TextChunker", "Chunking text by semantic boundaries with max size %d", maxChunkSize);
    
    // For semantic chunking, we'll use a more sophisticated approach
    // This is a simplified version - a full implementation would use NLP techniques
    std::vector<std::string> paragraphs;
    std::stringstream ss(text);
    std::string line;
    
    // Split by paragraphs first
    size_t pos = 0;
    size_t nextPos;
    while ((nextPos = text.find("\n\n", pos)) != std::string::npos) {
        paragraphs.push_back(text.substr(pos, nextPos - pos));
        pos = nextPos + 2; // Skip the \n\n
    }
    // Add the last part
    if (pos < text.length()) {
        paragraphs.push_back(text.substr(pos));
    }
    
    std::vector<TextChunk> chunks;
    int chunkIndex = 0;
    
    for (const auto& paragraph : paragraphs) {
        if (paragraph.length() <= maxChunkSize) {
            // Paragraph fits in a single chunk
            TextChunk chunk;
            chunk.id = "chunk_" + std::to_string(chunkIndex);
            chunk.content = paragraph;
            chunk.chunk_index = chunkIndex;
            chunks.push_back(chunk);
        } else {
            // Paragraph is too long, chunk it further
            auto subChunks = ChunkText(paragraph, maxChunkSize, maxChunkSize / 10);
            for (auto& subChunk : subChunks) {
                subChunk.id = "chunk_" + std::to_string(chunkIndex);
                subChunk.chunk_index = chunkIndex;
                chunks.push_back(subChunk);
                chunkIndex++;
            }
            continue; // Skip incrementing chunkIndex again
        }
        chunkIndex++;
    }
    
    return chunks;
}

TextChunk TextChunker::MergeChunks(const std::vector<TextChunk>& chunks, int maxChunkSize) const {
    CS_LOG_INFO("TextChunker", "Merging %zu chunks with max size %d", chunks.size(), maxChunkSize);
    
    TextChunk merged;
    merged.id = "merged";
    
    for (const auto& chunk : chunks) {
        if (static_cast<int>(merged.content.length() + chunk.content.length()) < maxChunkSize) {
            if (!merged.content.empty()) {
                merged.content += "\n\n"; // Add separation between chunks
            }
            merged.content += chunk.content;
        } else {
            // If adding this chunk would exceed max size, we stop merging
            break;
        }
    }
    
    return merged;
}

} // namespace cs