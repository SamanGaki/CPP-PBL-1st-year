#ifndef ASHEN_PUZZLE_MANAGER_H
#define ASHEN_PUZZLE_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace PuzzleManager {

// Start (or resume) a forensic mini-puzzle and initialize its C++ countdown timer.
bool startPuzzle(GameState& state, const std::string& puzzleId, std::string& outMessage);

// Compute remaining countdown seconds from C++ epoch time.
int getRemainingSeconds(const ForensicPuzzle& pz);

// Request a manual hint after the timer expires (-10 credits once).
bool requestHint(GameState& state, const std::string& puzzleId, std::string& outMessage);

// Validate puzzle solution (sliders for CCTV, order/cipher string for document/relay).
bool submitPuzzle(GameState& state,
                  const std::string& puzzleId,
                  int brightness,
                  int contrast,
                  const std::string& answer,
                  std::string& outMessage);

} // namespace PuzzleManager

#endif
