#include "data/stage1_case_data.h"

namespace Stage1CaseData {

void loadBriefingAndIntro(GameState& state) {
    state.introBeats = {
        {
            "11:42 PM",
            "The Faraday Wing Blackout",
            "Rain hammers the glass atrium of Ravencrest University. Across the third floor of the Faraday Wing, fluorescent tubes flicker violently and die, leaving only amber emergency strips humming in the corridor."
        },
        {
            "11:46 PM",
            "A Knock at Ethics Oversight",
            "Your phone buzzes with an urgent campus security dispatch. As Arjun Mehta, graduate fellow on the Student Ethics & Incident Review Board, you are summoned to Neuro-Signals Lab 302 before local police cordon the wing."
        },
        {
            "11:50 PM",
            "Silent Hours",
            "Inside Lab 302, Senior Research Fellow Dr. Vikram Sen lies slumped beside the fume hood. Security calls it an accidental solvent leak. Yet the emergency exhaust switch is taped down—and someone wiped the workbench dry."
        }
    };

    state.briefing.caseTitle = "Ashen Hours: Case of the Midnight Lab";
    state.briefing.campusName = "Ravencrest University — Faraday Wing";
    state.briefing.victimName = "Dr. Vikram Sen (29)";
    state.briefing.victimRole = "Senior Research Fellow, Neuro-Computing & Bio-Signals Lab";
    state.briefing.incidentContext =
        "At 11:45 PM during a localized power trip in the Faraday Wing, Dr. Vikram Sen was found unresponsive beside Fume Hood B in Lab 302. "
        "Initial responders smelled chloroform-ether solvent, yet the lab's automated exhaust interlock was manually overridden. "
        "You have been granted provisional access to document the scene and question witnesses before the formal seal.";
    state.briefing.objective =
        "Examine every corner of Neuro-Signals Lab 302, gather and compare physical/digital clues, interview Dr. Elena Vance and Kabir Rao, "
        "and separate verified facts from misleading claims in your Detective Notebook.";
    state.briefing.initialSuspects = {
        "Dr. Elena Vance — Co-Lead Researcher (Available outside Lab 302)",
        "Kabir Rao — PhD Candidate & Lab Tech (Available outside Lab 302)",
        "Prof. Arvind Nair — Department Chair (Office Wing — unlocks in Stage 2)",
        "Mira Kapoor — Archive Librarian (Old Library — unlocks in Stage 2)",
        "Rohan Das — Night Security Guard (Security Desk — unlocks in Stage 2)"
    };
    state.briefing.initialTimeline = {
        "10:15 PM — Timestamp on a café receipt found near the lab.",
        "10:30 PM — Time Dr. Elena Vance claims she left Faraday Wing.",
        "11:10 PM — Sub-panel power surge recorded on 3rd floor.",
        "11:40 PM — Campus-wide localized blackout hits Faraday Wing.",
        "11:45 PM — Dr. Vikram Sen discovered unresponsive in Lab 302."
    };
}

void loadLocations(GameState& state) {
    RoomLocation lab;
    lab.id = "lab_302";
    lab.name = "Neuro-Signals Lab 302";
    lab.subtitle = "Faraday Wing, 3rd Floor — Active Crime Scene";
    lab.description =
        "A cramped bio-electronics laboratory lit by amber emergency strips. Oscilloscopes sit beside glassware racks, "
        "and a faint bitter solvent odor lingers near Fume Hood B.";
    lab.svgAsset = "assets/rooms/lab_302.svg";
    lab.mapXPercent = 24;
    lab.mapYPercent = 34;
    lab.unlocked = true;
    lab.visited = true;

    Hotspot workbench;
    workbench.id = "hs_workbench";
    workbench.name = "Vikram's Workbench";
    workbench.xPercent = 14;
    workbench.yPercent = 54;
    workbench.widthPercent = 22;
    workbench.heightPercent = 22;
    workbench.type = HotspotType::EVIDENCE;
    workbench.hoverHint = "Inspect the victim's desk, coaster, and broken ceramic shards.";
    workbench.inspectionText =
        "Ceramic fragments lie beside a half-dried puddle of herbal chamomile tea—NOT coffee. "
        "Lifting the cork coaster reveals a small brass cabinet key taped underneath with fresh masking tape.";
    workbench.grantsEvidenceId = "ev_mug";
    workbench.setsFlag = "coaster_key_found";
    workbench.logsNotebookId = "nb_fact_mug";
    lab.hotspots.push_back(workbench);

    Hotspot fumeHood;
    fumeHood.id = "hs_fume_hood";
    fumeHood.name = "Fume Hood & Exhaust Valve";
    fumeHood.xPercent = 43;
    fumeHood.yPercent = 31;
    fumeHood.widthPercent = 20;
    fumeHood.heightPercent = 34;
    fumeHood.type = HotspotType::EVIDENCE;
    fumeHood.hoverHint = "Check the solvent vent and manual exhaust tag.";
    fumeHood.inspectionText =
        "The glass sash is propped six inches open, and the automatic blower toggle is switched to MANUAL OFF. "
        "Clipped to the housing is a yellow safety override slip signed 'E.V. — 10:55 PM'.";
    fumeHood.grantsEvidenceId = "ev_override_slip";
    fumeHood.logsNotebookId = "nb_fact_override";
    lab.hotspots.push_back(fumeHood);

    Hotspot doorReader;
    doorReader.id = "hs_door_reader";
    doorReader.name = "Smart Card Door Reader";
    doorReader.xPercent = 82;
    doorReader.yPercent = 36;
    doorReader.widthPercent = 11;
    doorReader.heightPercent = 18;
    doorReader.type = HotspotType::EVIDENCE;
    doorReader.hoverHint = "Read the offline diagnostic buffer on the RFID keypad.";
    doorReader.inspectionText =
        "Your diagnostic tester pulls the last three offline events from the reader's flash memory: "
        "Badge #02-E (Vance) EXIT 11:02 PM; Badge #04-K (Rao) ENTRY 11:12 PM; Badge #04-K EXIT 11:16 PM.";
    doorReader.grantsEvidenceId = "ev_keycard_log";
    doorReader.logsNotebookId = "nb_fact_keycard";
    lab.hotspots.push_back(doorReader);

    Hotspot trashBin;
    trashBin.id = "hs_trash_bin";
    trashBin.name = "Under-Desk Wastebasket";
    trashBin.xPercent = 31;
    trashBin.yPercent = 73;
    trashBin.widthPercent = 11;
    trashBin.heightPercent = 17;
    trashBin.type = HotspotType::EVIDENCE;
    trashBin.hoverHint = "Sift through discarded paper near the workbench.";
    trashBin.inspectionText =
        "Crumpled beneath Kimwipes sits a thermal receipt from the Night Owl Campus Café: "
        "'10:15 PM — 2x Double Espresso — Card *8821'. Was Vikram meeting someone, or did someone else drop this?";
    trashBin.grantsEvidenceId = "ev_coffee_receipt";
    trashBin.logsNotebookId = "nb_q_receipt";
    lab.hotspots.push_back(trashBin);

    Hotspot whiteboard;
    whiteboard.id = "hs_whiteboard";
    whiteboard.name = "Formula Whiteboard";
    whiteboard.xPercent = 12;
    whiteboard.yPercent = 15;
    whiteboard.widthPercent = 25;
    whiteboard.heightPercent = 25;
    whiteboard.type = HotspotType::DISTRACTION;
    whiteboard.hoverHint = "Examine equations and margin notes on the wall board.";
    whiteboard.inspectionText =
        "Dense Fourier transforms fill the board. In the bottom corner, Vikram underlined a phrase twice in red marker: "
        "'Baseline drift in Subject 07—not hardware noise. Check raw archive before Friday audit.'";
    whiteboard.logsNotebookId = "nb_q_whiteboard";
    lab.hotspots.push_back(whiteboard);

    Hotspot lockedDrawer;
    lockedDrawer.id = "hs_locked_drawer";
    lockedDrawer.name = "Locked Specimen Cabinet";
    lockedDrawer.xPercent = 66;
    lockedDrawer.yPercent = 56;
    lockedDrawer.widthPercent = 16;
    lockedDrawer.heightPercent = 24;
    lockedDrawer.type = HotspotType::LOCKED_CLUE;
    lockedDrawer.hoverHint = "A steel side cabinet secured with a small brass cam lock.";
    lockedDrawer.requiresFlag = "coaster_key_found";
    lockedDrawer.lockedMessage =
        "The brass cam lock holds firm. Look closely around Vikram's desk—there might be a spare key hidden nearby.";
    lockedDrawer.inspectionText =
        "The small brass key from beneath Vikram's coaster turns cleanly. Inside rests a torn lab notebook sheet: "
        "'If anyone touches the Mnemosyne drive before tomorrow's audit, check the Security Desk cold backup. — V.S.'";
    lockedDrawer.grantsEvidenceId = "ev_lab_notebook";
    lockedDrawer.logsNotebookId = "nb_fact_notebook";
    lab.hotspots.push_back(lockedDrawer);

    state.locations.push_back(lab);

    // Stage 2/3 campus map locations (shown on map with clear lock state)
    RoomLocation library;
    library.id = "library";
    library.name = "Old Archive Library";
    library.subtitle = "North Quad — Restricted Night Stack";
    library.description = "Rare journals, thesis archives, and Mira Kapoor's study carrel.";
    library.svgAsset = "assets/rooms/library.svg";
    library.mapXPercent = 62;
    library.mapYPercent = 24;
    library.unlocked = false;
    library.stagePreviewOnly = true;
    library.lockReason = "Locked — Night Archivist wing opens in Stage 2.";
    state.locations.push_back(library);

    RoomLocation hostel;
    hostel.id = "hostel";
    hostel.name = "Northgate Hostel (14B)";
    hostel.subtitle = "Graduate Residence — Victim's Room";
    hostel.description = "Vikram's quarters and personal workstation.";
    hostel.svgAsset = "assets/rooms/hostel.svg";
    hostel.mapXPercent = 78;
    hostel.mapYPercent = 68;
    hostel.unlocked = false;
    hostel.stagePreviewOnly = true;
    hostel.lockReason = "Locked — Dormitory warrant unlocks in Stage 2.";
    state.locations.push_back(hostel);

    RoomLocation office;
    office.id = "prof_office";
    office.name = "Prof. Nair's Office";
    office.subtitle = "Faraday Wing, 4th Floor";
    office.description = "Department Chair's private suite and locked grant files.";
    office.svgAsset = "assets/rooms/prof_office.svg";
    office.mapXPercent = 42;
    office.mapYPercent = 58;
    office.unlocked = false;
    office.stagePreviewOnly = true;
    office.lockReason = "Locked — Requires keycard escalation in Stage 2.";
    state.locations.push_back(office);

    RoomLocation security;
    security.id = "security_room";
    security.name = "Security & CCTV Desk";
    security.subtitle = "Ground Gatehouse — Monitoring Hub";
    security.description = "Campus CCTV feeds, cold backup drives, and Guard Rohan Das's logbook.";
    security.svgAsset = "assets/rooms/security_room.svg";
    security.mapXPercent = 18;
    security.mapYPercent = 74;
    security.unlocked = false;
    security.stagePreviewOnly = true;
    security.lockReason = "Locked — Gatehouse clearance opens in Stage 2.";
    state.locations.push_back(security);
}

void loadEvidence(GameState& state) {
    EvidenceItem mug;
    mug.id = "ev_mug";
    mug.name = "Shattered Ceramic Mug";
    mug.categoryLabel = "Physical";
    mug.quality = EvidenceQuality::INCOMPLETE;
    mug.shortSummary = "Broken mug with chamomile tea residue and faint almond-bitter odor.";
    mug.detailedInspection =
        "Recovered beside Vikram's workbench. Chemical strip indicates lukewarm chamomile tea mixed with a sweet-bitter sedative trace. "
        "Crucially, there is NO coffee in the mug, and a tiny brass cabinet key was taped under its cork coaster.";
    mug.foundAtLocationId = "lab_302";
    mug.comparisonInsights["ev_coffee_receipt"] =
        "CONTRADICTION SPOTTED: The café receipt lists two double espressos, yet Vikram's shattered mug held chamomile tea—and there is no second cup on his desk. Someone else brought espresso into the lab!";
    mug.comparisonNotebookLogs["ev_coffee_receipt"] = "nb_theory_espresso";
    state.evidence.push_back(mug);

    EvidenceItem overrideSlip;
    overrideSlip.id = "ev_override_slip";
    overrideSlip.name = "Fume Hood Override Tag";
    overrideSlip.categoryLabel = "Document";
    overrideSlip.quality = EvidenceQuality::KEY;
    overrideSlip.shortSummary = "Yellow maintenance tag initialed 'E.V.' at 10:55 PM.";
    overrideSlip.detailedInspection =
        "Signed 'E.V. — 10:55 PM — Blower noise interference during calibration.' "
        "By switching the exhaust fan to MANUAL OFF, solvent fumes could accumulate rapidly inside the sealed room.";
    overrideSlip.foundAtLocationId = "lab_302";
    overrideSlip.comparisonInsights["ev_keycard_log"] =
        "TIMELINE MATCH: The override slip is signed 'E.V.' at 10:55 PM, and the door log shows Badge #02-E (Elena Vance) exiting at 11:02 PM—proving she was inside Lab 302 at least 32 minutes after her claimed 10:30 PM departure.";
    overrideSlip.comparisonNotebookLogs["ev_keycard_log"] = "nb_fact_elena_timeline";
    state.evidence.push_back(overrideSlip);

    EvidenceItem keycardLog;
    keycardLog.id = "ev_keycard_log";
    keycardLog.name = "Door Reader Offline Buffer";
    keycardLog.categoryLabel = "Digital";
    keycardLog.quality = EvidenceQuality::CORROBORATING;
    keycardLog.shortSummary = "RFID swipe timestamps for Badges #02-E and #04-K.";
    keycardLog.detailedInspection =
        "Raw flash dump from Lab 302's door controller:\n"
        "- 11:02 PM: Badge #02-E (Dr. Elena Vance) — EXIT\n"
        "- 11:12 PM: Badge #04-K (Kabir Rao) — ENTRY\n"
        "- 11:16 PM: Badge #04-K (Kabir Rao) — EXIT";
    keycardLog.foundAtLocationId = "lab_302";
    keycardLog.comparisonInsights["ev_override_slip"] =
        "TIMELINE MATCH: Badge #02-E's 11:02 PM exit aligns cleanly with the 10:55 PM 'E.V.' fume hood override tag, refuting a 10:30 PM exit.";
    keycardLog.comparisonNotebookLogs["ev_override_slip"] = "nb_fact_elena_timeline";
    keycardLog.comparisonInsights["ev_lab_notebook"] =
        "MOTIVE LINK: Kabir's unlogged 11:12–11:16 PM visit occurred shortly before the blackout, right around the time Vikram warned about someone touching the Mnemosyne drive.";
    keycardLog.comparisonNotebookLogs["ev_lab_notebook"] = "nb_theory_drive";
    state.evidence.push_back(keycardLog);

    EvidenceItem receipt;
    receipt.id = "ev_coffee_receipt";
    receipt.name = "Night Owl Café Receipt";
    receipt.categoryLabel = "Document";
    receipt.quality = EvidenceQuality::MISLEADING;
    receipt.shortSummary = "10:15 PM receipt for 2x Double Espresso (Card *8821).";
    receipt.detailedInspection =
        "Found crumpled in the lab wastebasket. At first glance it implies Vikram bought coffee for a late visitor. "
        "However, the card ending *8821 does not match Vikram's faculty ID—and the mug on his desk held chamomile tea.";
    receipt.foundAtLocationId = "lab_302";
    receipt.comparisonInsights["ev_mug"] =
        "CONTRADICTION SPOTTED: Vikram drank chamomile tea, not espresso. The café receipt points to another person who entered Lab 302 carrying two espressos.";
    receipt.comparisonNotebookLogs["ev_mug"] = "nb_theory_espresso";
    state.evidence.push_back(receipt);

    EvidenceItem notebookPage;
    notebookPage.id = "ev_lab_notebook";
    notebookPage.name = "Torn Lab Notebook Sheet";
    notebookPage.categoryLabel = "Document";
    notebookPage.quality = EvidenceQuality::KEY;
    notebookPage.shortSummary = "Vikram's warning about the Mnemosyne drive and Security cold backup.";
    notebookPage.detailedInspection =
        "Locked inside the side specimen cabinet. Vikram's sharp handwriting reads:\n"
        "'If anyone touches the Mnemosyne drive before tomorrow's ethics audit, pull the cold backup at the Security Desk. Don't trust the wing server. — V.S.'";
    notebookPage.foundAtLocationId = "lab_302";
    notebookPage.comparisonInsights["ev_keycard_log"] =
        "MOTIVE LINK: Kabir swiped into Lab 302 at 11:12 PM and left four minutes later—long enough to copy or remove a drive.";
    notebookPage.comparisonNotebookLogs["ev_keycard_log"] = "nb_theory_drive";
    state.evidence.push_back(notebookPage);
}

void loadSuspects(GameState& state) {
    // 1. Dr. Elena Vance
    SuspectProfile elena;
    elena.id = "elena";
    elena.name = "Dr. Elena Vance";
    elena.role = "Co-Lead Researcher, Project Mnemosyne";
    elena.relationToVictim = "Research partner; co-authored the upcoming signal-decoding paper.";
    elena.bio =
        "Sharp, immaculate, and fiercely protective of Project Mnemosyne's publication deadline. "
        "Waiting in the Faraday third-floor lounge under security instruction.";
    elena.portraitAsset = "assets/portraits/elena.svg";
    elena.available = true;
    elena.currentLocationId = "lab_302";
    elena.trustLevel = 55;
    elena.rootNodeId = "elena_root";

    {
        DialogueNode root;
        root.id = "elena_root";
        root.speakerName = "Dr. Elena Vance";
        root.emotion = "Composed";
        root.text =
            "I still can't process this, Arjun. Vikram pushed himself past exhaustion every night this week, "
            "but he was careless around solvents when he got tunnel vision. What do you need from me?";
        root.choices = {
            {"elena_c_time", "Walk me through your evening. When did you leave Lab 302?", "elena_alibi", "", "", "", true},
            {"elena_c_project", "Were you and Vikram arguing about Project Mnemosyne?", "elena_project", "", "", "", true},
            {"elena_c_override", "[Show Override Tag] Why is 'E.V. — 10:55 PM' signed on the fume hood?", "elena_override", "ev_override_slip", "", "", true},
            {"elena_c_badge", "[Show Keycard Buffer] Your badge logged an exit at 11:02 PM, not 10:30.", "elena_badge", "ev_keycard_log", "", "", true}
        };
        elena.nodes[root.id] = root;
    }
    {
        DialogueNode alibi;
        alibi.id = "elena_alibi";
        alibi.speakerName = "Dr. Elena Vance";
        alibi.emotion = "Measured";
        alibi.text =
            "I finished calibrating the EEG rig around 10:25 PM and walked out at 10:30 PM sharp. "
            "Vikram was still at his desk drinking something warm. I headed straight to faculty quarters.";
        alibi.logsNotebookIds = {"nb_claim_elena_1030"};
        alibi.choices = {
            {"elena_back_1", "Let me ask something else.", "elena_root", "", "", "", false}
        };
        elena.nodes[alibi.id] = alibi;
    }
    {
        DialogueNode project;
        project.id = "elena_project";
        project.speakerName = "Dr. Elena Vance";
        project.emotion = "Guarded";
        project.text =
            "We disagreed, yes—nothing unusual for co-leads. Vikram wanted to delay our grant paper over minor 'baseline drift' in Subject 07. "
            "I told him Prof. Nair would never approve postponing Friday's submission.";
        project.logsNotebookIds = {"nb_claim_elena_paper"};
        project.choices = {
            {"elena_back_2", "Return to questions.", "elena_root", "", "", "", false}
        };
        elena.nodes[project.id] = project;
    }
    {
        DialogueNode overrideNode;
        overrideNode.id = "elena_override";
        overrideNode.speakerName = "Dr. Elena Vance";
        overrideNode.emotion = "Tight-lipped";
        overrideNode.text =
            "...Alright, I stepped back inside briefly to silence the exhaust rattle before leaving! "
            "The blower was ruining our baseline recording. I forgot to flip it back on, that's all—Vikram was completely fine when I left!";
        overrideNode.setsFlag = "elena_admitted_override";
        overrideNode.logsNotebookIds = {"nb_fact_elena_override_admit"};
        overrideNode.choices = {
            {"elena_back_3", "I see. Let's continue.", "elena_root", "", "", "", false}
        };
        elena.nodes[overrideNode.id] = overrideNode;
    }
    {
        DialogueNode badgeNode;
        badgeNode.id = "elena_badge";
        badgeNode.speakerName = "Dr. Elena Vance";
        badgeNode.emotion = "Defensive";
        badgeNode.text =
            "Those RFID controllers drift out of sync whenever the building grid flickers! "
            "Check with Security if you want—and while you're at it, ask Kabir why he was lurking near the stairwell past eleven.";
        badgeNode.logsNotebookIds = {"nb_claim_elena_clockdrift", "nb_q_elena_kabir"};
        badgeNode.choices = {
            {"elena_back_4", "We'll verify that in Stage 2. Back to questions.", "elena_root", "", "", "", false}
        };
        elena.nodes[badgeNode.id] = badgeNode;
    }
    state.suspects.push_back(elena);

    // 2. Kabir Rao
    SuspectProfile kabir;
    kabir.id = "kabir";
    kabir.name = "Kabir Rao";
    kabir.role = "PhD Candidate & Lab Technician";
    kabir.relationToVictim = "Junior lab assistant supervised by Vikram and Prof. Nair.";
    kabir.bio =
        "Visibly tense, clutching a folded nylon jacket. Handles hardware maintenance and late-night backups for Lab 302.";
    kabir.portraitAsset = "assets/portraits/kabir.svg";
    kabir.available = true;
    kabir.currentLocationId = "lab_302";
    kabir.trustLevel = 40;
    kabir.rootNodeId = "kabir_root";

    {
        DialogueNode root;
        root.id = "kabir_root";
        root.speakerName = "Kabir Rao";
        root.emotion = "Nervous";
        root.text =
            "Look, Arjun, I barely even came up to the third floor tonight. Everyone's staring at me like I touched the gas valve. "
            "What do you want to ask?";
        root.choices = {
            {"kabir_c_where", "Where were you between 10:30 PM and the blackout?", "kabir_alibi", "", "", "", true},
            {"kabir_c_badge", "[Show Keycard Buffer] Badge #04-K entered Lab 302 at 11:12 PM.", "kabir_badge", "ev_keycard_log", "", "", true},
            {"kabir_c_receipt", "[Show Café Receipt] Explain this 10:15 PM receipt for two espressos.", "kabir_receipt", "ev_coffee_receipt", "", "", true},
            {"kabir_c_notebook", "[Show Notebook Sheet] Vikram wrote a warning about the Mnemosyne drive.", "kabir_drive", "ev_lab_notebook", "", "", true}
        };
        kabir.nodes[root.id] = root;
    }
    {
        DialogueNode alibi;
        alibi.id = "kabir_alibi";
        alibi.speakerName = "Kabir Rao";
        alibi.emotion = "Evasive";
        alibi.text =
            "I dropped a power brick at the ground reception around 9:30 PM and went straight back toward Northgate Hostel. "
            "I didn't set foot inside Lab 302 tonight—swear it.";
        alibi.logsNotebookIds = {"nb_claim_kabir_noentry"};
        alibi.choices = {
            {"kabir_back_1", "Ask another question.", "kabir_root", "", "", "", false}
        };
        kabir.nodes[alibi.id] = alibi;
    }
    {
        DialogueNode badge;
        badge.id = "kabir_badge";
        badge.speakerName = "Kabir Rao";
        badge.emotion = "Rattled";
        badge.text =
            "Okay, fine—stop looking at me like that! I did run in at 11:12 PM, for four minutes! "
            "The emergency lights were flickering, Vikram was slumped sideways in his chair, and I panicked! I grabbed my portable drive and bolted!";
        badge.setsFlag = "kabir_admitted_entry";
        badge.logsNotebookIds = {"nb_fact_kabir_entry", "nb_q_kabir_fled"};
        badge.choices = {
            {"kabir_badge_follow", "You saw him slumped in his chair and didn't call Security?!", "kabir_panicked", "", "", "", true},
            {"kabir_back_2", "Return to questions.", "kabir_root", "", "", "", false}
        };
        kabir.nodes[badge.id] = badge;
    }
    {
        DialogueNode panicked;
        panicked.id = "kabir_panicked";
        panicked.speakerName = "Kabir Rao";
        panicked.emotion = "Shaken";
        panicked.text =
            "My thesis funding hangs by a thread, Arjun! Prof. Nair told me earlier that if I missed transferring the raw drive before midnight, I'd be dropped from the lab! "
            "I thought Vikram had just passed out from exhaustion—I didn't smell solvent until the door closed behind me!";
        panicked.logsNotebookIds = {"nb_claim_kabir_nair_order"};
        panicked.choices = {
            {"kabir_back_2b", "Hold that thought. Back to questions.", "kabir_root", "", "", "", false}
        };
        kabir.nodes[panicked.id] = panicked;
    }
    {
        DialogueNode receiptNode;
        receiptNode.id = "kabir_receipt";
        receiptNode.speakerName = "Kabir Rao";
        receiptNode.emotion = "Defensive";
        receiptNode.text =
            "Yeah, that's my card! I brought two espressos up at 10:20 PM—one for me and one for Elena, since she was still working at the fume hood. "
            "Wait... why are you staring at me? She asked me to bring it!";
        receiptNode.logsNotebookIds = {"nb_claim_kabir_espresso"};
        receiptNode.choices = {
            {"kabir_back_3", "Back to questions.", "kabir_root", "", "", "", false}
        };
        kabir.nodes[receiptNode.id] = receiptNode;
    }
    {
        DialogueNode driveNode;
        driveNode.id = "kabir_drive";
        driveNode.speakerName = "Kabir Rao";
        driveNode.emotion = "Anxious";
        driveNode.text =
            "Cold backup at the Security Desk? I didn't know Vikram sent anything down there! "
            "If he backed up Subject 07's raw waveforms before the blackout, Prof. Nair is going to lose his mind...";
        driveNode.logsNotebookIds = {"nb_q_subject07"};
        driveNode.choices = {
            {"kabir_back_4", "Back to questions.", "kabir_root", "", "", "", false}
        };
        kabir.nodes[driveNode.id] = driveNode;
    }
    state.suspects.push_back(kabir);

    // Stage 2 preview suspects (visible on Suspect Roster with location status)
    SuspectProfile nair;
    nair.id = "prof_nair";
    nair.name = "Prof. Arvind Nair";
    nair.role = "Department Chair & Lab Director";
    nair.relationToVictim = "Vikram's faculty advisor and grant principal investigator.";
    nair.bio = "Controls Project Mnemosyne's funding and tomorrow's ethics audit schedule.";
    nair.portraitAsset = "assets/portraits/prof_nair.svg";
    nair.available = false;
    nair.currentLocationId = "prof_office";
    nair.unavailableReason = "Locked in 4th Floor Office Wing (Available in Stage 2).";
    state.suspects.push_back(nair);

    SuspectProfile mira;
    mira.id = "mira";
    mira.name = "Mira Kapoor";
    mira.role = "Archive Librarian";
    mira.relationToVictim = "Close confidante; assisted Vikram with historical lab logs.";
    mira.bio = "Night-shift archivist in the Old Library who reportedly spoke with Vikram earlier.";
    mira.portraitAsset = "assets/portraits/mira.svg";
    mira.available = false;
    mira.currentLocationId = "library";
    mira.unavailableReason = "Inside Old Archive Library (Available in Stage 2).";
    state.suspects.push_back(mira);

    SuspectProfile das;
    das.id = "officer_das";
    das.name = "Rohan Das";
    das.role = "Night Security Guard";
    das.relationToVictim = "Patrols Faraday Wing and manages CCTV & keycard logs.";
    das.bio = "Stationed at the Ground Gatehouse Security Desk.";
    das.portraitAsset = "assets/portraits/officer_das.svg";
    das.available = false;
    das.currentLocationId = "security_room";
    das.unavailableReason = "On duty at Security & CCTV Desk (Available in Stage 2).";
    state.suspects.push_back(das);
}

void loadNotebookEntries(GameState& state) {
    auto add = [&](const std::string& id,
                   NotebookCategory cat,
                   const std::string& title,
                   const std::string& detail,
                   const std::string& source,
                   bool unlocked) {
        NotebookEntry e;
        e.id = id;
        e.category = cat;
        e.title = title;
        e.detail = detail;
        e.source = source;
        e.unlocked = unlocked;
        state.notebookEntries.push_back(e);
    };

    // Initial timeline entries (unlocked at start)
    add("nb_tl_blackout", NotebookCategory::TIMELINE_EVENT,
        "11:40 PM — Faraday Wing Blackout",
        "Power tripped across the third floor five minutes before Vikram was found.",
        "Security Dispatch", true);
    add("nb_tl_found", NotebookCategory::TIMELINE_EVENT,
        "11:45 PM — Victim Discovered",
        "Dr. Vikram Sen found unresponsive beside Fume Hood B in Lab 302.",
        "Case Briefing", true);

    // Facts unlocked by exploration / comparison / dialogue
    add("nb_fact_mug", NotebookCategory::CONFIRMED_FACT,
        "Vikram Drank Chamomile Tea",
        "The shattered mug held herbal tea with sedative residue—not coffee. A brass cabinet key was taped beneath its coaster.",
        "Lab 302 — Workbench", false);
    add("nb_fact_override", NotebookCategory::CONFIRMED_FACT,
        "Exhaust Fan Overridden at 10:55 PM",
        "Fume Hood B's exhaust toggle was switched to MANUAL OFF with a yellow tag signed 'E.V. — 10:55 PM'.",
        "Lab 302 — Fume Hood", false);
    add("nb_fact_keycard", NotebookCategory::CONFIRMED_FACT,
        "RFID Door Buffer Recovered",
        "Door log records Badge #02-E (Elena) exiting at 11:02 PM, and Badge #04-K (Kabir) entering 11:12 PM & exiting 11:16 PM.",
        "Lab 302 — Card Reader", false);
    add("nb_fact_notebook", NotebookCategory::CONFIRMED_FACT,
        "Vikram Hid a Security Cold Backup",
        "Torn notebook page warns: if anyone tampers with the Mnemosyne drive, check the Security Desk cold backup.",
        "Lab 302 — Specimen Cabinet", false);
    add("nb_fact_elena_timeline", NotebookCategory::CONFIRMED_FACT,
        "Elena Stayed Past 10:30 PM",
        "Comparing the 10:55 PM 'E.V.' override slip with Badge #02-E's 11:02 PM exit proves Elena was in Lab 302 after 10:30 PM.",
        "Evidence Comparison", false);
    add("nb_fact_elena_override_admit", NotebookCategory::CONFIRMED_FACT,
        "Elena Admitted Switching Off Exhaust",
        "Under pressure, Elena admitted she re-entered and disabled the fume hood blower at 10:55 PM.",
        "Interview — Dr. Elena Vance", false);
    add("nb_fact_kabir_entry", NotebookCategory::CONFIRMED_FACT,
        "Kabir Entered Lab 302 at 11:12 PM",
        "Confronted with his badge log, Kabir admitted entering at 11:12 PM and seeing Vikram already slumped in his chair.",
        "Interview — Kabir Rao", false);

    // Suspect Claims (explicitly separated from Confirmed Facts)
    add("nb_claim_elena_1030", NotebookCategory::SUSPECT_CLAIM,
        "Elena: 'Left at 10:30 PM sharp'",
        "Dr. Elena Vance claims she finished calibrating at 10:25 PM and departed at 10:30 PM.",
        "Interview — Dr. Elena Vance", false);
    add("nb_claim_elena_paper", NotebookCategory::SUSPECT_CLAIM,
        "Elena: Dispute Over Friday Grant Paper",
        "Elena claims Vikram wanted to delay publication over 'Subject 07' baseline drift, risking Prof. Nair's approval.",
        "Interview — Dr. Elena Vance", false);
    add("nb_claim_elena_clockdrift", NotebookCategory::SUSPECT_CLAIM,
        "Elena: 'Door Clock Drifted'",
        "Elena blames the 11:02 PM badge swipe on RFID controller clock drift during grid instability.",
        "Interview — Dr. Elena Vance", false);
    add("nb_claim_kabir_noentry", NotebookCategory::SUSPECT_CLAIM,
        "Kabir: 'Never Entered Lab 302'",
        "Kabir initially claimed he dropped a charger at 9:30 PM and never stepped into Lab 302.",
        "Interview — Kabir Rao", false);
    add("nb_claim_kabir_nair_order", NotebookCategory::SUSPECT_CLAIM,
        "Kabir: 'Prof. Nair Ordered Drive Transfer'",
        "Kabir claims Prof. Nair threatened his funding unless he retrieved the raw drive before midnight.",
        "Interview — Kabir Rao", false);
    add("nb_claim_kabir_espresso", NotebookCategory::SUSPECT_CLAIM,
        "Kabir: 'Brought Espressos for Elena'",
        "Kabir claims he bought two espressos at 10:15 PM because Elena asked him to bring one up.",
        "Interview — Kabir Rao", false);

    // Unverified Theories
    add("nb_theory_espresso", NotebookCategory::UNVERIFIED_THEORY,
        "Two Espressos vs. One Tea Mug",
        "If Vikram only drank chamomile tea, someone else was drinking espresso inside Lab 302 after 10:15 PM.",
        "Evidence Comparison", false);
    add("nb_theory_drive", NotebookCategory::UNVERIFIED_THEORY,
        "Cover-Up Over the Mnemosyne Drive",
        "Kabir's 11:12 PM raid coincides with Vikram's warning about someone tampering with Project Mnemosyne data.",
        "Evidence Comparison", false);

    // Unresolved Questions
    add("nb_q_receipt", NotebookCategory::UNRESOLVED_QUESTION,
        "Who Paid With Card *8821?",
        "A 10:15 PM Night Owl Café receipt for two espressos was discarded in Lab 302's wastebasket.",
        "Lab 302 — Wastebasket", false);
    add("nb_q_whiteboard", NotebookCategory::UNRESOLVED_QUESTION,
        "What Is 'Subject 07' Baseline Drift?",
        "Vikram circled a warning on the whiteboard about anomalous data in Subject 07 before Friday's audit.",
        "Lab 302 — Whiteboard", false);
    add("nb_q_elena_kabir", NotebookCategory::UNRESOLVED_QUESTION,
        "Did Elena & Kabir Cross Paths?",
        "Elena tells you to ask why Kabir was near the stairwell past 11:00 PM.",
        "Interview — Dr. Elena Vance", false);
    add("nb_q_kabir_fled", NotebookCategory::UNRESOLVED_QUESTION,
        "Was Vikram Already Dead at 11:12 PM?",
        "Kabir says Vikram was slumped over when he entered at 11:12 PM—or is Kabir hiding what happened during those four minutes?",
        "Interview — Kabir Rao", false);
    add("nb_q_subject07", NotebookCategory::UNRESOLVED_QUESTION,
        "Where Is the Security Desk Cold Backup?",
        "Vikram hid a backup of Subject 07 at the Security Desk—a prime target for Stage 2.",
        "Interview — Kabir Rao", false);
}

} // namespace Stage1CaseData
