#include "systems/credit_manager.h"
#include "utils/string_utils.h"

#include <algorithm>

namespace CreditManager {

void applyDelta(GameState& state, int delta, const std::string& reason) {
    if (delta == 0) {
        return;
    }
    state.credits = std::max(0, state.credits + delta);

    CreditTransaction tx;
    tx.id = "tx_" + std::to_string(state.creditLog.size() + 1);
    tx.reason = reason;
    tx.delta = delta;
    tx.balanceAfter = state.credits;
    tx.timeLabel = strutil::formatClockMinutes(state.campusTimeMinutes);
    state.creditLog.push_back(tx);

    std::string sign = (delta > 0) ? "+" : "";
    state.lastCreditToast = sign + std::to_string(delta) + " CR — " + reason;
}

} // namespace CreditManager
