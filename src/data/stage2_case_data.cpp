#include "data/stage2_case_data.h"
#include "systems/clock_manager.h"

namespace Stage2CaseData {

namespace {

RoomLocation* findLocMut(GameState& state, const std::string& id) {
    for (auto& loc : state.locations) {
        if (loc.id == id) return &loc;
    }
    return nullptr;
}

SuspectProfile* findSuspectMut(GameState& state, const std::string& id) {
    for (auto& s : state.suspects) {
        if (s.id == id) return &s;
    }
    return nullptr;
}

void addNotebook(GameState& state,
                 const std::string& id,
                 NotebookCategory cat,
                 const std::string& title,
                 const std::string& detail,
                 const std::string& source,
                 bool unlocked = false) {
    NotebookEntry e;
    e.id = id;
    e.category = cat;
    e.title = title;
    e.detail = detail;
    e.source = source;
    e.unlocked = unlocked;
    state.notebookEntries.push_back(e);
}

void addEvidence(GameState& state,
                 const std::string& id,
                 const std::string& name,
                 const std::string& catLabel,
                 EvidenceQuality quality,
                 const std::string& summary,
                 const std::string& detail,
                 const std::string& locId) {
    EvidenceItem ev;
    ev.id = id;
    ev.name = name;
    ev.categoryLabel = catLabel;
    ev.quality = quality;
    ev.shortSummary = summary;
    ev.detailedInspection = detail;
    ev.foundAtLocationId = locId;
    state.evidence.push_back(ev);
}

void addStatement(GameState& state,
                  const std::string& id,
                  const std::string& suspectId,
                  const std::string& suspectName,
                  const std::string& quote,
                  const std::string& contextNote,
                  bool recorded = false) {
    RecordedStatement st;
    st.id = id;
    st.suspectId = suspectId;
    st.suspectName = suspectName;
    st.quote = quote;
    st.contextNote = contextNote;
    st.recorded = recorded;
    state.recordedStatements.push_back(st);
}

void addConfrontation(GameState& state,
                      const std::string& id,
                      const std::string& targetSuspectId,
                      const std::string& statementId,
                      const std::string& evidenceId,
                      const std::string& outcome,
                      const std::string& reactionText,
                      const std::string& newEmotion = "",
                      const std::string& setsFlag = "",
                      const std::string& grantsEvidenceId = "",
                      const std::string& logsNotebookId = "",
                      const std::string& unlocksLocationId = "") {
    ConfrontationRule r;
    r.id = id;
    r.targetSuspectId = targetSuspectId;
    r.statementId = statementId;
    r.evidenceId = evidenceId;
    r.outcome = outcome;
    r.reactionText = reactionText;
    r.newEmotion = newEmotion;
    r.setsFlag = setsFlag;
    r.grantsEvidenceId = grantsEvidenceId;
    r.logsNotebookId = logsNotebookId;
    r.unlocksLocationId = unlocksLocationId;
    state.confrontationRules.push_back(r);
}

} // namespace

void loadStage2Extensions(GameState& state) {
    state.stageVersion = 2;
    state.campusTimeMinutes = 23 * 60 + 45; // 11:45 PM start

    // -------------------------------------------------------------------------
    // 1. Update Lab 302 with a time-sensitive hotspot & hook Stage 1 statements
    // -------------------------------------------------------------------------
    if (RoomLocation* lab = findLocMut(state, "lab_302")) {
        Hotspot printer;
        printer.id = "hs_lab_printer";
        printer.name = "Networked Lab Printer Tray";
        printer.xPercent = 40;
        printer.yPercent = 72;
        printer.widthPercent = 16;
        printer.heightPercent = 16;
        printer.type = HotspotType::EVIDENCE;
        printer.availableAfterMinutes = 23 * 60 + 53; // 11:53 PM
        printer.hoverHint = "Check the queued spooler printout that just finished ejecting.";
        printer.inspectionText =
            "A freshly spooled memo from the Ethics Board confirms tomorrow's 9:00 AM audit of Project Mnemosyne "
            "and cites 'anonymous data-integrity concerns raised by V. Sen'.";
        printer.grantsEvidenceId = "ev_audit_memo";
        printer.logsNotebookId = "nb_fact_audit_memo";
        lab->hotspots.push_back(printer);
    }

    if (SuspectProfile* elena = findSuspectMut(state, "elena")) {
        if (elena->nodes.count("elena_alibi")) {
            elena->nodes["elena_alibi"].recordsStatementId = "stmt_elena_1030";
        }
        if (elena->nodes.count("elena_badge")) {
            elena->nodes["elena_badge"].recordsStatementId = "stmt_elena_drift";
        }
        elena->unavailableAfterMinutes = 24 * 60 + 45; // 12:45 AM
        elena->lateUnavailableReason = "Escorted to Dean's Inquiry Room after 12:45 AM.";
    }

    if (SuspectProfile* kabir = findSuspectMut(state, "kabir")) {
        if (kabir->nodes.count("kabir_alibi")) {
            kabir->nodes["kabir_alibi"].recordsStatementId = "stmt_kabir_noentry";
        }
        if (kabir->nodes.count("kabir_receipt")) {
            kabir->nodes["kabir_receipt"].recordsStatementId = "stmt_kabir_espresso";
        }
        kabir->moveAfterMinutes = 24 * 60 + 5; // 12:05 AM moves to Northgate Hostel
        kabir->moveToLocationId = "hostel";
    }

    // -------------------------------------------------------------------------
    // 2. Configure and populate the 4 additional campus locations
    // -------------------------------------------------------------------------
    if (RoomLocation* sec = findLocMut(state, "security_room")) {
        sec->stagePreviewOnly = false;
        sec->unlocked = false;
        sec->requiresEvidenceId = "ev_keycard_log";
        sec->unlockAfterMinutes = 23 * 60 + 55; // 11:55 PM
        sec->lockReason = "Locked — Inspect Lab 302's Smart Card Reader or wait until 11:55 PM.";
        sec->description =
            "Cramped gatehouse console humming with CRT monitors, breaker relays, and a steel cold-backup safe.";

        Hotspot cctv;
        cctv.id = "hs_cctv_console";
        cctv.name = "Corridor Camera 3B Console";
        cctv.xPercent = 12;
        cctv.yPercent = 24;
        cctv.widthPercent = 28;
        cctv.heightPercent = 26;
        cctv.type = HotspotType::EVIDENCE;
        cctv.hoverHint = "Scrub Corridor Camera 3B footage prior to the 11:40 PM blackout.";
        cctv.inspectionText =
            "Playback freezes on a chilling frame at 11:22 PM: a figure in a dark raincoat carrying a metallic Pelican case "
            "steps toward Lab 302 right before Camera 3B drops offline for exactly 4 minutes.";
        cctv.grantsEvidenceId = "ev_cctv_still";
        cctv.logsNotebookId = "nb_fact_cctv_gap";
        sec->hotspots.push_back(cctv);

        Hotspot coldSafe;
        coldSafe.id = "hs_cold_backup_locker";
        coldSafe.name = "Cold Backup Vault";
        coldSafe.xPercent = 68;
        coldSafe.yPercent = 36;
        coldSafe.widthPercent = 20;
        coldSafe.heightPercent = 32;
        coldSafe.type = HotspotType::LOCKED_CLUE;
        coldSafe.requiresEvidenceId = "ev_lab_notebook";
        coldSafe.lockedMessage = "Sealed under researcher escrow—you need Vikram's written authorization clue from Lab 302.";
        coldSafe.hoverHint = "Retrieve the Mnemosyne cold-storage drive Vikram mentioned.";
        coldSafe.inspectionText =
            "Inside the escrow sleeve sits an encrypted SSD labeled 'MNEMOSYNE_RAW_S07'. Quick checksum verification "
            "shows the published Lab 302 dataset was artificially smoothed to hide severe signal anomalies.";
        coldSafe.grantsEvidenceId = "ev_cold_drive";
        coldSafe.logsNotebookId = "nb_fact_cold_drive";
        sec->hotspots.push_back(coldSafe);

        Hotspot logbook;
        logbook.id = "hs_guard_logbook";
        logbook.name = "Gatehouse Visitor Ledger";
        logbook.xPercent = 43;
        logbook.yPercent = 56;
        logbook.widthPercent = 20;
        logbook.heightPercent = 20;
        logbook.type = HotspotType::EVIDENCE;
        logbook.hoverHint = "Inspect tonight's handwritten faculty sign-in ledger.";
        logbook.inspectionText =
            "Line 14 reads: '10:05 PM — Prof. Arvind Nair — Faraday Wing'. The Sign-Out column beside his name is blank.";
        logbook.grantsEvidenceId = "ev_guard_log";
        logbook.logsNotebookId = "nb_fact_nair_signin";
        sec->hotspots.push_back(logbook);

        Hotspot breaker;
        breaker.id = "hs_blackout_breaker";
        breaker.name = "Sub-Panel Breaker 3B";
        breaker.xPercent = 14;
        breaker.yPercent = 60;
        breaker.widthPercent = 16;
        breaker.heightPercent = 24;
        breaker.type = HotspotType::DISTRACTION;
        breaker.hoverHint = "Check whether the 11:40 PM blackout was an electrical fault.";
        breaker.inspectionText =
            "Fresh metal gouges mar the latch of Breaker 3B. Someone pried the trip bar down manually—this blackout was staged.";
        breaker.logsNotebookId = "nb_fact_staged_blackout";
        sec->hotspots.push_back(breaker);
    }

    if (RoomLocation* lib = findLocMut(state, "library")) {
        lib->stagePreviewOnly = false;
        lib->unlocked = false;
        lib->requiresEvidenceId = "ev_lab_notebook";
        lib->unlockAfterMinutes = 24 * 60; // 12:00 AM
        lib->lockReason = "Locked — Unlocks after inspecting Lab 302's cabinet or at 12:00 AM.";
        lib->description =
            "Dimly lit oak reading stacks where Mira Kapoor catalogues restricted research archives late into the night.";

        Hotspot carrel;
        carrel.id = "hs_mira_carrel";
        carrel.name = "Archivist Checkout Desk";
        carrel.xPercent = 16;
        carrel.yPercent = 48;
        carrel.widthPercent = 24;
        carrel.heightPercent = 24;
        carrel.type = HotspotType::EVIDENCE;
        carrel.hoverHint = "Examine tonight's restricted binder checkout slip.";
        carrel.inspectionText =
            "Vikram checked out Subject 07's clinical baseline binders at 8:00 PM and wrote 'COMPARING COHORT IDs' in the margin.";
        carrel.grantsEvidenceId = "ev_archive_slip";
        carrel.logsNotebookId = "nb_q_cohort_ids";
        lib->hotspots.push_back(carrel);

        Hotspot cart;
        cart.id = "hs_return_cart";
        cart.name = "Book Return Cart";
        cart.xPercent = 48;
        cart.yPercent = 54;
        cart.widthPercent = 18;
        cart.heightPercent = 24;
        cart.type = HotspotType::EVIDENCE;
        cart.hoverHint = "Inspect a torn pharmaceutical label wedged between archive folders.";
        cart.inspectionText =
            "A smeared, incomplete vial label fragment reads 'CHLORAL-SOL... 50mg/mL', missing both batch code and recipient.";
        cart.grantsEvidenceId = "ev_sedative_vial_photo";
        lib->hotspots.push_back(cart);

        Hotspot micro;
        micro.id = "hs_microfilm_desk";
        micro.name = "Microfilm Terminal";
        micro.xPercent = 66;
        micro.yPercent = 22;
        micro.widthPercent = 20;
        micro.heightPercent = 22;
        micro.type = HotspotType::DISTRACTION;
        micro.hoverHint = "Skim Vikram's earlier peer-reviewed publications.";
        micro.inspectionText =
            "Vikram's prior papers show obsessive rigor—he would never tolerate uncalibrated drift unless someone forced his hand.";
        lib->hotspots.push_back(micro);

        Hotspot dropoff;
        dropoff.id = "hs_midnight_dropoff";
        dropoff.name = "Midnight Night-Drop Slot";
        dropoff.xPercent = 76;
        dropoff.yPercent = 56;
        dropoff.widthPercent = 15;
        dropoff.heightPercent = 22;
        dropoff.type = HotspotType::EVIDENCE;
        dropoff.availableAfterMinutes = 24 * 60 + 5; // 12:05 AM
        dropoff.hoverHint = "Check the envelope slipped through the night-drop after midnight.";
        dropoff.inspectionText =
            "An unsigned typed slip dropped after midnight reads: 'If Vikram doesn't show by 12:00, burn the Subject 07 appendix.'";
        dropoff.grantsEvidenceId = "ev_mira_message";
        dropoff.logsNotebookId = "nb_theory_mira_drop";
        lib->hotspots.push_back(dropoff);
    }

    if (RoomLocation* hostel = findLocMut(state, "hostel")) {
        hostel->stagePreviewOnly = false;
        hostel->unlocked = false;
        hostel->requiresFlag = "kabir_admitted_entry";
        hostel->unlockAfterMinutes = 23 * 60 + 58; // 11:58 PM
        hostel->lockReason = "Locked — Confront Kabir about his badge log or wait until 11:58 PM.";
        hostel->description =
            "Vikram's cramped graduate dorm room smelling faintly of damp wool and dried chamomile.";

        Hotspot bag;
        bag.id = "hs_kabir_bag";
        bag.name = "Hallway Nylon Duffel";
        bag.xPercent = 14;
        bag.yPercent = 58;
        bag.widthPercent = 20;
        bag.heightPercent = 24;
        bag.type = HotspotType::EVIDENCE;
        bag.hoverHint = "Inspect the portable SSD left beside the radiator.";
        bag.inspectionText =
            "Kabir's grabbed portable drive contains the *smoothed* public dataset—meaning someone swapped drive labels before 11:12 PM!";
        bag.grantsEvidenceId = "ev_portable_drive";
        hostel->hotspots.push_back(bag);

        Hotspot diary;
        diary.id = "hs_vikram_diary";
        diary.name = "Desk Draft Printout";
        diary.xPercent = 46;
        diary.yPercent = 48;
        diary.widthPercent = 22;
        diary.heightPercent = 22;
        diary.type = HotspotType::EVIDENCE;
        diary.hoverHint = "Read the printed email draft pinned to Vikram's corkboard.";
        diary.inspectionText =
            "Vikram's unsent letter to the Ethics Chair states: 'Prof. Nair pressured me to certify altered Subject 07 baselines. I am submitting raw cold backups at 9 AM.'";
        diary.grantsEvidenceId = "ev_vikram_email_printout";
        diary.logsNotebookId = "nb_fact_vikram_whistle";
        hostel->hotspots.push_back(diary);

        Hotspot kettle;
        kettle.id = "hs_hostel_kettle";
        kettle.name = "Electric Kettle & Tea Tin";
        kettle.xPercent = 74;
        kettle.yPercent = 54;
        kettle.widthPercent = 16;
        kettle.heightPercent = 22;
        kettle.type = HotspotType::DISTRACTION;
        kettle.hoverHint = "Check Vikram's tea supplies.";
        kettle.inspectionText =
            "An open tin of loose chamomile blossoms—not a single coffee pod in the room, confirming the espresso receipt wasn't Vikram's.";
        hostel->hotspots.push_back(kettle);
    }

    if (RoomLocation* office = findLocMut(state, "prof_office")) {
        office->stagePreviewOnly = false;
        office->unlocked = false;
        office->requiresEvidenceId = "ev_guard_log";
        office->unlockAfterMinutes = 24 * 60 + 10; // 12:10 AM
        office->lockReason = "Locked — Obtain the Gatehouse Visitor Ledger or wait until 12:10 AM.";
        office->description =
            "Mahogany bookshelves, framed neuro-grant plaques, and an executive shredder beside Prof. Nair's desk.";

        Hotspot grant;
        grant.id = "hs_grant_folder";
        grant.name = "Mahogany Desk Grant Binder";
        grant.xPercent = 22;
        grant.yPercent = 52;
        grant.widthPercent = 24;
        grant.heightPercent = 22;
        grant.type = HotspotType::EVIDENCE;
        grant.hoverHint = "Inspect the ₹4.5 Crore Project Mnemosyne renewal contract.";
        grant.inspectionText =
            "Clause 9.4 imposes full institutional clawback and suspension if any data-integrity inquiry opens before Friday's signing.";
        grant.grantsEvidenceId = "ev_grant_contract";
        grant.logsNotebookId = "nb_fact_grant_clause";
        office->hotspots.push_back(grant);

        Hotspot coat;
        coat.id = "hs_nair_coat";
        coat.name = "Coat Rack Requisition Slip";
        coat.xPercent = 76;
        coat.yPercent = 30;
        coat.widthPercent = 14;
        coat.heightPercent = 38;
        coat.type = HotspotType::EVIDENCE;
        coat.hoverHint = "Check the chemical requisition folded inside the coat pocket.";
        coat.inspectionText =
            "Chemical Stores slip #409 for 500mL chloroform-ether bears Prof. Nair's faculty code—though the signature stroke looks unusually cramped.";
        coat.grantsEvidenceId = "ev_solvent_receipt";
        office->hotspots.push_back(coat);

        Hotspot shredder;
        shredder.id = "hs_shredder_bin";
        shredder.name = "Cross-Cut Shredder Basket";
        shredder.xPercent = 52;
        shredder.yPercent = 64;
        shredder.widthPercent = 18;
        shredder.heightPercent = 22;
        shredder.type = HotspotType::LOCKED_CLUE;
        shredder.requiresEvidenceId = "ev_audit_memo";
        shredder.lockedMessage = "Without knowing what the Ethics Board flagged, these strips look like routine paperwork.";
        shredder.hoverHint = "Piece together the half-shredded access report matching the Ethics Audit.";
        shredder.inspectionText =
            "Reassembled ribbon strip reveals: 'MASTER OVERRIDE BADGE #00-A — CAMERA 3B DISABLED 11:22 PM–11:26 PM'.";
        shredder.grantsEvidenceId = "ev_shredded_badge_log";
        shredder.logsNotebookId = "nb_fact_master_badge";
        office->hotspots.push_back(shredder);
    }

    // -------------------------------------------------------------------------
    // 3. Expanded Evidence Catalog (9 new Stage 2 items -> 14 total)
    // -------------------------------------------------------------------------
    addEvidence(state, "ev_audit_memo", "Ethics Audit Reschedule Memo", "Document",
                EvidenceQuality::KEY,
                "9:00 AM Ethics Board inquiry triggered by V. Sen.",
                "Printed on Lab 302's spooler at 11:53 PM. Confirms Vikram formally requested an emergency Friday audit of Project Mnemosyne.",
                "lab_302");

    addEvidence(state, "ev_cctv_still", "Corridor Camera 3B Still", "Digital",
                EvidenceQuality::KEY,
                "11:22 PM figure carrying a case before 4-minute camera blackout.",
                "Captured moments before Camera 3B dropped offline at 11:22 PM. The silhouette wears a dark raincoat matching campus issue.",
                "security_room");

    addEvidence(state, "ev_cold_drive", "Subject 07 Cold Backup Drive", "Digital",
                EvidenceQuality::KEY,
                "Raw un-smoothed EEG waveforms proving data fabrication.",
                "Retrieved from Security Escrow. Comparing raw Subject 07 amplitudes against the submitted draft shows deliberate artificial smoothing.",
                "security_room");

    addEvidence(state, "ev_guard_log", "Gatehouse Visitor Ledger", "Document",
                EvidenceQuality::CORROBORATING,
                "Prof. Nair signed in at 10:05 PM with no sign-out.",
                "Guard Das's handwritten faculty ledger proves Prof. Arvind Nair entered Faraday Wing at 10:05 PM despite claiming he left at 9:30 PM.",
                "security_room");

    addEvidence(state, "ev_archive_slip", "Restricted Binder Checkout Slip", "Document",
                EvidenceQuality::CORROBORATING,
                "Vikram checked out Subject 07 clinical binders at 8:00 PM.",
                "Signed by Vikram Sen in the Old Archive Library. Margin note mentions cross-checking anonymized cohort IDs.",
                "library");

    addEvidence(state, "ev_sedative_vial_photo", "Torn Pharmaceutical Label", "Physical",
                EvidenceQuality::INCOMPLETE,
                "Smeared 'CHLORAL-SOL... 50mg/mL' fragment missing batch code.",
                "Found inside Mira's book return cart. Matches the sweet-bitter sedative trace in Vikram's mug, but lacks a legible tracking number.",
                "library");

    addEvidence(state, "ev_mira_message", "Midnight Drop-Box Slip", "Document",
                EvidenceQuality::MISLEADING,
                "Unsigned note: 'Burn the Subject 07 appendix if Vikram no-shows.'",
                "Slipped into the library night-drop after midnight. Looks incriminating against Mira, though the laser-printer font matches Faraday Wing's 4th floor.",
                "library");

    addEvidence(state, "ev_portable_drive", "Kabir's Recovered Portable Drive", "Digital",
                EvidenceQuality::CORROBORATING,
                "Contains smoothed public dataset—someone swapped labels.",
                "Kabir panicked and grabbed the wrong drive at 11:12 PM. Vikram had already locked the true raw backup at the Security Desk.",
                "hostel");

    addEvidence(state, "ev_vikram_email_printout", "Vikram's Unsent Ethics Draft", "Document",
                EvidenceQuality::KEY,
                "Accuses Prof. Nair of pressuring Vikram to sign off on fake data.",
                "Dated tonight at 9:40 PM: 'Prof. Nair threatened my fellowship if I don't certify Subject 07. I am handing the cold backup to Ethics at 9 AM.'",
                "hostel");

    addEvidence(state, "ev_grant_contract", "₹4.5 Crore Grant Renewal", "Document",
                EvidenceQuality::KEY,
                "Clawback penalty triggers if data inquiry opens before Friday.",
                "Co-signed by Prof. Nair and Dr. Elena Vance. Any unresolved ethics inquiry voids the ₹4.5 Crore funding tranche immediately.",
                "prof_office");

    addEvidence(state, "ev_solvent_receipt", "Chemical Stores Requisition #409", "Document",
                EvidenceQuality::INCOMPLETE,
                "500mL chloroform-ether signed under Nair's faculty code.",
                "Found in Nair's coat pocket, yet the signature appears hesitant and cramped—setting up deeper forensic handwriting verification in Stage 3.",
                "prof_office");

    addEvidence(state, "ev_shredded_badge_log", "Master Override Badge #00-A Strip", "Digital",
                EvidenceQuality::KEY,
                "Badge #00-A disabled Camera 3B from 11:22 PM to 11:26 PM.",
                "Reconstructed from Nair's shredder basket. Only the Department Chair's Master Card #00-A holds camera-suppression privileges.",
                "prof_office");

    // -------------------------------------------------------------------------
    // 4. Populate Dialogue Trees for Officer Das, Mira Kapoor, and Prof. Nair
    // -------------------------------------------------------------------------
    if (SuspectProfile* das = findSuspectMut(state, "officer_das")) {
        das->currentLocationId = "security_room";
        das->rootNodeId = "das_root";
        das->nodes.clear();

        DialogueNode root;
        root.id = "das_root";
        root.speakerName = "Rohan Das";
        root.emotion = "Guarded";
        root.text =
            "Keep your voice down, Arjun. The Inspector arrives at dawn and my neck is already on the line for the Faraday blackout. What do you want?";
        root.choices = {
            {"das_c_cam", "Tell me what happened to the Corridor 3B camera and power.", "das_camera", "", "", "", true},
            {"das_c_log", "Did any faculty enter Faraday Wing after 10:00 PM?", "das_log", "", "", "", true},
            {"das_c_badge", "[Show Master Badge Strip] Who holds Master Card #00-A?", "das_master", "ev_shredded_badge_log", "", "", true}
        };
        das->nodes[root.id] = root;

        DialogueNode cam;
        cam.id = "das_camera";
        cam.speakerName = "Rohan Das";
        cam.emotion = "Defensive";
        cam.text =
            "Power tripped on its own at 11:40 PM—and Corridor Camera 3B only went dark because of that blackout! Nothing touched the feed earlier.";
        cam.recordsStatementId = "stmt_das_camera";
        cam.logsNotebookIds = {"nb_claim_das_camera"};
        cam.choices = {{"das_back1", "Back to questions.", "das_root", "", "", "", false}};
        das->nodes[cam.id] = cam;

        DialogueNode log;
        log.id = "das_log";
        log.speakerName = "Rohan Das";
        log.emotion = "Measured";
        log.text =
            "My gatehouse ledger is spotless—no faculty stepped past the main desk after 9:30 PM. Only Elena and Vikram were already logged in from afternoon.";
        log.recordsStatementId = "stmt_das_log";
        log.logsNotebookIds = {"nb_claim_das_log"};
        log.choices = {{"das_back2", "Back to questions.", "das_root", "", "", "", false}};
        das->nodes[log.id] = log;

        DialogueNode master;
        master.id = "das_master";
        master.speakerName = "Rohan Das";
        master.emotion = "Startled";
        master.text =
            "Badge #00-A?! That's the Department Chair's emergency override key—Prof. Nair's card! Though wait... Nair swore he locked it in his desk drawer last week.";
        master.logsNotebookIds = {"nb_fact_das_master_owner"};
        master.choices = {{"das_back3", "Interesting. Let's keep talking.", "das_root", "", "", "", false}};
        das->nodes[master.id] = master;
    }

    if (SuspectProfile* mira = findSuspectMut(state, "mira")) {
        mira->currentLocationId = "library";
        mira->rootNodeId = "mira_root";
        mira->nodes.clear();

        DialogueNode root;
        root.id = "mira_root";
        root.speakerName = "Mira Kapoor";
        root.emotion = "Somber";
        root.text =
            "I still can't believe Vikram is gone. He trusted very few people on this campus, Arjun—and lately he looked over his shoulder everywhere he walked.";
        root.choices = {
            {"mira_c_8pm", "When did you last speak with Vikram tonight?", "mira_8pm", "", "", "", true},
            {"mira_c_s07", "[Show Archive Slip] What was Vikram looking for in Subject 07?", "mira_s07", "ev_archive_slip", "", "", true},
            {"mira_c_drop", "[Show Drop-Box Slip] Explain this midnight note telling someone to burn Subject 07.", "mira_drop", "ev_mira_message", "", "", true}
        };
        mira->nodes[root.id] = root;

        DialogueNode m8;
        m8.id = "mira_8pm";
        m8.speakerName = "Mira Kapoor";
        m8.emotion = "Composed";
        m8.text =
            "Vikram stopped by at 8:00 PM to pull archived clinical binders. He whispered that if anything happened to him, the Ethics Reviewer—you, Arjun—needed to look closely at who 'Subject 07' really was.";
        m8.recordsStatementId = "stmt_mira_8pm";
        m8.logsNotebookIds = {"nb_claim_mira_8pm"};
        m8.choices = {{"mira_back1", "Back to questions.", "mira_root", "", "", "", false}};
        mira->nodes[m8.id] = m8;

        DialogueNode ms07;
        ms07.id = "mira_s07";
        ms07.speakerName = "Mira Kapoor";
        ms07.emotion = "Hushed";
        ms07.text =
            "Vikram suspected Subject 07 wasn't a hardware glitch—someone fabricated positive neural markers to protect the grant. Worse, the consent code on Subject 07's binder was forged using an Ethics Fellow ID...";
        ms07.logsNotebookIds = {"nb_q_ethics_id"};
        ms07.choices = {{"mira_back2", "Back to questions.", "mira_root", "", "", "", false}};
        mira->nodes[ms07.id] = ms07;

        DialogueNode mdrop;
        mdrop.id = "mira_drop";
        mdrop.speakerName = "Mira Kapoor";
        mdrop.emotion = "Alarmed";
        mdrop.text =
            "That didn't come from me! Someone slipped that through the exterior slot to frame the archives—look at the heavy serif laser font, that's from Faraday's 4th floor!";
        mdrop.logsNotebookIds = {"nb_theory_mira_drop"};
        mdrop.choices = {{"mira_back3", "Back to questions.", "mira_root", "", "", "", false}};
        mira->nodes[mdrop.id] = mdrop;
    }

    if (SuspectProfile* nair = findSuspectMut(state, "prof_nair")) {
        nair->currentLocationId = "prof_office";
        nair->rootNodeId = "nair_root";
        nair->nodes.clear();

        DialogueNode root;
        root.id = "nair_root";
        root.speakerName = "Prof. Arvind Nair";
        root.emotion = "Authoritative";
        root.text =
            "You're overstepping your provisional mandate, Arjun. Security is already preparing the accidental-overdose report. Keep your questions brief.";
        root.choices = {
            {"nair_c_alibi", "Where were you tonight between 9:30 PM and the blackout?", "nair_alibi", "", "", "", true},
            {"nair_c_grant", "Was there any tension with Vikram over Friday's grant deadline?", "nair_grant", "", "", "", true},
            {"nair_c_kabir", "Kabir claims you ordered him to retrieve a drive before midnight.", "nair_kabir", "", "kabir_admitted_entry", "", true}
        };
        nair->nodes[root.id] = root;

        DialogueNode alibi;
        alibi.id = "nair_alibi";
        alibi.speakerName = "Prof. Arvind Nair";
        alibi.emotion = "Cold";
        alibi.text =
            "I left campus before 9:30 PM for a faculty dinner and never returned to Faraday Wing tonight.";
        alibi.recordsStatementId = "stmt_nair_930";
        alibi.logsNotebookIds = {"nb_claim_nair_930"};
        alibi.choices = {{"nair_back1", "Back to questions.", "nair_root", "", "", "", false}};
        nair->nodes[alibi.id] = alibi;

        DialogueNode grant;
        grant.id = "nair_grant";
        grant.speakerName = "Prof. Arvind Nair";
        grant.emotion = "Measured";
        grant.text =
            "Our ₹4.5 Crore grant renewal was practically signed. Vikram had minor cold feet about formatting, nothing that would threaten Friday's review.";
        grant.recordsStatementId = "stmt_nair_grant";
        grant.logsNotebookIds = {"nb_claim_nair_grant"};
        grant.choices = {{"nair_back2", "Back to questions.", "nair_root", "", "", "", false}};
        nair->nodes[grant.id] = grant;

        DialogueNode nkabir;
        nkabir.id = "nair_kabir";
        nkabir.speakerName = "Prof. Arvind Nair";
        nkabir.emotion = "Guarded";
        nkabir.text =
            "I asked Kabir to back up the calibration directory earlier in the day—if that boy broke into Lab 302 at eleven, he acted out of sheer panic over his thesis.";
        nkabir.logsNotebookIds = {"nb_claim_nair_blames_kabir"};
        nkabir.choices = {{"nair_back3", "Back to questions.", "nair_root", "", "", "", false}};
        nair->nodes[nkabir.id] = nkabir;
    }

    // -------------------------------------------------------------------------
    // 5. Recorded Statements (8 statements for Confrontation & Cross-Playback)
    // -------------------------------------------------------------------------
    addStatement(state, "stmt_elena_1030", "elena", "Dr. Elena Vance",
                 "I finished calibrating around 10:25 PM and walked out at 10:30 PM sharp.",
                 "Elena's primary departure alibi.");
    addStatement(state, "stmt_elena_drift", "elena", "Dr. Elena Vance",
                 "Those RFID controllers drift out of sync whenever the building grid flickers!",
                 "Elena's excuse for the 11:02 PM badge swipe.");
    addStatement(state, "stmt_kabir_noentry", "kabir", "Kabir Rao",
                 "I didn't set foot inside Lab 302 tonight—swear it.",
                 "Kabir's initial denial.");
    addStatement(state, "stmt_kabir_espresso", "kabir", "Kabir Rao",
                 "I brought two espressos up at 10:20 PM—one for me and one for Elena, since she was still working at the fume hood.",
                 "Kabir places Elena at the fume hood at 10:20 PM.");
    addStatement(state, "stmt_das_camera", "officer_das", "Rohan Das",
                 "Corridor Camera 3B only went dark because of the 11:40 PM blackout! Nothing touched the feed earlier.",
                 "Guard Das's claim about CCTV integrity.");
    addStatement(state, "stmt_das_log", "officer_das", "Rohan Das",
                 "My gatehouse ledger is spotless—no faculty stepped past the main desk after 9:30 PM.",
                 "Guard Das's claim about faculty access.");
    addStatement(state, "stmt_nair_930", "prof_nair", "Prof. Arvind Nair",
                 "I left campus before 9:30 PM for a faculty dinner and never returned to Faraday Wing tonight.",
                 "Prof. Nair's alibi.");
    addStatement(state, "stmt_nair_grant", "prof_nair", "Prof. Arvind Nair",
                 "Our ₹4.5 Crore grant renewal was practically signed—there was zero conflict with Vikram.",
                 "Prof. Nair's denial of motive.");
    addStatement(state, "stmt_mira_8pm", "mira", "Mira Kapoor",
                 "Vikram stopped by at 8:00 PM to pull archived binders and warned me about Subject 07.",
                 "Mira's account of Vikram's 8 PM visit.");

    // -------------------------------------------------------------------------
    // 6. Confrontation Rules (Self + Cross-Suspect Quote Playback)
    // -------------------------------------------------------------------------
    // Elena self-confrontations
    addConfrontation(state, "cf_elena_override", "elena", "stmt_elena_1030", "ev_override_slip",
                     "correct",
                     "Stop waving that tag! Fine—I stayed past 10:30 to shut off the exhaust rattle at 10:55 PM. I didn't touch Vikram's tea!",
                     "Cornered", "elena_cornered_override", "", "nb_conf_elena_override", "");
    addConfrontation(state, "cf_elena_badge_insuff", "elena", "stmt_elena_drift", "ev_guard_log",
                     "insufficient",
                     "A handwritten visitor ledger for Nair doesn't prove whether the Lab 302 RFID clock drifted or not.",
                     "");
    // Cross-suspect playback: Kabir's espresso quote presented to Elena!
    addConfrontation(state, "cf_cross_elena_espresso", "elena", "stmt_kabir_espresso", "ev_coffee_receipt",
                     "correct",
                     "Kabir told you that?! ...Yes, I asked him for an espresso around 10:20, and I lingered near the hood past 10:30. That STILL doesn't make me a killer!",
                     "Rattled", "elena_admitted_espresso", "", "nb_conf_cross_espresso", "");
    addConfrontation(state, "cf_cross_elena_espresso_insuff", "elena", "stmt_kabir_espresso", "ev_mug",
                     "insufficient",
                     "Vikram's chamomile mug doesn't prove Kabir brought coffee to me. Try connecting the actual receipt.");

    // Kabir self-confrontation
    addConfrontation(state, "cf_kabir_badge", "kabir", "stmt_kabir_noentry", "ev_keycard_log",
                     "correct",
                     "Alright, alright! Badge #04-K is mine—I entered at 11:12 PM to grab my drive! Vikram was already slumped in his chair, I swear!",
                     "Shaken", "kabir_admitted_entry", "", "nb_conf_kabir_badge", "hostel");

    // Officer Das self + cross-suspect playback
    addConfrontation(state, "cf_das_cam", "officer_das", "stmt_das_camera", "ev_cctv_still",
                     "correct",
                     "Look—someone cut Camera 3B remotely at 11:22 PM using an override token before the 11:40 blackout! I was terrified I'd be blamed for tampering!",
                     "Defensive", "das_admitted_cut", "", "nb_conf_das_cctv", "");
    addConfrontation(state, "cf_das_log", "officer_das", "stmt_das_log", "ev_guard_log",
                     "correct",
                     "Okay, Prof. Nair told me to keep his 10:05 PM entry quiet so the Dean wouldn't ask questions! He never signed back out at my desk!",
                     "Cornered", "das_admitted_nair", "", "nb_conf_das_nair", "prof_office");
    // Cross-suspect playback: Elena's drift quote presented to Officer Das
    addConfrontation(state, "cf_cross_das_drift", "officer_das", "stmt_elena_drift", "ev_keycard_log",
                     "correct",
                     "Clock drift? Impossible! The Faraday RFID controllers sync to the campus NTP server every 60 seconds—Elena's 11:02 PM exit timestamp is dead accurate!",
                     "Serious", "drift_refuted", "", "nb_conf_cross_drift_refuted", "");
    // Cross-suspect playback: Nair's 9:30 alibi presented to Officer Das with Master Card Strip
    addConfrontation(state, "cf_cross_das_master", "officer_das", "stmt_nair_930", "ev_shredded_badge_log",
                     "correct",
                     "If Master Card #00-A disabled Camera 3B at 11:22 PM, then Nair—or whoever took his card—was still inside Faraday Wing two hours after he claimed to leave!",
                     "Alarmed", "master_card_tied_to_nair", "", "nb_conf_cross_master_das", "");

    // Prof. Nair self-confrontations
    addConfrontation(state, "cf_nair_alibi", "prof_nair", "stmt_nair_930", "ev_guard_log",
                     "correct",
                     "Guard Das logged me?! ...Fine, I returned briefly at 10:05 PM to retrieve grant folders from my office—I never went down to the third-floor lab!",
                     "Cornered", "nair_admitted_1005", "", "nb_conf_nair_alibi", "");
    addConfrontation(state, "cf_nair_grant", "prof_nair", "stmt_nair_grant", "ev_vikram_email_printout",
                     "correct",
                     "Where did you get Vikram's draft?! Yes, I warned him an audit would destroy the ₹4.5 Crore grant—but I tried to convince him, not silence him!",
                     "Rattled", "nair_admitted_pressure", "", "nb_conf_nair_motive", "");
    addConfrontation(state, "cf_nair_master_insuff", "prof_nair", "stmt_nair_930", "ev_cctv_still",
                     "insufficient",
                     "A blurry raincoat silhouette at 11:22 PM doesn't identify me. Show me an access badge log.");
    addConfrontation(state, "cf_nair_coffee_irrel", "prof_nair", "stmt_nair_930", "ev_coffee_receipt",
                     "irrelevant",
                     "A student café receipt has nothing to do with my schedule, Arjun. Stop wasting my time.");

    // -------------------------------------------------------------------------
    // 7. Red-String Deduction Board Nodes & Valid Pairs
    // -------------------------------------------------------------------------
    state.deductionNodes = {
        {"dn_override", "Fume Hood Override (10:55 PM)", "CLUE", "ev_override_slip", 12, 18},
        {"dn_keycard", "RFID Exit Log (11:02 / 11:12)", "CLUE", "ev_keycard_log", 36, 16},
        {"dn_cold_drive", "Cold Backup (Smoothed Data)", "CLUE", "ev_cold_drive", 62, 18},
        {"dn_vikram_email", "Vikram's Unsent Ethics Email", "CLUE", "ev_vikram_email_printout", 84, 18},
        {"dn_cctv_still", "Camera 3B Still (11:22 PM)", "CLUE", "ev_cctv_still", 16, 52},
        {"dn_master_badge", "Master Card #00-A Strip", "CLUE", "ev_shredded_badge_log", 40, 52},
        {"dn_grant", "₹4.5 Cr Grant Clawback Clause", "CLUE", "ev_grant_contract", 64, 52},
        {"dn_mira_drop", "Midnight Drop-Box Slip", "CLUE", "ev_mira_message", 86, 52},
        {"dn_elena", "Dr. Elena Vance", "SUSPECT", "elena", 18, 82},
        {"dn_kabir", "Kabir Rao", "SUSPECT", "kabir", 42, 82},
        {"dn_nair", "Prof. Arvind Nair", "SUSPECT", "prof_nair", 66, 82},
        {"dn_nair_stmt", "Nair Quote: 'Left by 9:30 PM'", "STATEMENT", "stmt_nair_930", 86, 82}
    };

    state.deductionRules = {
        {"dr_elena_window", "dn_override", "dn_keycard",
         "Elena's 10:55–11:02 PM Presence",
         "Pairing the 10:55 PM override slip with Badge #02-E's 11:02 PM exit proves Elena remained in Lab 302 well past her 10:30 PM claim.",
         20, "ded_elena_window", "nb_ded_elena_window", ""},
        {"dr_data_motive", "dn_cold_drive", "dn_vikram_email",
         "Data Fabrication Whistleblower Motive",
         "Vikram's raw cold backup proves Subject 07's waveforms were altered, explaining why he scheduled an emergency ethics audit.",
         25, "ded_data_motive", "nb_ded_data_motive", ""},
        {"dr_camera_sabotage", "dn_cctv_still", "dn_master_badge",
         "Camera 3B 11:22 PM Sabotage",
         "Someone used Department Chair Master Card #00-A to blind Corridor Camera 3B for 4 minutes right as the raincoated figure approached Lab 302.",
         25, "ded_camera_sabotage", "nb_ded_camera_sabotage", ""},
        {"dr_nair_financial", "dn_nair", "dn_grant",
         "Nair's Grant Clawback Incentive",
         "Clause 9.4 threatened Nair's ₹4.5 Crore renewal if Vikram opened Friday's ethics inquiry.",
         20, "ded_nair_financial", "nb_ded_nair_financial", ""},
        {"dr_kabir_raid", "dn_kabir", "dn_keycard",
         "Kabir's 11:12 PM Drive Raid",
         "Kabir swiped in for 4 minutes at 11:12 PM—ten minutes before the raincoated figure on Camera 3B.",
         20, "ded_kabir_raid", "nb_ded_kabir_raid", ""},
        {"dr_nair_master_link", "dn_nair_stmt", "dn_master_badge",
         "Master Card #00-A vs. Nair's Alibi",
         "Nair claimed he left at 9:30 PM, yet his Master Card #00-A suppressed Camera 3B at 11:22 PM—meaning he either lied or lost control of his badge.",
         25, "ded_nair_master", "nb_ded_nair_master", ""}
    };

    // -------------------------------------------------------------------------
    // 8. Stage 2 Notebook Entries
    // -------------------------------------------------------------------------
    addNotebook(state, "nb_fact_audit_memo", NotebookCategory::CONFIRMED_FACT,
                "Emergency 9:00 AM Ethics Audit Confirmed",
                "Lab printer output confirms Vikram triggered a formal ethics inquiry for Friday morning.",
                "Lab 302 — Networked Printer");
    addNotebook(state, "nb_fact_cctv_gap", NotebookCategory::CONFIRMED_FACT,
                "11:22 PM Raincoated Figure & 4-Minute Camera Gap",
                "Camera 3B caught a raincoated figure carrying a Pelican case at 11:22 PM right before going offline for 4 minutes.",
                "Security Desk — CCTV Console");
    addNotebook(state, "nb_fact_cold_drive", NotebookCategory::CONFIRMED_FACT,
                "Subject 07 Data Was Artificially Smoothed",
                "Raw escrow waveforms on Vikram's cold backup diverge sharply from the team's published draft.",
                "Security Desk — Cold Backup Vault");
    addNotebook(state, "nb_fact_nair_signin", NotebookCategory::CONFIRMED_FACT,
                "Prof. Nair Entered Faraday Wing at 10:05 PM",
                "Gatehouse ledger records Prof. Nair signing in at 10:05 PM with no sign-out entry.",
                "Security Desk — Gatehouse Ledger");
    addNotebook(state, "nb_fact_staged_blackout", NotebookCategory::CONFIRMED_FACT,
                "11:40 PM Blackout Was Manually Triggered",
                "Tool pry marks on Breaker 3B confirm someone forced the power trip.",
                "Security Desk — Breaker Panel");
    addNotebook(state, "nb_fact_vikram_whistle", NotebookCategory::CONFIRMED_FACT,
                "Vikram Planned to Expose Prof. Nair",
                "Printed draft email accuses Prof. Nair of pressuring Vikram to certify altered Subject 07 results.",
                "Northgate Hostel 14B");
    addNotebook(state, "nb_fact_grant_clause", NotebookCategory::CONFIRMED_FACT,
                "₹4.5 Crore Grant Clawback Clause",
                "Grant contract triggers severe penalties if an ethics probe opens before Friday.",
                "Prof. Nair's Office");
    addNotebook(state, "nb_fact_master_badge", NotebookCategory::CONFIRMED_FACT,
                "Master Card #00-A Disabled Camera 3B",
                "Shredded security log links Master Override #00-A to the 11:22 PM camera blackout.",
                "Prof. Nair's Office — Shredder");
    addNotebook(state, "nb_fact_das_master_owner", NotebookCategory::CONFIRMED_FACT,
                "Badge #00-A Belongs to Prof. Nair",
                "Guard Das identified Master Card #00-A as the Department Chair's card.",
                "Interview — Rohan Das");

    // Suspect claims
    addNotebook(state, "nb_claim_das_camera", NotebookCategory::SUSPECT_CLAIM,
                "Guard Das: 'Camera 3B Only Died at 11:40 Blackout'",
                "Rohan Das claimed nothing touched the corridor camera feed before 11:40 PM.",
                "Interview — Rohan Das");
    addNotebook(state, "nb_claim_das_log", NotebookCategory::SUSPECT_CLAIM,
                "Guard Das: 'No Faculty Entered After 9:30 PM'",
                "Das insisted no faculty member signed into Faraday Wing late tonight.",
                "Interview — Rohan Das");
    addNotebook(state, "nb_claim_mira_8pm", NotebookCategory::SUSPECT_CLAIM,
                "Mira: 'Vikram Warned About Subject 07 at 8 PM'",
                "Mira Kapoor says Vikram urged the Ethics Reviewer to check Subject 07's true identity.",
                "Interview — Mira Kapoor");
    addNotebook(state, "nb_claim_nair_930", NotebookCategory::SUSPECT_CLAIM,
                "Prof. Nair: 'Left Campus Before 9:30 PM'",
                "Nair denies returning to Faraday Wing tonight.",
                "Interview — Prof. Arvind Nair");
    addNotebook(state, "nb_claim_nair_grant", NotebookCategory::SUSPECT_CLAIM,
                "Prof. Nair: 'Zero Conflict Over Grant'",
                "Nair claims the ₹4.5 Crore grant faced no threat from Vikram.",
                "Interview — Prof. Arvind Nair");
    addNotebook(state, "nb_claim_nair_blames_kabir", NotebookCategory::SUSPECT_CLAIM,
                "Prof. Nair: 'Kabir Acted in Panic'",
                "Nair claims he only asked Kabir for an afternoon backup, blaming Kabir for the 11:12 PM raid.",
                "Interview — Prof. Arvind Nair");

    // Confrontation & Deduction unlocks
    addNotebook(state, "nb_conf_elena_override", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Elena Admitted 10:55 PM Presence",
                "Confronted with the override tag, Elena admitted shutting down the fume hood blower at 10:55 PM.",
                "Evidence Confrontation");
    addNotebook(state, "nb_conf_cross_espresso", NotebookCategory::CONFIRMED_FACT,
                "Cross-Quote: Elena Admitted 10:20 PM Espresso",
                "Using Kabir's quote and the café receipt forced Elena to admit lingering by the fume hood.",
                "Cross-Suspect Playback");
    addNotebook(state, "nb_conf_kabir_badge", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Kabir Saw Vikram Slumped at 11:12 PM",
                "Confronted with Badge #04-K, Kabir abandoned his denial and admitted entering Lab 302.",
                "Evidence Confrontation");
    addNotebook(state, "nb_conf_das_cctv", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Das Admitted 11:22 PM Remote Camera Cut",
                "Guard Das admitted Camera 3B was silenced manually 18 minutes before the blackout.",
                "Evidence Confrontation");
    addNotebook(state, "nb_conf_das_nair", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Das Hid Nair's 10:05 PM Entry",
                "Confronted with his ledger, Das confessed Prof. Nair asked him to keep the 10:05 PM visit quiet.",
                "Evidence Confrontation");
    addNotebook(state, "nb_conf_cross_drift_refuted", NotebookCategory::CONFIRMED_FACT,
                "Cross-Quote: RFID Clocks Had Zero Drift",
                "Guard Das confirmed NTP synchronization—proving Elena's 11:02 PM exit timestamp is exact.",
                "Cross-Suspect Playback");
    addNotebook(state, "nb_conf_cross_master_das", NotebookCategory::CONFIRMED_FACT,
                "Cross-Quote: Master Card #00-A Refutes Nair's 9:30 Alibi",
                "Das confirmed Master Card #00-A disabled Camera 3B at 11:22 PM.",
                "Cross-Suspect Playback");
    addNotebook(state, "nb_conf_nair_alibi", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Nair Admitted Returning at 10:05 PM",
                "Confronted with the visitor ledger, Nair conceded he returned to his 4th-floor office.",
                "Evidence Confrontation");
    addNotebook(state, "nb_conf_nair_motive", NotebookCategory::CONFIRMED_FACT,
                "Contradiction: Nair Pressured Vikram Over Audit",
                "Nair admitted warning Vikram that an audit would ruin the ₹4.5 Crore grant.",
                "Evidence Confrontation");

    // Deduction Board insights
    addNotebook(state, "nb_ded_elena_window", NotebookCategory::CONFIRMED_FACT,
                "Deduction: Elena Was in Lab 302 Until 11:02 PM",
                "Override tag (10:55 PM) + RFID log (11:02 PM) completely dismantles Elena's 10:30 PM alibi.",
                "Red-String Deduction Board");
    addNotebook(state, "nb_ded_data_motive", NotebookCategory::CONFIRMED_FACT,
                "Deduction: Vikram Died Holding Proof of Fraud",
                "The raw cold backup confirms the exact data manipulation Vikram intended to present at 9 AM.",
                "Red-String Deduction Board");
    addNotebook(state, "nb_ded_camera_sabotage", NotebookCategory::CONFIRMED_FACT,
                "Deduction: Coordinated 11:22 PM Cover-Up",
                "Master Card #00-A silenced Camera 3B specifically to shield the raincoated visitor.",
                "Red-String Deduction Board");
    addNotebook(state, "nb_ded_nair_financial", NotebookCategory::CONFIRMED_FACT,
                "Deduction: ₹4.5 Cr Grant Clawback Motive",
                "Prof. Nair stood to lose grant authority and face suspension if Vikram testified Friday.",
                "Red-String Deduction Board");
    addNotebook(state, "nb_ded_kabir_raid", NotebookCategory::CONFIRMED_FACT,
                "Deduction: Kabir Left 6 Minutes Before the Raincoated Visitor",
                "Kabir exited at 11:16 PM, leaving a window before the 11:22 PM Camera 3B figure.",
                "Red-String Deduction Board");
    addNotebook(state, "nb_ded_nair_master", NotebookCategory::CONFIRMED_FACT,
                "Deduction: Nair's Badge Was Active at 11:22 PM",
                "Either Nair used #00-A himself at 11:22 PM, or someone stole his Master Card from his office.",
                "Red-String Deduction Board");

    // Questions & Theories
    addNotebook(state, "nb_q_cohort_ids", NotebookCategory::UNRESOLVED_QUESTION,
                "Why Did Vikram Check Out Subject 07's Binders?",
                "Vikram suspected forged consent codes on Subject 07's archive record.",
                "Old Archive Library");
    addNotebook(state, "nb_q_ethics_id", NotebookCategory::UNRESOLVED_QUESTION,
                "Whose Ethics Fellow ID Forged Subject 07?",
                "Mira warns that Subject 07's forged approval used an Ethics Fellow credential—a chilling setup for Stage 3.",
                "Interview — Mira Kapoor");
    addNotebook(state, "nb_theory_mira_drop", NotebookCategory::UNVERIFIED_THEORY,
                "Is Someone Trying to Frame the Archives?",
                "The midnight burn-note uses Faraday 4th-floor printer typography, not library stationery.",
                "Old Archive Library");

    ClockManager::syncWorldToClock(state);
}

} // namespace Stage2CaseData
