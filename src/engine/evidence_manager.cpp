#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "engine/twist_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"
#include "utils/string_utils.h"

namespace EvidenceManager {

namespace {

EvidenceItem* findEvidenceMut(GameState& state, const std::string& id) {
    for (auto& item : state.evidence) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

const EvidenceItem* findEvidence(const GameState& state, const std::string& id) {
    for (const auto& item : state.evidence) {
        if (item.id == id) {
            return &item;
        }
    }
    return nullptr;
}

} // namespace

bool hasEvidence(const GameState& state, const std::string& evidenceId) {
    const EvidenceItem* item = findEvidence(state, evidenceId);
    return item != nullptr && item->discovered;
}

bool discoverEvidence(GameState& state, const std::string& evidenceId, std::string& outName) {
    if (evidenceId.empty()) {
        return false;
    }
    EvidenceItem* item = findEvidenceMut(state, evidenceId);
    if (!item) {
        return false;
    }
    outName = item->name;
    if (!item->discovered) {
        item->discovered = true;
        item->foundTimeLabel = strutil::formatClockMinutes(state.campusTimeMinutes);
        CreditManager::applyDelta(state, 10, "Discovered clue: " + item->name);
        ClockManager::syncWorldToClock(state);
        TwistManager::evaluateTwistTrigger(state);
        return true;
    }
    return false;
}

bool toggleImportant(GameState& state, const std::string& evidenceId, std::string& outMessage) {
    EvidenceItem* item = findEvidenceMut(state, evidenceId);
    if (!item || !item->discovered) {
        outMessage = "Evidence item not available.";
        return false;
    }
    item->markedImportant = !item->markedImportant;
    outMessage = item->markedImportant
                     ? ("Marked '" + item->name + "' as important.")
                     : ("Unmarked '" + item->name + "'.");
    return true;
}

bool compareEvidence(GameState& state,
                     const std::string& idA,
                     const std::string& idB,
                     std::string& outMessage) {
    if (idA.empty() || idB.empty() || idA == idB) {
        state.comparisonSuccess = false;
        outMessage = "Select two different discovered clues to compare.";
        state.lastComparisonResult = outMessage;
        return false;
    }

    const EvidenceItem* itemA = findEvidence(state, idA);
    const EvidenceItem* itemB = findEvidence(state, idB);
    if (!itemA || !itemB || !itemA->discovered || !itemB->discovered) {
        state.comparisonSuccess = false;
        outMessage = "Both clues must be discovered before comparing.";
        state.lastComparisonResult = outMessage;
        return false;
    }

    auto insightIt = itemA->comparisonInsights.find(idB);
    if (insightIt != itemA->comparisonInsights.end()) {
        state.comparisonSuccess = true;
        outMessage = insightIt->second;
        state.lastComparisonResult = outMessage;

        auto nbIt = itemA->comparisonNotebookLogs.find(idB);
        if (nbIt != itemA->comparisonNotebookLogs.end()) {
            if (NotebookManager::unlockEntry(state, nbIt->second)) {
                CreditManager::applyDelta(state, 15, "Evidence comparison contradiction");
            }
        }
        return true;
    }

    state.comparisonSuccess = false;
    outMessage = "No direct link or contradiction spotted between '" + itemA->name + "' and '" +
                 itemB->name + "'.";
    state.lastComparisonResult = outMessage;
    return false;
}

} // namespace EvidenceManager
