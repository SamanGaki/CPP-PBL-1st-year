#ifndef ASHEN_LOCATION_H
#define ASHEN_LOCATION_H

#include "models/enums.h"
#include <string>
#include <vector>

struct Hotspot {
    std::string id;
    std::string name;
    int xPercent = 10;
    int yPercent = 10;
    int widthPercent = 14;
    int heightPercent = 14;
    HotspotType type = HotspotType::EVIDENCE;

    std::string hoverHint;
    std::string inspectionText;
    std::string grantsEvidenceId;
    std::string requiresFlag;
    std::string requiresEvidenceId;
    std::string lockedMessage;
    std::string setsFlag;
    std::string logsNotebookId;
    int availableAfterMinutes = 0; // 0 = always available; >0 = time-sensitive clue

    bool inspected = false;
};

struct RoomLocation {
    std::string id;
    std::string name;
    std::string subtitle;
    std::string description;
    std::string svgAsset;

    // Campus map position (%)
    int mapXPercent = 20;
    int mapYPercent = 20;

    bool unlocked = false;
    bool stagePreviewOnly = false;
    std::string lockReason;
    std::string requiresFlag;
    std::string requiresEvidenceId;
    int unlockAfterMinutes = 0; // 0 = no clock unlock; >0 = unlocks at/after this campus time
    bool visited = false;
    bool completionRewarded = false;

    std::vector<Hotspot> hotspots;
};

#endif
