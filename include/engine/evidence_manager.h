#ifndef ASHEN_EVIDENCE_MANAGER_H
#define ASHEN_EVIDENCE_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace EvidenceManager {

// Check whether the player has already discovered an evidence item.
bool hasEvidence(const GameState& state, const std::string& evidenceId);

// Mark an evidence item as discovered and stamp its discovery time.
bool discoverEvidence(GameState& state, const std::string& evidenceId, std::string& outName);

// Toggle the "Important" star on a discovered evidence item.
bool toggleImportant(GameState& state, const std::string& evidenceId, std::string& outMessage);

// Compare two discovered evidence items and log any C++-validated insight.
bool compareEvidence(GameState& state,
                     const std::string& idA,
                     const std::string& idB,
                     std::string& outMessage);

} // namespace EvidenceManager

#endif
