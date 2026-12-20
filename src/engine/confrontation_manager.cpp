#include "engine/confrontation_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "engine/twist_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"

namespace ConfrontationManager {

namespace {

SuspectProfile* findSuspectMut(GameState& state, const std::string& id) {
    for (auto& s : state.suspects) {
        if (s.id == id) return &s;
    }
    return nullptr;
}

RecordedStatement* findStatementMut(GameState& state, const std::string& id) {
    for (auto& st : state.recordedStatements) {
        if (st.id == id) return &st;
    }
    return nullptr;
}

const ConfrontationRule* findMatchingRule(const GameState& state,
                                          const std::string& targetSuspectId,
                                          const std::string& statementId,
                                          const std::string& evidenceId) {
    // 1. Exact match on suspect + statement + evidence
    for (const auto& rule : state.confrontationRules) {
        if (rule.targetSuspectId == targetSuspectId &&
            rule.statementId == statementId &&
            rule.evidenceId == evidenceId) {
            return &rule;
        }
    }
    // 2. Fallback match on suspect + statement with wildcard evidence
    for (const auto& rule : state.confrontationRules) {
        if (rule.targetSuspectId == targetSuspectId &&
            rule.statementId == statementId &&
            rule.evidenceId == "*") {
            return &rule;
        }
    }
    return nullptr;
}

} // namespace

bool recordStatement(GameState& state, const std::string& statementId) {
    if (statementId.empty()) return false;
    RecordedStatement* st = findStatementMut(state, statementId);
    if (!st) return false;
    if (!st->recorded) {
        st->recorded = true;
        return true;
    }
    return false;
}

bool presentConfrontation(GameState& state,
                          const std::string& targetSuspectId,
                          const std::string& statementId,
                          const std::string& evidenceId,
                          std::string& outMessage) {
    SuspectProfile* suspect = findSuspectMut(state, targetSuspectId);
    if (!suspect || !suspect->available) {
        outMessage = "Target suspect is not available for confrontation.";
        state.lastFeedback = outMessage;
        return false;
    }

    RecordedStatement* stmt = findStatementMut(state, statementId);
    if (!stmt || !stmt->recorded) {
        outMessage = "Select a recorded suspect quote first.";
        state.lastFeedback = outMessage;
        return false;
    }

    if (!EvidenceManager::hasEvidence(state, evidenceId)) {
        outMessage = "Select a discovered piece of evidence from your inventory.";
        state.lastFeedback = outMessage;
        return false;
    }

    std::string key = targetSuspectId + "|" + statementId + "|" + evidenceId;
    if (state.usedConfrontations[key]) {
        state.lastConfrontationOutcome = "already_used";
        state.lastConfrontationText =
            suspect->name + ": \"You already pressed me with that exact quote and evidence earlier, Arjun. Try another angle.\"";
        outMessage = state.lastConfrontationText;
        state.lastFeedback = "[Already Used] " + outMessage;
        return true;
    }

    state.usedConfrontations[key] = true;
    const ConfrontationRule* rule =
        findMatchingRule(state, targetSuspectId, statementId, evidenceId);

    if (rule && rule->outcome == "correct") {
        stmt->confronted = true;
        state.correctConfrontationsCount++;
        state.lastConfrontationOutcome = "correct";
        state.lastConfrontationText = suspect->name + ": \"" + rule->reactionText + "\"";
        if (!rule->newEmotion.empty()) {
            suspect->currentEmotion = rule->newEmotion;
        }
        if (!rule->setsFlag.empty()) {
            state.flags[rule->setsFlag] = true;
        }
        if (!rule->grantsEvidenceId.empty()) {
            std::string evName;
            EvidenceManager::discoverEvidence(state, rule->grantsEvidenceId, evName);
        }
        if (!rule->logsNotebookId.empty()) {
            NotebookManager::unlockEntry(state, rule->logsNotebookId);
        }
        if (!rule->unlocksLocationId.empty()) {
            for (auto& loc : state.locations) {
                if (loc.id == rule->unlocksLocationId) {
                    loc.unlocked = true;
                    loc.lockReason.clear();
                }
            }
        }
        CreditManager::applyDelta(state, 15, "Successful evidence confrontation (" + suspect->name + ")");
        ClockManager::advanceTime(state, 4);
        outMessage = "[CONTRADICTION PROVEN] " + state.lastConfrontationText;
        state.lastFeedback = outMessage;
        TwistManager::evaluateTwistTrigger(state);
        return true;
    }

    if (rule && rule->outcome == "insufficient") {
        state.lastConfrontationOutcome = "insufficient";
        state.lastConfrontationText = suspect->name + ": \"" + rule->reactionText + "\"";
        ClockManager::advanceTime(state, 2);
        outMessage = "[INSUFFICIENT PROOF] " + state.lastConfrontationText;
        state.lastFeedback = outMessage;
        return true;
    }

    // Irrelevant confrontation (either explicit irrelevant rule or unmatched pair)
    state.lastConfrontationOutcome = "irrelevant";
    if (rule && !rule->reactionText.empty()) {
        state.lastConfrontationText = suspect->name + ": \"" + rule->reactionText + "\"";
    } else {
        bool isCross = (stmt->suspectId != targetSuspectId);
        state.lastConfrontationText =
            suspect->name + ": \"" +
            (isCross
                 ? ("What " + stmt->suspectName + " said and that item don't connect to me at all. Don't waste my time.")
                 : "That evidence has nothing to do with what I told you. Stop reaching.") +
            "\"";
    }

    CreditManager::applyDelta(state, -10, "Irrelevant confrontation (" + suspect->name + ")");
    ClockManager::advanceTime(state, 2);
    outMessage = "[IRRELEVANT] " + state.lastConfrontationText;
    state.lastFeedback = outMessage;
    return true;
}

} // namespace ConfrontationManager
