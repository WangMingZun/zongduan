#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class NotesManager {
public:
    static NotesManager& Instance();

    // Note management
    int64_t CreateNote(const std::string& title, const std::string& content);
    bool UpdateNote(int64_t noteId, const std::string& title, const std::string& content);
    bool DeleteNote(int64_t noteId);
    std::vector<int64_t> GetAllNotes() const;
    std::vector<int64_t> SearchNotes(const std::string& query) const;

    // Note properties
    std::string GetNoteTitle(int64_t noteId) const;
    std::string GetNoteContent(int64_t noteId) const;
    bool SetNotePinned(int64_t noteId, bool pinned);
    bool AddNoteTag(int64_t noteId, const std::string& tag);
    bool RemoveNoteTag(int64_t noteId, const std::string& tag);

    // Integration with knowledge base
    bool AddNoteToKnowledgeBase(int64_t noteId, int64_t kbId);

private:
    NotesManager();
    ~NotesManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs