#include "engine/ending_manager.h"
#include "engine/evidence_manager.h"

#include <algorithm>

namespace EndingManager {

namespace {

bool isStrongSupportingEvidence(const std::string& id) {
    return id == "ev_cold_drive" ||
           id == "ev_vikram_email_printout" ||
           id == "ev_grant_contract" ||
           id == "ev_shredded_badge_log" ||
           id == "ev_override_slip" ||
           id == "ev_cctv_enhanced" ||
           id == "ev_relay_logs" ||
           id == "ev_relay_telemetry" ||
           id == "ev_cloning_manifest";
}

bool isMisleadingEvidence(const std::string& id) {
    return id == "ev_coffee_receipt" ||
           id == "ev_mira_message" ||
           id == "ev_framed_requisition";
}

void assignRank(ScoreBreakdown& sb) {
    sb.totalScore = sb.clueScore + sb.evidenceAccuracy +
                    sb.interrogationScore + sb.puzzleScore + sb.timeScore;
    if (sb.totalScore >= 425) {
        sb.rankLetter = "S";
        sb.rankTitle = "Master Detective";
    } else if (sb.totalScore >= 350) {
        sb.rankLetter = "A";
        sb.rankTitle = "Elite Investigator";
    } else if (sb.totalScore >= 260) {
        sb.rankLetter = "B";
        sb.rankTitle = "Skilled Detective";
    } else if (sb.totalScore >= 170) {
        sb.rankLetter = "C";
        sb.rankTitle = "Incomplete Investigation";
    } else {
        sb.rankLetter = "D";
        sb.rankTitle = "Wrong Conclusion";
    }
}

} // namespace

ScoreBreakdown computeScoreBreakdown(const GameState& state,
                                     const std::string& culpritId,
                                     const std::string& motiveId,
                                     const std::vector<std::string>& evidenceIds,
                                     const std::string& timelineChoiceId) {
    ScoreBreakdown sb;

    // 1. Clue Discovery (/100)
    int discovered = 0;
    for (const auto& ev : state.evidence) {
        if (ev.discovered) discovered++;
    }
    int targetForFull = std::max(1, static_cast<int>(state.evidence.size()) - 3);
    sb.clueScore = std::clamp((discovered * 100) / targetForFull, 0, 100);

    // 2. Evidence Accuracy (/100)
    int evAcc = 0;
    for (const auto& id : evidenceIds) {
        if (!EvidenceManager::hasEvidence(state, id)) continue;
        if (isStrongSupportingEvidence(id)) evAcc += 22;
        else if (isMisleadingEvidence(id)) evAcc -= 15;
        else evAcc += 10;
    }
    if (motiveId == "grant_fraud") evAcc += 15;
    if (timelineChoiceId == "tl_nair_elena_conspiracy") evAcc += 15;
    if (culpritId != "prof_nair" && !culpritId.empty()) evAcc = std::min(evAcc, 45);
    sb.evidenceAccuracy = std::clamp(evAcc, 0, 100);

    // 3. Interrogation Performance (/100)
    int interviewed = 0;
    for (const auto& s : state.suspects) {
        if (s.interviewed) interviewed++;
    }
    int validLinks = 0;
    for (const auto& c : state.deductionConnections) {
        if (c.valid) validLinks++;
    }
    int interr = interviewed * 8 + state.correctConfrontationsCount * 15 + validLinks * 10;
    sb.interrogationScore = std::clamp(interr, 0, 100);

    // 4. Puzzle & Desktop Performance (/100)
    int puz = 0;
    for (const auto& pz : state.puzzles) {
        if (pz.solved) {
            puz += 22;
            if (pz.solvedInTime) puz += 6;
            if (pz.hintUsed) puz -= 6;
        }
    }
    if (!state.desktop.lockedFolder.locked) puz += 10;
    if (state.desktop.deletedFile.recovered) puz += 10;
    sb.puzzleScore = std::clamp(puz, 0, 100);

    // 5. Time Performance (/100) — full marks <= 12:45 AM (1485), timeout >= 2:00 AM (1560)
    if (state.campusTimeMinutes >= 1560) {
        sb.timeScore = 0;
    } else if (state.campusTimeMinutes <= 1485) {
        sb.timeScore = 100;
    } else {
        int over = state.campusTimeMinutes - 1485;
        sb.timeScore = std::clamp(100 - over, 25, 100);
    }

    assignRank(sb);
    return sb;
}

bool submitAccusation(GameState& state,
                      const std::string& culpritId,
                      const std::string& motiveId,
                      const std::vector<std::string>& evidenceIds,
                      const std::string& timelineChoiceId,
                      std::string& outMessage) {
    if (culpritId.empty() || motiveId.empty() || timelineChoiceId.empty()) {
        outMessage = "Select a primary culprit, motive, and incident reconstruction before submitting.";
        state.lastFeedback = outMessage;
        return false;
    }

    EndingReport report;
    report.completed = true;
    report.accusedSuspectId = culpritId;
    report.accusedMotiveId = motiveId;
    report.timelineChoiceId = timelineChoiceId;
    report.score = computeScoreBreakdown(state, culpritId, motiveId, evidenceIds, timelineChoiceId);

    int strongCount = 0;
    for (const auto& id : evidenceIds) {
        if (EvidenceManager::hasEvidence(state, id) && isStrongSupportingEvidence(id)) {
            strongCount++;
        }
    }

    if (state.playerFramed) {
        report.endingId = "ENDING_C";
        report.title = "Ending C — Framed & Dismissed";
        report.subtitle = "Badge #ETH-07 remained flagged when the Dean convened.";
        report.epilogue =
            "Before your accusation could be entered into the Ethics record, Campus Security produced the uncontested Chemical Requisition "
            "bearing your cloned Ethics Badge #ETH-07. Without submitting your 11:20–11:22 PM alibi pings, your findings were sealed and you were suspended pending inquiry.";
        report.score.totalScore = std::min(report.score.totalScore, 240);
        if (report.score.rankLetter == "S" || report.score.rankLetter == "A" || report.score.rankLetter == "B") {
            report.score.rankLetter = "C";
            report.score.rankTitle = "Incomplete Investigation";
        }
    } else if (culpritId == "prof_nair") {
        bool fullTruth = (motiveId == "grant_fraud" &&
                          timelineChoiceId == "tl_nair_elena_conspiracy" &&
                          strongCount >= 2);
        if (fullTruth) {
            report.endingId = "ENDING_S";
            report.title = "Ending S — True Justice";
            report.subtitle = "Prof. Arvind Nair arrested; Elena's cover-up & Subject 07 fraud exposed.";
            report.epilogue =
                "Armed with the cold-storage Subject 07 waveforms, Master Card #00-A's camera blackout log, and Elena's 10:55 PM override admission, "
                "you dismantled Prof. Nair's alibi before dawn. Nair was detained for tampering with the fume hood interlock and silencing Dr. Vikram Sen to protect the ₹4.5 Crore grant, "
                "while Elena faced disciplinary prosecution for aiding the ventilation cover-up. Kabir and Mira were cleared, and Vikram's integrity was posthumously restored.";
        } else {
            report.endingId = "ENDING_A";
            report.title = "Ending A — Incomplete Justice";
            report.subtitle = "Right suspect named, but key links in the conspiracy slipped through.";
            report.epilogue =
                "Your accusation correctly pointed at Prof. Arvind Nair, triggering an immediate faculty suspension. However, because critical motive or timeline reconstruction pieces were missing, "
                "Nair's lawyers contested the secondary cover-up and delayed criminal charges until the grant board could quietly restructure.";
        }
    } else {
        report.endingId = "ENDING_B";
        report.title = "Ending B — Convenient Scapegoat";
        report.subtitle = "Red herrings misled the inquiry while the true architect walked free.";
        report.epilogue =
            "Security acted swiftly on your formal accusation against '" + culpritId + "', closing the Faraday Wing inquiry before sunrise. "
            "Yet the missing Master Card #00-A logs and altered Subject 07 baselines were quietly buried inside the 4th-floor vault—leaving Prof. Nair untouched.";
    }

    state.ending = report;
    state.phase = GamePhase::ENDED;
    outMessage = report.title;
    state.lastFeedback = outMessage;
    return true;
}

void triggerSecretGhostBroadcast(GameState& state) {
    EndingReport report;
    report.completed = true;
    report.endingId = "ENDING_SECRET";
    report.title = "Secret Ending — The Ghost Broadcast";
    report.subtitle = "Dr. Vikram Sen's dead-man's-switch transmitted the raw truth across campus.";
    report.epilogue =
        "By holding open the recovered Lab 302 telemetry stream for sixty quiet seconds, you kept the carrier handshake alive long enough for Vikram's hidden dead-man's-switch to fire. "
        "Every dean, ethics board member, and campus terminal simultaneously received the unedited Subject 07 waveforms, Master Card #00-A logs, and Vikram's voice memo—shattering the cover-up before dawn.";

    report.score = computeScoreBreakdown(
        state, "prof_nair", "grant_fraud",
        {"ev_cold_drive", "ev_vikram_email_printout", "ev_shredded_badge_log", "ev_relay_telemetry"},
        "tl_nair_elena_conspiracy");
    report.score.totalScore = std::max(report.score.totalScore, 450);
    report.score.rankLetter = "S";
    report.score.rankTitle = "Master Detective";

    state.ending = report;
    state.phase = GamePhase::ENDED;
    state.lastFeedback = report.title;
}

void triggerTimeoutEnding(GameState& state) {
    EndingReport report;
    report.completed = true;
    report.endingId = "ENDING_C";
    report.title = "Ending C — Dawn Cordon (Time Expired)";
    report.subtitle = "Police sealed Faraday Wing at 2:00 AM before you filed a conclusion.";
    report.epilogue =
        "At 2:00 AM, municipal investigators cordoned Faraday Wing and declared the case an accidental solvent leak. "
        "Without a formal accusation filed in time, the truth behind Subject 07 remained locked inside the night.";
    report.score = computeScoreBreakdown(state, "", "", {}, "");
    report.score.rankLetter = "C";
    report.score.rankTitle = "Incomplete Investigation";

    state.ending = report;
    state.phase = GamePhase::ENDED;
    state.lastFeedback = report.title;
}

} // namespace EndingManager
