// Client-side UI selection state (zero game logic).
const UiState = {
  state: null,
  prevState: null,
  activeTab: "room", // room | map | suspects | evidence | board | forensics | notebook
  selectedEvidenceId: "",
  compareIdA: "",
  compareIdB: "",
  notebookFilter: "ALL",
  notebookSearch: "",
  boardPinA: "",
  boardPinB: "",
  confrontSuspectId: "",
  confrontStatementId: "",
  confrontEvidenceId: "",
  desktopTab: "emails",
  cctvBrightness: 45,
  cctvContrast: 45,
  receiptOrder: [],
  activeModal: null, // saves | settings | controls | credits | confront | credit_log | desktop | clear_name | accuse
  inspection: null,  // { title, text, ok, evidence }
  highlightHotspots: false,
  flashlight: false,
  dialogueLog: [],
  showDialogueLog: false,
  lastTypedKey: "",
  lastViewKey: "",
  seen: { evidence: 0, notebook: 0, board: 0, suspects: 0, forensics: 0 },
  accuse: { step: 0, culprit: "", motive: "", timeline: "", evidence: [] },
  hintsOn: true
};

try {
  UiState.hintsOn = localStorage.getItem("ah_hints") !== "off";
} catch (e) { /* storage unavailable */ }

function escapeHtml(str) {
  return String(str === undefined || str === null ? "" : str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

function clamp(v, lo, hi) { return Math.max(lo, Math.min(hi, v)); }
