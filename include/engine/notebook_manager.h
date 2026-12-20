#ifndef ASHEN_NOTEBOOK_MANAGER_H
#define ASHEN_NOTEBOOK_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace NotebookManager {

// Unlock a predefined notebook entry by ID. Returns true if newly unlocked.
bool unlockEntry(GameState& state, const std::string& entryId);

// Add a custom player note stamped with the current campus clock time.
bool addCustomNote(GameState& state, const std::string& text, std::string& outMessage);

// Delete a custom player note by ID.
bool deleteCustomNote(GameState& state, const std::string& noteId, std::string& outMessage);

} // namespace NotebookManager

#endif
