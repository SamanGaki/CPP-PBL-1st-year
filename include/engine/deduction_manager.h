#ifndef ASHEN_DEDUCTION_MANAGER_H
#define ASHEN_DEDUCTION_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace DeductionManager {

// Check whether a board node should currently be visible/unlocked for the player.
bool isNodeUnlocked(const GameState& state, const DeductionNode& node);

// Connect two unlocked DeductionNodes on the Red-String Board.
// Validates against DeductionRules: valid -> confirmed insight + credits; invalid -> unverified_theory warning.
bool connectNodes(GameState& state,
                  const std::string& nodeA,
                  const std::string& nodeB,
                  std::string& outMessage);

} // namespace DeductionManager

#endif
