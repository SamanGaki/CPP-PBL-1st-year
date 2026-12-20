#ifndef ASHEN_CLOCK_MANAGER_H
#define ASHEN_CLOCK_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace ClockManager {

// Advance campus clock by `minutes` and synchronize room unlocks & NPC schedules.
std::vector<std::string> advanceTime(GameState& state, int minutes);

// Re-evaluate room unlocks and suspect positions/availability from current clock & flags.
std::vector<std::string> syncWorldToClock(GameState& state);

// Check whether a time-sensitive hotspot is currently visible/active.
bool isHotspotActive(const GameState& state, const Hotspot& hs);

} // namespace ClockManager

#endif
