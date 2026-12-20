#ifndef ASHEN_EXPLORATION_MANAGER_H
#define ASHEN_EXPLORATION_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace ExplorationManager {

// Move player to a campus location if unlocked.
bool enterLocation(GameState& state, const std::string& locationId, std::string& outMessage);

// Inspect a clickable hotspot in the current room.
bool inspectHotspot(GameState& state, const std::string& hotspotId, std::string& outMessage);

} // namespace ExplorationManager

#endif
