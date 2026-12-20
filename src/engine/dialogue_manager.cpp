#include "engine/dialogue_manager.h"
#include "engine/confrontation_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"

namespace DialogueManager {

namespace {

SuspectProfile* findSuspectMut(GameState& state, const std::string& id) {
    for (auto& s : state.suspects) {
        if (s.id == id) {
            return &s;
        }
    }
    return nullptr;
}

bool isChoiceAvailable(const GameState& state, const DialogueChoice& choice) {
    if (choice.onceOnly) {
        auto it = state.usedDialogueChoices.find(choice.id);
        if (it != state.usedDialogueChoices.end() && it->second) {
            return false;
        }
    }
    if (!choice.requiredEvidenceId.empty() &&
        !EvidenceManager::hasEvidence(state, choice.requiredEvidenceId)) {
        return false;
    }
    if (!choice.requiredFlag.empty()) {
        auto it = state.flags.find(choice.requiredFlag);
        if (it == state.flags.end() || !it->second) {
            return false;
        }
    }
    return true;
}

void applyNodeEffects(GameState& state, SuspectProfile& suspect, const DialogueNode& node) {
    if (!node.emotion.empty()) {
        suspect.currentEmotion = node.emotion;
    }
    if (!node.setsFlag.empty()) {
        state.flags[node.setsFlag] = true;
    }
    if (!node.grantsEvidenceId.empty()) {
        std::string evName;
        EvidenceManager::discoverEvidence(state, node.grantsEvidenceId, evName);
    }
    if (!node.recordsStatementId.empty()) {
        ConfrontationManager::recordStatement(state, node.recordsStatementId);
    }
    for (const auto& nbId : node.logsNotebookIds) {
        if (NotebookManager::unlockEntry(state, nbId)) {
            CreditManager::applyDelta(state, 5, "Logged key testimony");
        }
    }
}

} // namespace

bool startDialogue(GameState& state, const std::string& suspectId, std::string& outMessage) {
    SuspectProfile* suspect = findSuspectMut(state, suspectId);
    if (!suspect) {
        outMessage = "Suspect not found.";
        state.lastFeedback = outMessage;
        return false;
    }
    if (!suspect->available) {
        outMessage = suspect->unavailableReason.empty()
                         ? (suspect->name + " is not available right now.")
                         : suspect->unavailableReason;
        state.lastFeedback = outMessage;
        return false;
    }

    state.activeSuspectId = suspect->id;
    state.activeDialogueNodeId = suspect->rootNodeId;
    suspect->interviewed = true;

    auto nodeIt = suspect->nodes.find(state.activeDialogueNodeId);
    if (nodeIt != suspect->nodes.end()) {
        applyNodeEffects(state, *suspect, nodeIt->second);
    }

    outMessage = "Speaking with " + suspect->name + ".";
    state.lastFeedback = outMessage;
    return true;
}

bool chooseOption(GameState& state, const std::string& choiceId, std::string& outMessage) {
    if (state.activeSuspectId.empty() || state.activeDialogueNodeId.empty()) {
        outMessage = "No active interview.";
        return false;
    }

    SuspectProfile* suspect = findSuspectMut(state, state.activeSuspectId);
    if (!suspect) {
        outMessage = "Active suspect missing.";
        return false;
    }

    auto nodeIt = suspect->nodes.find(state.activeDialogueNodeId);
    if (nodeIt == suspect->nodes.end()) {
        outMessage = "Dialogue node missing.";
        return false;
    }

    for (const auto& choice : nodeIt->second.choices) {
        if (choice.id == choiceId) {
            if (!isChoiceAvailable(state, choice)) {
                outMessage = "That line of questioning is not available.";
                return false;
            }
            if (choice.onceOnly) {
                state.usedDialogueChoices[choice.id] = true;
            }
            if (!choice.setsFlag.empty()) {
                state.flags[choice.setsFlag] = true;
            }

            if (choice.nextNodeId.empty()) {
                closeDialogue(state);
                outMessage = "Ended conversation with " + suspect->name + ".";
                state.lastFeedback = outMessage;
                return true;
            }

            auto nextIt = suspect->nodes.find(choice.nextNodeId);
            if (nextIt == suspect->nodes.end()) {
                outMessage = "Target dialogue node missing.";
                return false;
            }

            state.activeDialogueNodeId = choice.nextNodeId;
            ClockManager::advanceTime(state, 3);
            applyNodeEffects(state, *suspect, nextIt->second);
            outMessage = suspect->name + " responded.";
            state.lastFeedback = outMessage;
            return true;
        }
    }

    outMessage = "Invalid dialogue choice.";
    return false;
}

void closeDialogue(GameState& state) {
    state.activeSuspectId.clear();
    state.activeDialogueNodeId.clear();
}

std::vector<DialogueChoice> getAvailableChoices(const GameState& state, const DialogueNode& node) {
    std::vector<DialogueChoice> available;
    for (const auto& c : node.choices) {
        if (isChoiceAvailable(state, c)) {
            available.push_back(c);
        }
    }
    return available;
}

} // namespace DialogueManager
