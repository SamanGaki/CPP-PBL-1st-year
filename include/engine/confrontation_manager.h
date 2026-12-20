#ifndef ASHEN_CONFRONTATION_MANAGER_H
#define ASHEN_CONFRONTATION_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace ConfrontationManager {

// Unlock a recorded suspect statement so it can be used in confrontations & cross-quote playback.
bool recordStatement(GameState& state, const std::string& statementId);

// Present a recorded statement + evidence item against targetSuspectId.
// Evaluates: "correct", "insufficient", "irrelevant", or "already_used".
bool presentConfrontation(GameState& state,
                          const std::string& targetSuspectId,
                          const std::string& statementId,
                          const std::string& evidenceId,
                          std::string& outMessage);

} // namespace ConfrontationManager

#endif
