#include "data/stage3_case_data.h"

namespace Stage3CaseData {

namespace {

RoomLocation* findLocMut(GameState& state, const std::string& id) {
    for (auto& loc : state.locations) {
        if (loc.id == id) return &loc;
    }
    return nullptr;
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

void addNotebook(GameState& state,
                 const std::string& id,
                 NotebookCategory cat,
                 const std::string& title,
                 const std::string& detail,
                 const std::string& source) {
    NotebookEntry e;
    e.id = id;
    e.category = cat;
    e.title = title;
    e.detail = detail;
    e.source = source;
    e.unlocked = false;
    state.notebookEntries.push_back(e);
}

} // namespace

void loadStage3Extensions(GameState& state) {
    state.stageVersion = 3;

    // -------------------------------------------------------------------------
    // 1. Add Alibi Hotspots in Library & Hostel (accessible during Twist!)
    // -------------------------------------------------------------------------
    if (RoomLocation* lib = findLocMut(state, "library")) {
        for (auto& hs : lib->hotspots) {
            if (hs.id == "hs_microfilm_desk") {
                hs.name = "Library Eduroam Router & Microfilm Desk";
                hs.type = HotspotType::EVIDENCE;
                hs.hoverHint = "Check tonight's library courtyard Wi-Fi association log and Vikram's papers.";
                hs.inspectionText =
                    "Vikram's prior papers show spotless rigor. Beside the desk, the Library Courtyard AP log clearly shows "
                    "YOUR laptop MAC address authenticated across campus from 11:18 PM to 11:26 PM!";
                hs.grantsEvidenceId = "ev_courtyard_wifi";
            }
        }
    }

    if (RoomLocation* hostel = findLocMut(state, "hostel")) {
        for (auto& hs : hostel->hotspots) {
            if (hs.id == "hs_hostel_kettle") {
                hs.name = "Tea Tin & Northgate Turnstile Pass";
                hs.type = HotspotType::EVIDENCE;
                hs.hoverHint = "Inspect Vikram's chamomile tin and your dorm entry receipt.";
                hs.inspectionText =
                    "Vikram only drank loose chamomile tea—never coffee. Tucked beside the lobby printer sits YOUR "
                    "11:20 PM Northgate Turnstile Pass timestamped across campus!";
                hs.grantsEvidenceId = "ev_gate_receipt";
            }
        }
    }

    // -------------------------------------------------------------------------
    // 2. Stage 3 Evidence Items
    // -------------------------------------------------------------------------
    addEvidence(state, "ev_courtyard_wifi", "Courtyard Eduroam Ping (11:22 PM)", "Digital",
                EvidenceQuality::KEY,
                "Proves Arjun's laptop was across campus at the Library at 11:22 PM.",
                "Campus RADIUS log: Arjun Mehta's laptop authenticated at Old Archive Library Courtyard AP from 11:18 PM to 11:26 PM.",
                "library");

    addEvidence(state, "ev_gate_receipt", "Northgate Turnstile Pass (11:20 PM)", "Document",
                EvidenceQuality::KEY,
                "Time-stamped dorm gate receipt placing Arjun at Northgate at 11:20 PM.",
                "Physical thermal gate slip confirming Arjun Mehta passed Northgate Hostel turnstile at 11:20 PM—impossible to be in Faraday Wing at 11:22 PM.",
                "hostel");

    addEvidence(state, "ev_framed_requisition", "Alert: Badge #ETH-07 on Order #409", "Document",
                EvidenceQuality::MISLEADING,
                "Anonymous framing notice linking Arjun's badge to the sedative order.",
                "Planted security memo claiming Ethics Badge #ETH-07 authorized Chemical Stores Order #409. Timestamp matches when someone cloned your RFID credential.",
                "security_room");

    addEvidence(state, "ev_cloning_manifest", "Badge #ETH-07 Cloning Manifest", "Digital",
                EvidenceQuality::KEY,
                "Encrypted desktop folder proves ETH-07 was duplicated by Master #00-A.",
                "Recovered from Audit_Escrow_Vault: shows Master Credential #00-A generated a duplicate token for ETH-07 at 11:21 PM to frame the Ethics Reviewer.",
                "lab_302");

    addEvidence(state, "ev_relay_logs", "Wiped Breaker 3B & Relay Audit Log", "Digital",
                EvidenceQuality::KEY,
                "Restored log showing Breaker 3B was tripped via manual terminal command.",
                "Recovered deleted file 'relay_audit_1140.bak': confirms an on-site override at 11:40 PM immediately following Master #00-A's camera cut.",
                "lab_302");

    addEvidence(state, "ev_cctv_enhanced", "Enhanced Camera 3B Frame (11:22 PM)", "Digital",
                EvidenceQuality::KEY,
                "Reveals Badge #00-A lanyard and 5'10\" raincoat figure outside Lab 302.",
                "Contrast recovery reveals the 11:22 PM figure's faculty lanyard tag ('#00-A') and heavy equipment case entering Lab 302.",
                "security_room");

    addEvidence(state, "ev_reconstructed_slip", "Reconstructed Courier & Café Order", "Document",
                EvidenceQuality::CORROBORATING,
                "Exposes 10:15 PM espresso order plus sedative courier handoff.",
                "Reassembled fragments show Kabir bought two espressos at 10:15 PM while a separate faculty courier dropped Chloral-Sol at Lab 302.",
                "lab_302");

    addEvidence(state, "ev_relay_telemetry", "Recovered Lab Telemetry Carrier Stream", "Digital",
                EvidenceQuality::KEY,
                "Vikram's hidden dead-man's-switch waveform stream.",
                "Decoded from Breaker 3B's relay cipher: carries a live dead-man's-switch handshake that broadcasts Vikram's full archive if held open for 60 seconds.",
                "lab_302");

    // -------------------------------------------------------------------------
    // 3. Simulated In-Game Desktop / Mini-OS
    // -------------------------------------------------------------------------
    state.desktop.openedOnce = false;
    state.desktop.lastStatus = "Workstation locked in Read-Only Recovery Mode.";
    state.desktop.emails = {
        {
            "em_1",
            "it-security@ravencrest.edu",
            "Password Policy Reminder — Escrow Vault",
            "9:15 PM",
            "Dr. Sen, per your request your escrow vault password combines the project name and anomalous subject ID (all caps, no spaces—e.g., MNEMOSYNE07).",
            false, "", ""
        },
        {
            "em_2",
            "vikram.sen@ravencrest.edu",
            "DEAD-MAN ARCHIVE: Sector & Relay Note",
            "10:40 PM",
            "Note to self: If the relay audit file disappears, run recovery using corrupted sector '7B' + the 11:22 PM camera cut minute -> code '7B-1122'.",
            false, "", ""
        },
        {
            "em_3",
            "ethics-chair@ravencrest.edu",
            "RE: Emergency Friday 9 AM Hearing",
            "11:05 PM",
            "Vikram, we received your raw Subject 07 alert. Arjun Mehta will document Lab 302 tonight; keep your cold backup sealed at Security.",
            false, "", ""
        }
    };

    state.desktop.lockedFolder = {
        "fld_escrow",
        "Audit_Escrow_Vault",
        true,
        "Project codename + anomalous subject number (check IT Security email).",
        "MNEMOSYNE07",
        "Found 'eth07_clone_manifest.txt' proving Master #00-A cloned Arjun's badge at 11:21 PM!",
        "ev_cloning_manifest",
        "nb_fact_cloning"
    };

    state.desktop.deletedFile = {
        "del_relay",
        "relay_audit_1140.bak",
        "42 KB (Wiped)",
        "Combine corrupted relay sector ('7B') and the camera cut time ('1122') as '7B-1122'.",
        "7B-1122",
        false,
        "11:22:04 PM — CAM_3B_SUPPRESS (#00-A)\n11:40:02 PM — BREAKER_3B_MANUAL_TRIP",
        "ev_relay_logs",
        "nb_fact_relay_logs"
    };

    state.desktop.activityLog = {
        {"10:55 PM", "E_VANCE", "Toggled Fume Hood B exhaust to MANUAL_OFF"},
        {"11:12 PM", "K_RAO (#04-K)", "Door 302 entry; exited 11:16 PM"},
        {"11:21 PM", "MASTER_00A", "Cloned RFID token ETH-07 to temporary fob"},
        {"11:22 PM", "MASTER_00A", "Suppressed Corridor Camera 3B for 240s"}
    };

    // -------------------------------------------------------------------------
    // 4. Three Forensic Mini-Puzzles with Timers & Manual Hints
    // -------------------------------------------------------------------------
    ForensicPuzzle cctvPz;
    cctvPz.id = "pz_cctv";
    cctvPz.title = "CCTV Brightness & Contrast Inspection";
    cctvPz.type = "CCTV_CONTRAST";
    cctvPz.prompt =
        "Adjust Brightness and Contrast sliders to cut through the 11:22 PM corridor glare and expose the hidden lanyard ID on the raincoated figure.";
    cctvPz.hintText = "Try Brightness around 75% and Contrast around 85% to isolate the metallic badge reflection.";
    cctvPz.timeLimitSeconds = 45;
    cctvPz.targetBrightness = 75;
    cctvPz.targetContrast = 85;
    cctvPz.tolerance = 12;
    cctvPz.successText = "Enhanced frame isolates faculty lanyard '#00-A' at 11:22 PM!";
    cctvPz.grantsEvidenceId = "ev_cctv_enhanced";
    cctvPz.logsNotebookId = "nb_fact_cctv_enhanced";

    ForensicPuzzle receiptPz;
    receiptPz.id = "pz_receipt";
    receiptPz.title = "Torn Document Reassembly";
    receiptPz.type = "TORN_DOCUMENT";
    receiptPz.prompt =
        "Arrange the 4 torn paper strips in top-to-bottom chronological order (submit indices comma-separated, e.g., 2,0,3,1):";
    receiptPz.fragments = {
        "[Strip 0] ...2x Double Espresso (Card *8821 — K. Rao)...",
        "[Strip 1] ...Signature: Chair Auth #00-A / Drop at Lab 302.",
        "[Strip 2] NIGHT OWL CAFÉ — 10:15 PM TIMESTAMP...",
        "[Strip 3] ...COURIER ADDENDUM: 50mL Chloral-Sol Vial..."
    };
    receiptPz.expectedAnswer = "2,0,3,1";
    receiptPz.hintText = "Start with the Café header (2), then the Espresso line (0), Courier addendum (3), and Signature (1) -> 2,0,3,1.";
    receiptPz.timeLimitSeconds = 45;
    receiptPz.successText = "Reassembled receipt separates Kabir's 10:15 PM coffee from the Chair-authorized Chloral-Sol drop!";
    receiptPz.grantsEvidenceId = "ev_reconstructed_slip";
    receiptPz.logsNotebookId = "nb_fact_reconstructed_slip";

    ForensicPuzzle relayPz;
    relayPz.id = "pz_relay";
    relayPz.title = "Relay Script & Cipher Riddle";
    relayPz.type = "RELAY_CIPHER";
    relayPz.prompt =
        "Decode the tripped blackout script: combine Panel ID ('3B'), Switch Mode ('MAN'), and Blackout Minute ('1140') joined by hyphens.";
    relayPz.expectedAnswer = "3B-MAN-1140";
    relayPz.hintText = "Combine the three tokens with hyphens: 3B-MAN-1140.";
    relayPz.timeLimitSeconds = 50;
    relayPz.successText = "Relay cipher unlocked Vikram's hidden telemetry stream (Dead-Man's-Switch ready in Desktop Monitor)!";
    relayPz.grantsEvidenceId = "ev_relay_telemetry";
    relayPz.logsNotebookId = "nb_fact_telemetry";

    state.puzzles = {cctvPz, receiptPz, relayPz};

    // -------------------------------------------------------------------------
    // 5. Stage 3 & Twist Notebook Entries
    // -------------------------------------------------------------------------
    addNotebook(state, "nb_twist_memo", NotebookCategory::SUSPECT_CLAIM,
                "TWIST: Security Flagged Your Badge #ETH-07",
                "An anonymous dossier claims YOUR Ethics Badge #ETH-07 signed for Chemical Stores Order #409. Security Room access is suspended until cleared.",
                "Campus Security Alert");
    addNotebook(state, "nb_twist_photo", NotebookCategory::UNRESOLVED_QUESTION,
                "How Was Badge #ETH-07 Logged Near the Lab?",
                "Prove your whereabouts at 11:20–11:22 PM by finding your Northgate Turnstile Pass (Hostel) and Courtyard Eduroam Ping (Library).",
                "Anonymous Framing Dossier");
    addNotebook(state, "nb_twist_cleared", NotebookCategory::CONFIRMED_FACT,
                "CLEARED: Badge #ETH-07 Was Cloned",
                "Your 11:20 PM Hostel gate slip and 11:22 PM Library Wi-Fi ping prove you were across campus—someone cloned your credential.",
                "Alibi Verification");
    addNotebook(state, "nb_fact_cloning", NotebookCategory::CONFIRMED_FACT,
                "Desktop Escrow: Master #00-A Cloned ETH-07",
                "Encrypted escrow manifest proves Master Card #00-A generated the cloned ETH-07 token at 11:21 PM.",
                "Simulated Lab Workstation");
    addNotebook(state, "nb_fact_relay_logs", NotebookCategory::CONFIRMED_FACT,
                "Recovered Audit: Camera Cut Preceded Blackout",
                "Restored 'relay_audit_1140.bak' confirms Master #00-A silenced Camera 3B at 11:22 PM before Breaker 3B was tripped at 11:40 PM.",
                "Simulated Lab Workstation");
    addNotebook(state, "nb_fact_cctv_enhanced", NotebookCategory::CONFIRMED_FACT,
                "Enhanced CCTV: Raincoated Figure Wore Badge #00-A",
                "Brightness/contrast restoration exposed faculty lanyard '#00-A' on the 11:22 PM corridor figure.",
                "Forensic Bench — CCTV");
    addNotebook(state, "nb_fact_reconstructed_slip", NotebookCategory::CONFIRMED_FACT,
                "Reconstructed Slip: Two Separate Lab Deliveries",
                "Torn fragments confirm Kabir's 10:15 PM café order was separate from the Chair-authorized sedative courier drop.",
                "Forensic Bench — Document");
    addNotebook(state, "nb_fact_telemetry", NotebookCategory::CONFIRMED_FACT,
                "Telemetry Dead-Man's-Switch Decoded",
                "Vikram embedded a 60-second carrier broadcast inside the lab telemetry stream.",
                "Forensic Bench — Relay Cipher");
}

} // namespace Stage3CaseData
