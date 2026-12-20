#ifndef ASHEN_CREDIT_MANAGER_H
#define ASHEN_CREDIT_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace CreditManager {

// Adjust player credits (clamped >= 0), append to transaction log, and set lastCreditToast.
void applyDelta(GameState& state, int delta, const std::string& reason);

} // namespace CreditManager

#endif
