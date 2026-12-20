#ifndef ASHEN_TWIST_MANAGER_H
#define ASHEN_TWIST_MANAGER_H

#include "models/game_state.h"
#include <string>
#include <vector>

namespace TwistManager {

// Evaluate mid-game milestone (6+ clues & 2+ correct confrontations) to trigger the
// "You Are a Suspect" framing twist cleanly.
bool evaluateTwistTrigger(GameState& state);

// Submit alibi evidence IDs to prove badge cloning and clear Arjun's name.
bool clearPlayerName(GameState& state,
                     const std::vector<std::string>& evidenceIds,
                     std::string& outMessage);

} // namespace TwistManager

#endif
