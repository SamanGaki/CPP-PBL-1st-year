#include "systems/desktop_manager.h"
#include "engine/ending_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"
#include "utils/string_utils.h"

#include <ctime>

namespace DesktopManager {

bool openDesktop(GameState& state, std::string& outMessage) {
    if (!state.desktop.openedOnce) {
        state.desktop.openedOnce = true;
        DesktopActivityEntry entry;
        entry.timestamp = strutil::formatClockMinutes(state.campusTimeMinutes);
        entry.actor = "ETHICS_REVIEW_07";
        entry.action = "Mounted local recovery console (Read-Only Diagnostic).";
        state.desktop.activityLog.push_back(entry);
    }
    outMessage = "Mounted simulated campus workstation.";
    state.desktop.lastStatus = outMessage;
    state.lastFeedback = outMessage;
    return true;
}

bool readEmail(GameState& state, const std::string& emailId, std::string& outMessage) {
    for (auto& mail : state.desktop.emails) {
        if (mail.id == emailId) {
            bool firstRead = !mail.read;
            mail.read = true;
            if (!mail.grantsEvidenceId.empty()) {
                std::string evName;
                EvidenceManager::discoverEvidence(state, mail.grantsEvidenceId, evName);
            }
            if (!mail.logsNotebookId.empty()) {
                NotebookManager::unlockEntry(state, mail.logsNotebookId);
            }
            if (firstRead) {
                ClockManager::advanceTime(state, 1);
            }
            outMessage = "Opened email: " + mail.subject;
            state.desktop.lastStatus = outMessage;
            state.lastFeedback = outMessage;
            return true;
        }
    }
    outMessage = "Email not found.";
    state.desktop.lastStatus = outMessage;
    return false;
}

bool unlockFolder(GameState& state, const std::string& password, std::string& outMessage) {
    if (!state.desktop.lockedFolder.locked) {
        outMessage = "Folder '" + state.desktop.lockedFolder.name + "' is already unlocked.";
        state.desktop.lastStatus = outMessage;
        return true;
    }

    std::string attempt = strutil::toLower(strutil::trim(password));
    std::string expected = strutil::toLower(strutil::trim(state.desktop.lockedFolder.expectedPassword));
    if (attempt != expected) {
        outMessage = "Incorrect folder password. Hint: " + state.desktop.lockedFolder.passwordHint;
        state.desktop.lastStatus = outMessage;
        state.lastFeedback = outMessage;
        return false;
    }

    state.desktop.lockedFolder.locked = false;
    DesktopActivityEntry logEntry;
    logEntry.timestamp = strutil::formatClockMinutes(state.campusTimeMinutes);
    logEntry.actor = "ETHICS_REVIEW_07";
    logEntry.action = "Decrypted folder '" + state.desktop.lockedFolder.name + "'.";
    state.desktop.activityLog.push_back(logEntry);

    if (!state.desktop.lockedFolder.grantsEvidenceId.empty()) {
        std::string evName;
        EvidenceManager::discoverEvidence(state, state.desktop.lockedFolder.grantsEvidenceId, evName);
    }
    if (!state.desktop.lockedFolder.logsNotebookId.empty()) {
        NotebookManager::unlockEntry(state, state.desktop.lockedFolder.logsNotebookId);
    }

    CreditManager::applyDelta(state, 15, "Decrypted protected desktop folder");
    ClockManager::advanceTime(state, 2);
    outMessage = "Folder unlocked: " + state.desktop.lockedFolder.contentsSummary;
    state.desktop.lastStatus = outMessage;
    state.lastFeedback = outMessage;
    return true;
}

bool recoverDeletedFile(GameState& state, const std::string& recoveryCode, std::string& outMessage) {
    if (state.desktop.deletedFile.recovered) {
        outMessage = "File '" + state.desktop.deletedFile.filename + "' has already been recovered.";
        state.desktop.lastStatus = outMessage;
        return true;
    }

    std::string attempt = strutil::toLower(strutil::trim(recoveryCode));
    std::string expected = strutil::toLower(strutil::trim(state.desktop.deletedFile.expectedRecoveryCode));
    if (attempt != expected) {
        outMessage = "Sector checksum mismatch. " + state.desktop.deletedFile.sectorHint;
        state.desktop.lastStatus = outMessage;
        state.lastFeedback = outMessage;
        return false;
    }

    state.desktop.deletedFile.recovered = true;
    DesktopActivityEntry logEntry;
    logEntry.timestamp = strutil::formatClockMinutes(state.campusTimeMinutes);
    logEntry.actor = "RECOVERY_TOOL";
    logEntry.action = "Restored deleted file '" + state.desktop.deletedFile.filename + "'.";
    state.desktop.activityLog.push_back(logEntry);

    if (!state.desktop.deletedFile.grantsEvidenceId.empty()) {
        std::string evName;
        EvidenceManager::discoverEvidence(state, state.desktop.deletedFile.grantsEvidenceId, evName);
    }
    if (!state.desktop.deletedFile.logsNotebookId.empty()) {
        NotebookManager::unlockEntry(state, state.desktop.deletedFile.logsNotebookId);
    }

    CreditManager::applyDelta(state, 15, "Recovered wiped system audit log");
    ClockManager::advanceTime(state, 2);
    outMessage = "Recovered '" + state.desktop.deletedFile.filename + "' into Evidence Inventory!";
    state.desktop.lastStatus = outMessage;
    state.lastFeedback = outMessage;
    return true;
}

bool setTelemetryScreen(GameState& state, bool open, std::string& outMessage) {
    state.desktop.telemetryScreenOpen = open;
    if (open) {
        state.desktop.telemetryOpenedEpoch = static_cast<long long>(std::time(nullptr));
        outMessage = "Opened Lab Telemetry Dead-Man's-Switch Monitor. Listening for carrier pulse...";
    } else {
        state.desktop.telemetryOpenedEpoch = 0;
        outMessage = "Closed Lab Telemetry Monitor.";
    }
    state.desktop.lastStatus = outMessage;
    return true;
}

bool pollTelemetrySecret(GameState& state, bool& outTriggered, int& outRemainingSeconds) {
    outTriggered = false;
    outRemainingSeconds = 60;

    if (!state.desktop.telemetryScreenOpen || state.desktop.telemetryOpenedEpoch <= 0 ||
        state.phase != GamePhase::EXPLORING) {
        return false;
    }

    // Must have recovered telemetry evidence or solved the relay puzzle first
    if (!EvidenceManager::hasEvidence(state, "ev_relay_telemetry") &&
        !state.desktop.deletedFile.recovered) {
        return false;
    }

    long long now = static_cast<long long>(std::time(nullptr));
    long long elapsed = now - state.desktop.telemetryOpenedEpoch;
    if (elapsed < 0) elapsed = 0;

    if (elapsed >= 60) {
        outTriggered = true;
        outRemainingSeconds = 0;
        EndingManager::triggerSecretGhostBroadcast(state);
        return true;
    }

    outRemainingSeconds = 60 - static_cast<int>(elapsed);
    return true;
}

} // namespace DesktopManager
