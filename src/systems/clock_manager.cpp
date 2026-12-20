#include "systems/clock_manager.h"
#include "engine/ending_manager.h"
#include "engine/evidence_manager.h"
#include "utils/string_utils.h"

namespace ClockManager {

namespace {

bool isFlagSet(const GameState& state, const std::string& flag) {
    if (flag.empty()) return false;
    auto it = state.flags.find(flag);
    return it != state.flags.end() && it->second;
}

bool isLocationUnlockedInState(const GameState& state, const std::string& locId) {
    for (const auto& loc : state.locations) {
        if (loc.id == locId) {
            return loc.unlocked;
        }
    }
    return false;
}

} // namespace

std::vector<std::string> advanceTime(GameState& state, int minutes) {
    if (minutes > 0) {
        state.campusTimeMinutes += minutes;
    }
    auto unlocked = syncWorldToClock(state);
    if (state.phase == GamePhase::EXPLORING && state.campusTimeMinutes >= 1560) {
        EndingManager::triggerTimeoutEnding(state);
    }
    return unlocked;
}

std::vector<std::string> syncWorldToClock(GameState& state) {
    std::vector<std::string> newlyUnlockedRooms;

    // 1. Evaluate room unlock conditions (clue/flag OR time window)
    for (auto& loc : state.locations) {
        if (loc.unlocked || loc.stagePreviewOnly) {
            continue;
        }
        if (state.playerFramed && loc.id == "security_room") {
            continue;
        }
        bool flagMet = isFlagSet(state, loc.requiresFlag);
        bool clueMet = !loc.requiresEvidenceId.empty() &&
                       EvidenceManager::hasEvidence(state, loc.requiresEvidenceId);
        bool timeMet = (loc.unlockAfterMinutes > 0 &&
                        state.campusTimeMinutes >= loc.unlockAfterMinutes);

        if (flagMet || clueMet || timeMet) {
            loc.unlocked = true;
            loc.lockReason.clear();
            newlyUnlockedRooms.push_back(loc.name);
        }
    }

    // 2. Sync suspect schedules, positions, and availability
    for (auto& s : state.suspects) {
        if (s.moveAfterMinutes > 0 && state.campusTimeMinutes >= s.moveAfterMinutes &&
            !s.moveToLocationId.empty()) {
            s.currentLocationId = s.moveToLocationId;
        }

        if (s.unavailableAfterMinutes > 0 &&
            state.campusTimeMinutes >= s.unavailableAfterMinutes) {
            s.available = false;
            if (!s.lateUnavailableReason.empty()) {
                s.unavailableReason = s.lateUnavailableReason;
            }
            continue;
        }

        // Suspects become available once their assigned campus wing is unlocked
        if (!s.currentLocationId.empty()) {
            bool roomOpen = isLocationUnlockedInState(state, s.currentLocationId);
            s.available = roomOpen;
            if (!roomOpen && s.unavailableReason.empty()) {
                s.unavailableReason = "Location currently locked.";
            }
        }
    }

    return newlyUnlockedRooms;
}

bool isHotspotActive(const GameState& state, const Hotspot& hs) {
    if (hs.availableAfterMinutes > 0 && state.campusTimeMinutes < hs.availableAfterMinutes) {
        return false;
    }
    return true;
}

} // namespace ClockManager
