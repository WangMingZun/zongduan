#include "NotesManager.h"
#include "infrastructure/Logger.h"

namespace cs {

class NotesManager::Impl {
public:
    struct NoteInfo {
        std::string title;
        std::string content;
        bool pinned = false;
        std::vector<std::string> tags;
        int64_t created_at = 0;
        int64_t updated_at = 0;
    };
    
    std::map<int64_t, NoteInfo> notes;
    int64_t nextNoteId = 1;
};

NotesManager::NotesManager() : pimpl_(std::make_unique<Impl>()) {}

NotesManager::~NotesManager() {}

NotesManager& NotesManager::Instance() {
    static NotesManager instance;
    return instance;
}

int64_t NotesManager::CreateNote(const std::string& title, const std::string& content) {
    int64_t noteId = pimpl_->nextNoteId++;
    pimpl_->notes[noteId] = {title, content, false, {}, time(nullptr), time(nullptr)};
    
    CS_LOG_INFO("NotesManager", "Created note %lld: %s", noteId, title.c_str());
    return noteId;
}

bool NotesManager::UpdateNote(int64_t noteId, const std::string& title, const std::string& content) {
    auto it = pimpl_->notes.find(noteId);
    if (it == pimpl_->notes.end()) {
        return false;
    }
    
    if (!title.empty()) it->second.title = title;
    if (!content.empty()) it->second.content = content;
    it->second.updated_at = time(nullptr);
    
    CS_LOG_INFO("NotesManager", "Updated note %lld", noteId);
    return true;
}

bool NotesManager::DeleteNote(int64_t noteId) {
    auto it = pimpl_->notes.find(noteId);
    if (it == pimpl_->notes.end()) {
        return false;
    }
    
    pimpl_->notes.erase(it);
    CS_LOG_INFO("NotesManager", "Deleted note %lld", noteId);
    return true;
}

std::vector<int64_t> NotesManager::GetAllNotes() const {
    std::vector<int64_t> noteIds;
    for (const auto& pair : pimpl_->notes) {
        noteIds.push_back(pair.first);
    }
    return noteIds;
}

std::vector<int64_t> NotesManager::SearchNotes(const std::string& query) const {
    std::vector<int64_t> matchingNotes;
    for (const auto& pair : pimpl_->notes) {
        const auto& note = pair.second;
        if (note.title.find(query) != std::string::npos || 
            note.content.find(query) != std::string::npos) {
            matchingNotes.push_back(pair.first);
        }
    }
    return matchingNotes;
}

std::string NotesManager::GetNoteTitle(int64_t noteId) const {
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        return it->second.title;
    }
    return "";
}

std::string NotesManager::GetNoteContent(int64_t noteId) const {
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        return it->second.content;
    }
    return "";
}

bool NotesManager::SetNotePinned(int64_t noteId, bool pinned) {
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        it->second.pinned = pinned;
        CS_LOG_INFO("NotesManager", "Set note %lld pinned to %s", noteId, pinned ? "true" : "false");
        return true;
    }
    return false;
}

bool NotesManager::AddNoteTag(int64_t noteId, const std::string& tag) {
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        // Check if tag already exists
        if (std::find(it->second.tags.begin(), it->second.tags.end(), tag) == it->second.tags.end()) {
            it->second.tags.push_back(tag);
            CS_LOG_INFO("NotesManager", "Added tag %s to note %lld", tag.c_str(), noteId);
        }
        return true;
    }
    return false;
}

bool NotesManager::RemoveNoteTag(int64_t noteId, const std::string& tag) {
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        auto& tags = it->second.tags;
        tags.erase(std::remove(tags.begin(), tags.end(), tag), tags.end());
        CS_LOG_INFO("NotesManager", "Removed tag %s from note %lld", tag.c_str(), noteId);
        return true;
    }
    return false;
}

bool NotesManager::AddNoteToKnowledgeBase(int64_t noteId, int64_t kbId) {
    // In a real implementation, this would add the note content to the knowledge base
    auto it = pimpl_->notes.find(noteId);
    if (it != pimpl_->notes.end()) {
        CS_LOG_INFO("NotesManager", "Added note %lld to knowledge base %lld", noteId, kbId);
        return true;
    }
    return false;
}

} // namespace cs