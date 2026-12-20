#include "systems/puzzle_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"
#include "utils/string_utils.h"

#include <algorithm>
#include <cmath>
#include <ctime>

namespace PuzzleManager {

namespace {

ForensicPuzzle* findPuzzleMut(GameState& state, const std::string& id) {
    for (auto& pz : state.puzzles) {
        if (pz.id == id) return &pz;
    }
    return nullptr;
}

} // namespace

int getRemainingSeconds(const ForensicPuzzle& pz) {
    if (pz.solved) return 0;
    if (!pz.started || pz.startEpochSeconds <= 0) return pz.timeLimitSeconds;
    long long now = static_cast<long long>(std::time(nullptr));
    long long elapsed = std::max(0LL, now - pz.startEpochSeconds);
    return std::max(0, pz.timeLimitSeconds - static_cast<int>(elapsed));
}

bool startPuzzle(GameState& state, const std::string& puzzleId, std::string& outMessage) {
    ForensicPuzzle* pz = findPuzzleMut(state, puzzleId);
    if (!pz) {
        outMessage = "Forensic puzzle not found.";
        return false;
    }
    if (!pz->started && !pz->solved) {
        pz->started = true;
        pz->startEpochSeconds = static_cast<long long>(std::time(nullptr));
    }
    outMessage = "Forensic bench active: " + pz->title;
    state.lastFeedback = outMessage;
    return true;
}

bool requestHint(GameState& state, const std::string& puzzleId, std::string& outMessage) {
    ForensicPuzzle* pz = findPuzzleMut(state, puzzleId);
    if (!pz) {
        outMessage = "Forensic puzzle not found.";
        return false;
    }
    if (pz->solved) {
        outMessage = "This puzzle is already solved.";
        return false;
    }
    if (!pz->started) {
        outMessage = "Start the forensic timer before requesting a hint.";
        return false;
    }
    if (getRemainingSeconds(*pz) > 0) {
        outMessage = "Manual hints unlock once the forensic timer expires.";
        state.lastFeedback = outMessage;
        return false;
    }

    if (!pz->hintUsed) {
        pz->hintUsed = true;
        CreditManager::applyDelta(state, -10, "Manual forensic hint (" + pz->title + ")");
    }
    outMessage = "HINT: " + pz->hintText;
    state.lastFeedback = outMessage;
    return true;
}

bool submitPuzzle(GameState& state,
                  const std::string& puzzleId,
                  int brightness,
                  int contrast,
                  const std::string& answer,
                  std::string& outMessage) {
    ForensicPuzzle* pz = findPuzzleMut(state, puzzleId);
    if (!pz) {
        outMessage = "Forensic puzzle not found.";
        return false;
    }
    if (pz->solved) {
        outMessage = "Already solved: " + pz->successText;
        return true;
    }
    if (!pz->started) {
        pz->started = true;
        pz->startEpochSeconds = static_cast<long long>(std::time(nullptr));
    }

    bool matched = false;
    if (pz->type == "CCTV_CONTRAST") {
        matched = (std::abs(brightness - pz->targetBrightness) <= pz->tolerance &&
                   std::abs(contrast - pz->targetContrast) <= pz->tolerance);
    } else {
        std::string cleanAns = strutil::toLower(strutil::trim(answer));
        std::string cleanExp = strutil::toLower(strutil::trim(pz->expectedAnswer));
        matched = (!cleanAns.empty() && cleanAns == cleanExp);
    }

    if (!matched) {
        if (pz->type == "CCTV_CONTRAST") {
            outMessage = "Image grain obscures the badge timestamp. Keep tuning brightness and contrast.";
        } else {
            outMessage = "Sequence or cipher mismatch. Double-check the clues and try again.";
        }
        state.lastFeedback = outMessage;
        return false;
    }

    bool inTime = (getRemainingSeconds(*pz) > 0);
    pz->solved = true;
    pz->solvedInTime = inTime;

    if (!pz->grantsEvidenceId.empty()) {
        std::string evName;
        EvidenceManager::discoverEvidence(state, pz->grantsEvidenceId, evName);
    }
    if (!pz->logsNotebookId.empty()) {
        NotebookManager::unlockEntry(state, pz->logsNotebookId);
    }

    if (inTime) {
        CreditManager::applyDelta(state, 20, "Solved forensic puzzle in time (" + pz->title + ")");
    } else {
        CreditManager::applyDelta(state, 5, "Solved forensic puzzle after timeout (" + pz->title + ")");
    }
    ClockManager::advanceTime(state, 3);

    outMessage = (inTime ? "[SOLVED IN TIME +20 CR] " : "[SOLVED] ") + pz->successText;
    state.lastFeedback = outMessage;
    return true;
}

} // namespace PuzzleManager
