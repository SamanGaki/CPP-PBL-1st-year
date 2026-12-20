#include "engine/exploration_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"

namespace ExplorationManager {

bool enterLocation(GameState& state, const std::string& locationId, std::string& outMessage) {
    ClockManager::syncWorldToClock(state);

    for (auto& loc : state.locations) {
        if (loc.id == locationId) {
            if (!loc.unlocked) {
                outMessage = loc.lockReason.empty() ? (loc.name + " is currently locked.") : loc.lockReason;
                state.lastFeedback = outMessage;
                return false;
            }
            bool changedRoom = (state.currentLocationId != loc.id);
            state.currentLocationId = loc.id;
            loc.visited = true;
            state.activeSuspectId.clear();
            state.activeDialogueNodeId.clear();

            if (changedRoom) {
                ClockManager::advanceTime(state, 5);
            }
            outMessage = "Entered " + loc.name + ".";
            state.lastFeedback = outMessage;
            return true;
        }
    }
    outMessage = "Unknown campus location.";
    state.lastFeedback = outMessage;
    return false;
}

bool inspectHotspot(GameState& state, const std::string& hotspotId, std::string& outMessage) {
    RoomLocation* currentRoom = nullptr;
    for (auto& loc : state.locations) {
        if (loc.id == state.currentLocationId) {
            currentRoom = &loc;
            break;
        }
    }
    if (!currentRoom) {
        outMessage = "No active location.";
        state.lastFeedback = outMessage;
        return false;
    }

    for (auto& hs : currentRoom->hotspots) {
        if (hs.id == hotspotId) {
            if (!ClockManager::isHotspotActive(state, hs)) {
                outMessage = "Nothing unusual here yet—check back later as the night unfolds.";
                state.lastFeedback = outMessage;
                return false;
            }
            // Check flag lock (e.g., locked cabinet needing brass key under coaster)
            if (!hs.requiresFlag.empty() && !state.flags[hs.requiresFlag]) {
                outMessage = hs.lockedMessage.empty() ? "Locked." : hs.lockedMessage;
                state.lastFeedback = outMessage;
                return false;
            }
            // Check evidence lock
            if (!hs.requiresEvidenceId.empty() &&
                !EvidenceManager::hasEvidence(state, hs.requiresEvidenceId)) {
                outMessage = hs.lockedMessage.empty() ? "You need another clue first." : hs.lockedMessage;
                state.lastFeedback = outMessage;
                return false;
            }

            bool firstTime = !hs.inspected;
            hs.inspected = true;

            if (!hs.setsFlag.empty()) {
                state.flags[hs.setsFlag] = true;
            }

            std::string foundEvName;
            bool newEvidence = false;
            if (!hs.grantsEvidenceId.empty()) {
                newEvidence = EvidenceManager::discoverEvidence(state, hs.grantsEvidenceId, foundEvName);
            }

            if (!hs.logsNotebookId.empty()) {
                NotebookManager::unlockEntry(state, hs.logsNotebookId);
            }

            std::vector<std::string> unlockedRooms;
            if (firstTime) {
                unlockedRooms = ClockManager::advanceTime(state, 2);
            } else {
                unlockedRooms = ClockManager::syncWorldToClock(state);
            }

            // Award +10 credits once all currently active hotspots in this room are inspected
            if (!currentRoom->completionRewarded) {
                bool allDone = true;
                for (const auto& checkHs : currentRoom->hotspots) {
                    if (ClockManager::isHotspotActive(state, checkHs) && !checkHs.inspected) {
                        allDone = false;
                        break;
                    }
                }
                if (allDone) {
                    currentRoom->completionRewarded = true;
                    CreditManager::applyDelta(state, 10, "Completed location scan: " + currentRoom->name);
                }
            }

            outMessage = hs.name + ": " + hs.inspectionText;
            if (newEvidence) {
                outMessage += " [Evidence Added: " + foundEvName + " (+10 CR)]";
            }
            if (!unlockedRooms.empty()) {
                outMessage += " [New Location Unlocked: " + unlockedRooms[0] + "]";
            }
            state.lastFeedback = outMessage;
            return true;
        }
    }

    outMessage = "Object not found in this room.";
    state.lastFeedback = outMessage;
    return false;
}

} // namespace ExplorationManager
