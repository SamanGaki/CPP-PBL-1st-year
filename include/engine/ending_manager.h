#ifndef ASHEN_ENDING_MANAGER_H
#define ASHEN_ENDING_MANAGER_H

#include "models/game_state.h"
#include <string>
#include <vector>

namespace EndingManager {

// Compute the 500-point score breakdown and assign Ranks S through D.
ScoreBreakdown computeScoreBreakdown(const GameState& state,
                                     const std::string& culpritId,
                                     const std::string& motiveId,
                                     const std::vector<std::string>& evidenceIds,
                                     const std::string& timelineChoiceId);

// Submit Final Accusation and resolve Ending S, A, B, or C.
bool submitAccusation(GameState& state,
                      const std::string& culpritId,
                      const std::string& motiveId,
                      const std::vector<std::string>& evidenceIds,
                      const std::string& timelineChoiceId,
                      std::string& outMessage);

// Trigger Secret Ending (The Ghost Broadcast) after 60s idle on recovered telemetry.
void triggerSecretGhostBroadcast(GameState& state);

// Trigger time-out Ending C if campus clock passes 2:00 AM while framed or unresolved.
void triggerTimeoutEnding(GameState& state);

} // namespace EndingManager

#endif
