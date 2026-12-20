#ifndef ASHEN_SAVE_MANAGER_H
#define ASHEN_SAVE_MANAGER_H

#include "models/game_state.h"
#include "utils/json.h"
#include <string>

namespace SaveManager {

// Save current GameState to slot 1..3 inside `<root>/saves/slot_<N>.json`.
bool saveGame(const GameState& state, int slot, const std::string& baseDir, std::string& outMessage);

// Load slot 1..3 by re-initializing case data and applying saved progress.
bool loadGame(GameState& state, int slot, const std::string& baseDir, std::string& outMessage);

// Return JSON array summarizing slots 1..3 (exists, location, clock, evidence count, savedAt).
JsonValue listSaveSlots(const std::string& baseDir);

// Load / save audio settings in `<root>/data/settings.json`.
void loadSettings(AudioSettings& settings, const std::string& baseDir);
bool saveSettings(const AudioSettings& settings, const std::string& baseDir);

} // namespace SaveManager

#endif
