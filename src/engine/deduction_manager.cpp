#include "engine/deduction_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"
#include "utils/string_utils.h"

namespace DeductionManager {

namespace {

const DeductionNode* findNode(const GameState& state, const std::string& id) {
    for (const auto& n : state.deductionNodes) {
        if (n.id == id) return &n;
    }
    return nullptr;
}

bool pairMatches(const std::string& a1, const std::string& b1,
                 const std::string& a2, const std::string& b2) {
    return (a1 == a2 && b1 == b2) || (a1 == b2 && b1 == a2);
}

} // namespace

bool isNodeUnlocked(const GameState& state, const DeductionNode& node) {
    if (node.kind == "CLUE") {
        return EvidenceManager::hasEvidence(state, node.refId);
    }
    if (node.kind == "SUSPECT") {
        for (const auto& s : state.suspects) {
            if (s.id == node.refId) {
                return s.available || s.interviewed;
            }
        }
        return false;
    }
    if (node.kind == "LOCATION") {
        for (const auto& loc : state.locations) {
            if (loc.id == node.refId) {
                return loc.unlocked && loc.visited;
            }
        }
        return false;
    }
    if (node.kind == "STATEMENT") {
        for (const auto& st : state.recordedStatements) {
            if (st.id == node.refId) {
                return st.recorded;
            }
        }
        return false;
    }
    return false;
}

bool connectNodes(GameState& state,
                  const std::string& nodeA,
                  const std::string& nodeB,
                  std::string& outMessage) {
    if (nodeA.empty() || nodeB.empty() || nodeA == nodeB) {
        outMessage = "Select two different pins on the Red-String Board to connect.";
        state.lastFeedback = outMessage;
        return false;
    }

    const DeductionNode* nA = findNode(state, nodeA);
    const DeductionNode* nB = findNode(state, nodeB);
    if (!nA || !nB || !isNodeUnlocked(state, *nA) || !isNodeUnlocked(state, *nB)) {
        outMessage = "Both selected board pins must be unlocked before connecting.";
        state.lastFeedback = outMessage;
        return false;
    }

    for (const auto& existing : state.deductionConnections) {
        if (pairMatches(existing.nodeA, existing.nodeB, nodeA, nodeB)) {
            outMessage = "Those two pins are already connected: " + existing.title;
            state.lastFeedback = outMessage;
            return false;
        }
    }

    for (const auto& rule : state.deductionRules) {
        if (pairMatches(rule.nodeA, rule.nodeB, nodeA, nodeB)) {
            DeductionConnection conn;
            conn.id = "link_" + std::to_string(state.deductionConnections.size() + 1);
            conn.nodeA = nodeA;
            conn.nodeB = nodeB;
            conn.valid = true;
            conn.title = rule.title;
            conn.summary = rule.insightText;
            conn.timeLabel = strutil::formatClockMinutes(state.campusTimeMinutes);
            state.deductionConnections.push_back(conn);

            if (!rule.setsFlag.empty()) {
                state.flags[rule.setsFlag] = true;
            }
            if (!rule.logsNotebookId.empty()) {
                NotebookManager::unlockEntry(state, rule.logsNotebookId);
            }
            if (!rule.unlocksLocationId.empty()) {
                for (auto& loc : state.locations) {
                    if (loc.id == rule.unlocksLocationId) {
                        loc.unlocked = true;
                        loc.lockReason.clear();
                    }
                }
            }

            CreditManager::applyDelta(state, rule.creditReward, "Valid deduction: " + rule.title);
            ClockManager::advanceTime(state, 2);

            outMessage = "[VALID DEDUCTION] " + rule.title + " — " + rule.insightText;
            state.lastFeedback = outMessage;
            return true;
        }
    }

    // Invalid pair -> log as unverified theory without dead-ending the player
    DeductionConnection badConn;
    badConn.id = "link_" + std::to_string(state.deductionConnections.size() + 1);
    badConn.nodeA = nodeA;
    badConn.nodeB = nodeB;
    badConn.valid = false;
    badConn.title = "Unverified Link: " + nA->label + " ↔ " + nB->label;
    badConn.summary = "No factual contradiction or causal link supports pairing '" +
                      nA->label + "' with '" + nB->label + "' yet.";
    badConn.timeLabel = strutil::formatClockMinutes(state.campusTimeMinutes);
    state.deductionConnections.push_back(badConn);

    // Avoid duplicate dynamic notebook entry for same invalid pair
    std::string theoryId = "nb_false_" + badConn.id;
    NotebookEntry theoryEntry;
    theoryEntry.id = theoryId;
    theoryEntry.category = NotebookCategory::UNVERIFIED_THEORY;
    theoryEntry.title = badConn.title;
    theoryEntry.detail = badConn.summary + " Re-check timestamps and physical clues before relying on this theory.";
    theoryEntry.source = "Red-String Deduction Board";
    theoryEntry.unlocked = true;
    state.notebookEntries.push_back(theoryEntry);

    ClockManager::advanceTime(state, 1);
    outMessage = "[UNVERIFIED THEORY] " + badConn.summary;
    state.lastFeedback = outMessage;
    return true;
}

} // namespace DeductionManager
