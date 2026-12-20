#include "engine/notebook_manager.h"
#include "utils/string_utils.h"

namespace NotebookManager {

bool unlockEntry(GameState& state, const std::string& entryId) {
    if (entryId.empty()) {
        return false;
    }
    for (auto& entry : state.notebookEntries) {
        if (entry.id == entryId) {
            if (!entry.unlocked) {
                entry.unlocked = true;
                return true;
            }
            return false;
        }
    }
    return false;
}

bool addCustomNote(GameState& state, const std::string& text, std::string& outMessage) {
    std::string cleaned = strutil::trim(text);
    if (cleaned.empty()) {
        outMessage = "Cannot save an empty note.";
        return false;
    }
    if (cleaned.size() > 500) {
        cleaned = cleaned.substr(0, 500);
    }
    PlayerNote note;
    note.id = "note_" + std::to_string(state.playerNotes.size() + 1) + "_" +
              std::to_string(state.campusTimeMinutes);
    note.timeLabel = strutil::formatClockMinutes(state.campusTimeMinutes);
    note.text = cleaned;
    state.playerNotes.push_back(note);
    outMessage = "Added note to Detective Notebook.";
    return true;
}

bool deleteCustomNote(GameState& state, const std::string& noteId, std::string& outMessage) {
    for (auto it = state.playerNotes.begin(); it != state.playerNotes.end(); ++it) {
        if (it->id == noteId) {
            state.playerNotes.erase(it);
            outMessage = "Removed note from Detective Notebook.";
            return true;
        }
    }
    outMessage = "Note not found.";
    return false;
}

} // namespace NotebookManager
