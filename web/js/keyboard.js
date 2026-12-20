// Keyboard shortcuts for faster play. Never fires while typing in a field.
const Keyboard = {
  tabs: ["room", "map", "suspects", "evidence", "board", "forensics", "notebook"],

  init() {
    window.addEventListener("keydown", (e) => this.onKey(e));
  },

  onKey(e) {
    const tag = (e.target && e.target.tagName) || "";
    const typing = tag === "INPUT" || tag === "TEXTAREA" || tag === "SELECT" || (e.target && e.target.isContentEditable);
    if (e.ctrlKey || e.metaKey || e.altKey) return;
    const state = UiState.state;
    if (!state) return;
    const k = e.key;

    if (Tutorial.isOpen()) {
      if (k === "Escape") Tutorial.end();
      if (k === "Enter" || k === "ArrowRight") document.getElementById("tut-next")?.click();
      return;
    }

    if (k === "Escape") {
      if (UiState.activeModal) { App.closeModal(); return; }
      if (UiState.inspection) { UiState.inspection = null; App.render(); return; }
      if (state.phase === "EXPLORING" && state.activeDialogue) { App.dispatch("/api/dialogue/close", {}); return; }
      if (state.phase === "EXPLORING") { App.dispatch("/api/game/pause", { paused: true }); return; }
      if (state.phase === "PAUSED") { App.dispatch("/api/game/pause", { paused: false }); return; }
      return;
    }
    if (typing) return;

    if (k === " " || k === "Enter") {
      if (Typewriter.skip()) { e.preventDefault(); return; }
      if (state.phase === "INTRO") {
        e.preventDefault();
        document.getElementById("btn-next-intro")?.click();
      }
      return;
    }

    if (state.phase !== "EXPLORING" || UiState.activeModal) return;

    // dialogue: number keys choose an option
    if (state.activeDialogue) {
      if (/^[1-9]$/.test(k)) {
        const btns = document.querySelectorAll("[data-choice]");
        const b = btns[Number(k) - 1];
        if (b) b.click();
      } else if (k.toLowerCase() === "c") {
        App.openModal("confront");
      }
      return;
    }

    if (/^[1-7]$/.test(k)) {
      UiState.activeTab = this.tabs[Number(k) - 1];
      AudioSys.playClick();
      App.render();
      return;
    }
    const lower = k.toLowerCase();
    if (lower === "h") { UiState.highlightHotspots = !UiState.highlightHotspots; AudioSys.playClick(); App.render(); }
    else if (lower === "f") { UiState.flashlight = !UiState.flashlight; AudioSys.playClick(); App.render(); }
    else if (lower === "m") { UiState.activeTab = "map"; App.render(); }
    else if (lower === "n") { UiState.activeTab = "notebook"; App.render(); }
    else if (lower === "e") { UiState.activeTab = "evidence"; App.render(); }
    else if (lower === "c") { App.openModal("confront"); }
    else if (k === "?" || lower === "/") { Tutorial.start(); }
  }
};
