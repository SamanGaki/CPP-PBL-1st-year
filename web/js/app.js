const App = {
  async init() {
    Typewriter.loadSpeed();
    Fx.init();
    Keyboard.init();
    this.bindHud();
    Icon.hydrate();
    document.getElementById("btn-help").innerHTML = Icon.svg("help", 20);
    document.getElementById("btn-pause").innerHTML = Icon.svg("pause", 20);
    document.getElementById("hud-credits-icon").innerHTML = Icon.svg("coin", 22);
    const res = await Api.get("/api/state");
    if (res && res.state) {
      UiState.state = res.state;
      AudioSys.applySettings(res.state.settings);
      this.render();
    }
    // first user gesture unlocks audio
    const unlock = () => { AudioSys.startAmbience(); window.removeEventListener("pointerdown", unlock); };
    window.addEventListener("pointerdown", unlock);
    // track the last clicked element so clue bursts appear where the player clicked
    document.addEventListener("pointerdown", (e) => { UiState.lastClickEl = e.target.closest("button") || e.target; }, true);
    document.addEventListener("pointerover", (e) => {
      const b = e.target.closest && e.target.closest(".btn, .tab-btn, .hotspot, .map-pin, .choice-btn");
      if (b && b !== this._hoverEl) { this._hoverEl = b; AudioSys.playHover(); }
    });
  },

  bindHud() {
    document.querySelectorAll(".tab-btn").forEach((btn) => {
      btn.onclick = () => {
        AudioSys.playClick();
        UiState.activeTab = btn.dataset.tab;
        this.render();
      };
    });

    document.getElementById("btn-open-save").onclick = () => this.openModal("saves");
    document.getElementById("btn-open-desktop").onclick = () =>
      this.dispatch("/api/desktop/open", {}).then(() => this.openModal("desktop"));
    document.getElementById("btn-open-confront").onclick = () => this.openModal("confront");
    document.getElementById("btn-open-accuse").onclick = () => { UiState.accuse = { step: 0, culprit: "", motive: "", timeline: "", evidence: [] }; this.openModal("accuse"); };
    document.getElementById("btn-clear-name").onclick = () => this.openModal("clear_name");
    document.getElementById("btn-credits-log").onclick = () => this.openModal("credit_log");
    document.getElementById("btn-pause").onclick = () => this.dispatch("/api/game/pause", { paused: true });
    document.getElementById("btn-help").onclick = () => Tutorial.start();
    document.getElementById("modal-backdrop").onclick = (e) => {
      if (e.target.id === "modal-backdrop") this.closeModal();
    };
  },

  async dispatch(endpoint, payload = {}, startAudio = false) {
    if (startAudio) AudioSys.startAmbience();
    const prev = UiState.state;
    const prevPhase = prev ? prev.phase : "MAIN_MENU";
    const res = await Api.post(endpoint, payload);

    if (res && res.state) {
      UiState.prevState = prev;
      UiState.state = res.state;
      const next = res.state;
      AudioSys.applySettings(next.settings);

      // ---- sound ----
      const prevClues = prev ? prev.discoveredEvidenceCount : 0;
      const prevTwist = prev ? prev.playerFramed : false;
      if (next.phase === "ENDED" && prevPhase !== "ENDED") {
        AudioSys.playEnding(next.ending?.score?.rankLetter);
      } else if (next.playerFramed && !prevTwist) {
        AudioSys.playTwist();
      } else if (next.discoveredEvidenceCount > prevClues) {
        AudioSys.playClue();
      } else if (!res.ok) {
        AudioSys.playWrong();
      } else {
        AudioSys.playClick();
      }

      // ---- inspection panel after a hotspot click ----
      if (endpoint === "/api/hotspot/inspect") {
        const loc = (prev?.locations || []).find((l) => l.id === prev.currentLocationId);
        const hs = loc ? (loc.hotspots || []).find((h) => h.id === payload.hotspotId) : null;
        const prevIds = new Set((prev?.evidence || []).map((e) => e.id));
        const found = (next.evidence || []).filter((e) => !prevIds.has(e.id));
        UiState.inspection = {
          ok: res.ok,
          title: hs ? hs.name : "Inspection",
          text: (res.message || next.lastFeedback || "").replace(/\s*\[Evidence Added[^\]]*\]/, "").replace(/\s*\[New Location Unlocked[^\]]*\]/, ""),
          evidence: found
        };
        AudioSys.playPaper();
      } else if (endpoint === "/api/location/enter" && res.ok) {
        AudioSys.playDoor();
      }

      Feedback.process(prev, next, endpoint);

      // ---- dialogue transcript ----
      if (endpoint === "/api/dialogue/start") UiState.dialogueLog = [];
      if (endpoint === "/api/dialogue/choose") {
        const btn = (prev?.activeDialogue?.choices || []).find((c) => c.id === payload.choiceId);
        if (btn) {
          UiState.dialogueLog.push({ who: "You", text: btn.text });
        }
        if (prev?.activeDialogue) UiState.dialogueLog.push({ who: prev.activeDialogue.speakerName, text: prev.activeDialogue.text });
      }

      if (UiState.activeModal) {
        RenderMenu.renderModal(document.getElementById("modal-content"), UiState.activeModal, UiState.state);
      }
      this.render();
    }
    return res;
  },

  async exitGame() {
    const res = await Api.post("/api/game/exit", {});
    document.getElementById("main-stage").innerHTML = `
      <div class="menu-screen">
        <section class="panel menu-card">
          <h2 class="serif amber">Server Stopped</h2>
          <p class="muted" style="margin-top:10px;">${escapeHtml(res.message || "You may close this tab.")}</p>
        </section>
      </div>
    `;
  },

  // Travel to a location with a fade + title card
  async travel(locId) {
    const loc = (UiState.state.locations || []).find((l) => l.id === locId);
    if (!loc) return;
    if (!loc.unlocked) {
      Fx.toast({ kind: "warn", icon: "lock", title: loc.name + " is locked", text: loc.lockReason });
      AudioSys.playWrong();
      Fx.shake(document.getElementById("main-stage"));
      return;
    }
    if (loc.id === UiState.state.currentLocationId) {
      UiState.activeTab = "room";
      this.render();
      return;
    }
    let ok = false;
    await Fx.curtain(async () => {
      const res = await this.dispatch("/api/location/enter", { locationId: locId });
      ok = res && res.ok;
      if (ok) { UiState.activeTab = "room"; UiState.inspection = null; this.render(); }
    });
    if (ok) Fx.sceneCard(loc.name, loc.subtitle);
  },

  openModal(type) {
    AudioSys.playClick();
    UiState.activeModal = type;
    const backdrop = document.getElementById("modal-backdrop");
    const content = document.getElementById("modal-content");
    content.className = "modal-card" + ((type === "desktop" || type === "accuse" || type === "confront") ? " modal-wide" : "");
    backdrop.classList.remove("hidden");
    RenderMenu.renderModal(content, type, UiState.state);
    Icon.hydrate(content);
  },

  closeModal() {
    UiState.activeModal = null;
    RenderPuzzles.stopTimers();
    document.getElementById("modal-backdrop").classList.add("hidden");
  },

  mood(state) {
    if (state.phase === "MAIN_MENU" || state.phase === "INTRO") return "storm";
    if (state.phase === "ENDED") {
      const r = state.ending?.score?.rankLetter;
      return (r === "S" || r === "A" || r === "B") ? "embers" : "ash";
    }
    if (state.phase === "BRIEFING") return "dust";
    if (state.phase === "EXPLORING" && state.activeDialogue) return "dust";
    return "rain";
  },

  render() {
    const state = UiState.state;
    if (!state) return;

    const app = document.getElementById("app");
    app.dataset.phase = state.phase;
    Fx.setMood(this.mood(state));
    Typewriter.cancel();

    const hud = document.getElementById("hud-bar");
    const feedbackBar = document.getElementById("feedback-bar");
    const hintBar = document.getElementById("hint-bar");
    const stage = document.getElementById("main-stage");

    const isExploring = state.phase === "EXPLORING";
    hud.classList.toggle("hidden", !isExploring);
    feedbackBar.classList.toggle("hidden", !isExploring);
    document.getElementById("twist-banner").classList.toggle("hidden", !(isExploring && state.playerFramed && !state.playerCleared));

    // animate stage only when the "view" changes (not on every refresh)
    const viewKey = [state.phase, UiState.activeTab, state.currentLocationId, state.activeDialogue ? state.activeSuspectId : "", state.introStep].join("|");
    const changed = viewKey !== UiState.lastViewKey;
    UiState.lastViewKey = viewKey;
    stage.classList.toggle("view-enter", changed);

    if (isExploring) {
      const loc = (state.locations || []).find((l) => l.id === state.currentLocationId);
      document.getElementById("hud-location-name").textContent = loc ? loc.name : "Campus";
      document.getElementById("hud-location-sub").textContent = loc ? loc.subtitle : "";
      document.getElementById("hud-clock").textContent = state.clockLabel || "";
      document.getElementById("hud-credits").textContent = state.credits ?? 0;
      const found = state.discoveredEvidenceCount || 0;
      const total = state.totalEvidenceCount || 0;
      document.getElementById("hud-clues").textContent = `${found}/${total}`;
      const ring = document.getElementById("hud-clue-ring-fg");
      ring.style.strokeDashoffset = String(94.2 * (1 - (total ? found / total : 0)));
      document.getElementById("feedback-text").textContent = state.lastFeedback || "";

      // clock icon + night progression (clock starts 11:45 PM = 1425 min)
      const mins = state.campusTimeMinutes || 1425;
      const night = clamp((mins - 1425) / 240, 0, 1);
      document.getElementById("hud-night-bar").style.width = (night * 100).toFixed(1) + "%";
      document.getElementById("hud-clock-icon").innerHTML = Icon.svg(night > 0.5 ? "moon" : "clock", 22);
      document.body.style.setProperty("--night", night.toFixed(3));
      if (loc) AudioSys.setRoom(loc.id);

      const toastEl = document.getElementById("credit-toast");
      if (state.lastCreditToast) {
        toastEl.textContent = state.lastCreditToast;
        toastEl.classList.remove("hidden");
      } else {
        toastEl.classList.add("hidden");
      }

      document.querySelectorAll(".tab-btn").forEach((btn) => {
        btn.classList.toggle("active", btn.dataset.tab === UiState.activeTab);
      });
      this.updateBadges(state);

      // contextual hint
      const hint = UiState.hintsOn ? Guide.nextHint(state) : null;
      hintBar.classList.toggle("hidden", !hint);
      if (hint) {
        document.getElementById("hint-text").textContent = hint.text;
        const go = document.getElementById("hint-go");
        go.classList.toggle("hidden", !hint.go);
        go.textContent = hint.label || "";
        go.onclick = hint.go || null;
      }
    } else {
      hintBar.classList.add("hidden");
    }

    if (state.phase === "MAIN_MENU") {
      RenderMenu.renderMainMenu(stage, state);
    } else if (state.phase === "INTRO") {
      RenderMenu.renderIntro(stage, state);
    } else if (state.phase === "BRIEFING") {
      RenderMenu.renderBriefing(stage, state);
    } else if (state.phase === "PAUSED") {
      RenderMenu.renderPauseOverlay(stage);
    } else if (state.phase === "ENDED") {
      RenderPuzzles.renderEndingScreen(stage, state);
    } else if (state.phase === "EXPLORING") {
      if (state.activeDialogue) {
        RenderDialogue.renderActiveDialogue(stage, state);
      } else if (UiState.activeTab === "room") {
        RenderExplore.renderRoom(stage, state);
      } else if (UiState.activeTab === "map") {
        RenderExplore.renderCampusMap(stage, state);
      } else if (UiState.activeTab === "suspects") {
        RenderDialogue.renderSuspectsList(stage, state);
      } else if (UiState.activeTab === "evidence") {
        RenderNotebook.renderEvidence(stage, state);
      } else if (UiState.activeTab === "board") {
        RenderDeduction.renderBoard(stage, state);
      } else if (UiState.activeTab === "forensics") {
        RenderPuzzles.renderForensicLab(stage, state);
      } else if (UiState.activeTab === "notebook") {
        RenderNotebook.renderNotebook(stage, state);
      }
    }
    Icon.hydrate(stage);

    // first time in the field: offer the guided tour
    if (isExploring && !this._tourChecked) {
      this._tourChecked = true;
      if (Tutorial.shouldAutoStart()) setTimeout(() => Tutorial.start(), 700);
    }
  },

  // numeric badges on tabs show what changed since the player last looked
  updateBadges(state) {
    const counts = {
      evidence: (state.evidence || []).length,
      notebook: (state.notebookEntries || []).length,
      board: (state.deductionConnections || []).length,
      suspects: (state.suspects || []).filter((s) => s.available).length,
      forensics: (state.puzzles || []).filter((p) => p.solved).length
    };
    const seen = UiState.seen;
    if (!UiState.seenInit) { Object.assign(seen, counts); UiState.seenInit = true; }
    if (counts[UiState.activeTab] !== undefined) seen[UiState.activeTab] = counts[UiState.activeTab];
    document.querySelectorAll(".tab-btn").forEach((btn) => {
      const k = btn.dataset.tab;
      const badge = btn.querySelector(".tab-badge");
      if (!badge || counts[k] === undefined) return;
      const diff = counts[k] - (seen[k] || 0);
      badge.classList.toggle("hidden", diff <= 0);
      badge.textContent = diff > 0 ? "+" + diff : "";
    });
  }
};

window.addEventListener("DOMContentLoaded", () => App.init());
