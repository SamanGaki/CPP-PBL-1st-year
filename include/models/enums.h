#ifndef ASHEN_ENUMS_H
#define ASHEN_ENUMS_H

#include <string>

// High-level game screen / lifecycle state controlled by C++.
enum class GamePhase {
    MAIN_MENU = 0,
    INTRO,
    BRIEFING,
    EXPLORING,
    PAUSED,
    ENDED
};

// Classification for evidence items (mix of key, misleading, incomplete, corroborating).
enum class EvidenceQuality {
    KEY = 0,
    CORROBORATING,
    INCOMPLETE,
    MISLEADING
};

// Categories shown in the Detective Notebook.
enum class NotebookCategory {
    CONFIRMED_FACT = 0,
    SUSPECT_CLAIM,
    UNVERIFIED_THEORY,
    TIMELINE_EVENT,
    UNRESOLVED_QUESTION
};

// Interactive hotspot behavior inside a room.
enum class HotspotType {
    EVIDENCE = 0,
    DISTRACTION,
    LOCKED_CLUE,
    PUZZLE_HOOK
};

inline std::string gamePhaseToString(GamePhase phase) {
    switch (phase) {
        case GamePhase::MAIN_MENU: return "MAIN_MENU";
        case GamePhase::INTRO:     return "INTRO";
        case GamePhase::BRIEFING:  return "BRIEFING";
        case GamePhase::EXPLORING: return "EXPLORING";
        case GamePhase::PAUSED:    return "PAUSED";
        case GamePhase::ENDED:     return "ENDED";
    }
    return "MAIN_MENU";
}

inline GamePhase gamePhaseFromString(const std::string& s) {
    if (s == "INTRO") return GamePhase::INTRO;
    if (s == "BRIEFING") return GamePhase::BRIEFING;
    if (s == "EXPLORING") return GamePhase::EXPLORING;
    if (s == "PAUSED") return GamePhase::PAUSED;
    if (s == "ENDED") return GamePhase::ENDED;
    return GamePhase::MAIN_MENU;
}

inline std::string evidenceQualityToString(EvidenceQuality q) {
    switch (q) {
        case EvidenceQuality::KEY:           return "Key Clue";
        case EvidenceQuality::CORROBORATING: return "Corroborating";
        case EvidenceQuality::INCOMPLETE:    return "Incomplete";
        case EvidenceQuality::MISLEADING:    return "Misleading";
    }
    return "Unknown";
}

inline std::string notebookCategoryToString(NotebookCategory cat) {
    switch (cat) {
        case NotebookCategory::CONFIRMED_FACT:      return "CONFIRMED_FACT";
        case NotebookCategory::SUSPECT_CLAIM:       return "SUSPECT_CLAIM";
        case NotebookCategory::UNVERIFIED_THEORY:   return "UNVERIFIED_THEORY";
        case NotebookCategory::TIMELINE_EVENT:      return "TIMELINE_EVENT";
        case NotebookCategory::UNRESOLVED_QUESTION: return "UNRESOLVED_QUESTION";
    }
    return "CONFIRMED_FACT";
}

inline NotebookCategory notebookCategoryFromString(const std::string& s) {
    if (s == "SUSPECT_CLAIM") return NotebookCategory::SUSPECT_CLAIM;
    if (s == "UNVERIFIED_THEORY") return NotebookCategory::UNVERIFIED_THEORY;
    if (s == "TIMELINE_EVENT") return NotebookCategory::TIMELINE_EVENT;
    if (s == "UNRESOLVED_QUESTION") return NotebookCategory::UNRESOLVED_QUESTION;
    return NotebookCategory::CONFIRMED_FACT;
}

inline std::string hotspotTypeToString(HotspotType t) {
    switch (t) {
        case HotspotType::EVIDENCE:    return "EVIDENCE";
        case HotspotType::DISTRACTION: return "DISTRACTION";
        case HotspotType::LOCKED_CLUE: return "LOCKED_CLUE";
        case HotspotType::PUZZLE_HOOK: return "PUZZLE_HOOK";
    }
    return "EVIDENCE";
}

#endif
