#include "engine/twist_manager.h"
#include "engine/evidence_manager.h"
#include "engine/notebook_manager.h"
#include "systems/clock_manager.h"
#include "systems/credit_manager.h"

#include <algorithm>

namespace TwistManager {

bool evaluateTwistTrigger(GameState& state) {
    if (state.twistTriggered || state.phase != GamePhase::EXPLORING) {
        return false;
    }

    int discoveredCount = 0;
    for (const auto& ev : state.evidence) {
        if (ev.discovered) {
            discoveredCount++;
        }
    }

    if (discoveredCount < 6 || state.correctConfrontationsCount < 2) {
        return false;
    }

    state.twistTriggered = true;
    state.playerFramed = true;
    state.playerCleared = false;

    NotebookManager::unlockEntry(state, "nb_twist_memo");
    NotebookManager::unlockEntry(state, "nb_twist_photo");

    std::string framedEvName;
    EvidenceManager::discoverEvidence(state, "ev_framed_requisition", framedEvName);

    // Lock Security & CCTV Desk until Arjun proves badge cloning
    for (auto& loc : state.locations) {
        if (loc.id == "security_room") {
            loc.unlocked = false;
            loc.lockReason =
                "SUSPENDED — Campus Security flagged your Ethics Badge #ETH-07 on Solvent Order #409. Clear your name first!";
        }
    }
    if (state.currentLocationId == "security_room") {
        state.currentLocationId = "lab_302";
    }

    // Shift available suspects toward hostile/accusatory tone
    for (auto& s : state.suspects) {
        if (s.available) {
            s.currentEmotion = "Accusatory";
        }
    }
    ClockManager::syncWorldToClock(state);

    state.lastFeedback =
        "TWIST ALERT: An anonymous dossier linked YOUR Ethics Badge #ETH-07 to the sedative order! Security Room is locked until you prove your alibi.";
    return true;
}

bool clearPlayerName(GameState& state,
                     const std::vector<std::string>& evidenceIds,
                     std::string& outMessage) {
    if (!state.twistTriggered) {
        outMessage = "You are not currently suspected of any crime.";
        return false;
    }
    if (state.playerCleared) {
        outMessage = "Your Ethics Badge #ETH-07 has already been cleared.";
        return true;
    }

    auto hasSubmitted = [&](const std::string& id) {
        return std::find(evidenceIds.begin(), evidenceIds.end(), id) != evidenceIds.end() &&
               EvidenceManager::hasEvidence(state, id);
    };

    bool hasGate = hasSubmitted("ev_gate_receipt");
    bool hasWifi = hasSubmitted("ev_courtyard_wifi");

    if (!hasGate || !hasWifi) {
        outMessage =
            "Insufficient alibi proof. Submit BOTH your 11:20 PM Northgate Turnstile Pass (Hostel 14B) "
            "and your 11:22 PM Courtyard Eduroam Ping (Old Archive Library) to prove Badge #ETH-07 was cloned.";
        state.lastFeedback = outMessage;
        return false;
    }

    state.playerFramed = false;
    state.playerCleared = true;

    for (auto& loc : state.locations) {
        if (loc.id == "security_room") {
            loc.unlocked = true;
            loc.lockReason.clear();
        }
    }
    for (auto& s : state.suspects) {
        if (s.available) {
            s.currentEmotion = "Shaken";
        }
    }

    NotebookManager::unlockEntry(state, "nb_twist_cleared");
    CreditManager::applyDelta(state, 25, "Cleared framing twist (Badge #ETH-07 cloning proven)");
    ClockManager::advanceTime(state, 3);
    ClockManager::syncWorldToClock(state);

    outMessage =
        "ALIBI VERIFIED: Dual timestamped pings prove you were across campus at 11:20–11:22 PM. "
        "Badge #ETH-07 was cloned! Security & CCTV Desk access is restored (+25 CR).";
    state.lastFeedback = outMessage;
    return true;
}

} // namespace TwistManager
