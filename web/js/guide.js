// Presentation helpers that watch backend state changes and turn them into
// visual feedback (toasts, bursts, flashes) plus contextual "what next?" hints.
// No game rules live here: the C++ backend remains the single source of truth.

const Feedback = {
  process(prev, next, endpoint) {
    if (!prev || !next) return;

    // ---- new evidence ----
    const prevIds = new Set((prev.evidence || []).map((e) => e.id));
    const fresh = (next.evidence || []).filter((e) => !prevIds.has(e.id));
    fresh.forEach((e) => {
      Fx.toast({ kind: "clue", icon: "evidence", title: "New clue: " + e.name, text: e.shortSummary, ms: 5600 });
    });
    if (fresh.length) {
      Fx.flash("rgba(255, 210, 127, 0.22)");
      const el = UiState.lastClickEl;
      if (el && document.body.contains(el)) Fx.burstAtElement(el, "255, 210, 127", 34);
    }

    // ---- credits ----
    const dc = (next.credits || 0) - (prev.credits || 0);
    if (dc !== 0 && prev.phase !== "MAIN_MENU" && next.phase === "EXPLORING") {
      const last = (next.creditLog || []).slice(-1)[0];
      Fx.toast({
        kind: dc > 0 ? "credit" : "penalty",
        icon: "coin",
        title: (dc > 0 ? "+" : "") + dc + " credits",
        text: last ? last.reason : "",
        ms: 3800
      });
      const chip = document.getElementById("btn-credits-log");
      if (chip) {
        chip.classList.remove("bump");
        void chip.offsetWidth;
        chip.classList.add("bump");
      }
    }

    // ---- notebook ----
    const nbDelta = (next.notebookEntries || []).length - (prev.notebookEntries || []).length;
    if (nbDelta > 0 && next.phase === "EXPLORING") {
      Fx.toast({ kind: "notebook", icon: "notebook", title: "Notebook updated", text: nbDelta + (nbDelta === 1 ? " new entry" : " new entries") + " recorded automatically.", ms: 3200 });
      AudioSys.playPaper();
    }

    // ---- locations ----
    const prevLoc = {};
    (prev.locations || []).forEach((l) => { prevLoc[l.id] = l; });
    (next.locations || []).forEach((l) => {
      const p = prevLoc[l.id];
      if (!p) return;
      if (l.unlocked && !p.unlocked) {
        Fx.toast({ kind: "unlock", icon: "unlock", title: "Location unlocked", text: l.name + " — open the Map to travel there.", ms: 6000 });
        AudioSys.playUnlock();
      } else if (!l.unlocked && p.unlocked) {
        Fx.toast({ kind: "warn", icon: "lock", title: "Location sealed", text: l.name + " is no longer accessible.", ms: 5000 });
      }
    });

    // ---- suspects ----
    const prevSus = {};
    (prev.suspects || []).forEach((s) => { prevSus[s.id] = s; });
    (next.suspects || []).forEach((s) => {
      const p = prevSus[s.id];
      if (p && s.available && !p.available) {
        Fx.toast({ kind: "unlock", icon: "people", title: s.name + " is now available", text: s.role, ms: 5000 });
      }
    });

    // ---- puzzles ----
    const prevPz = {};
    (prev.puzzles || []).forEach((p) => { prevPz[p.id] = p; });
    (next.puzzles || []).forEach((p) => {
      const o = prevPz[p.id];
      if (o && p.solved && !o.solved) {
        Fx.toast({ kind: "clue", icon: "flask", title: "Puzzle solved: " + p.title, text: p.successText, ms: 6000 });
        Fx.flash("rgba(98, 208, 195, 0.25)");
        AudioSys.playSuccess();
      }
    });

    // ---- board ----
    const dConn = (next.deductionConnections || []).length - (prev.deductionConnections || []).length;
    if (dConn > 0) {
      const c = next.deductionConnections[next.deductionConnections.length - 1];
      Fx.toast({
        kind: c.valid ? "clue" : "warn",
        icon: c.valid ? "board" : "alert",
        title: c.valid ? "Deduction confirmed" : "Unverified theory logged",
        text: c.title,
        ms: 4800
      });
    }

    // ---- twist ----
    if (next.playerFramed && !prev.playerFramed) {
      Fx.shake();
      Fx.flash("rgba(226, 85, 79, 0.45)");
      Fx.toast({ kind: "penalty", icon: "alert", title: "YOU ARE A SUSPECT", text: "Your badge #ETH-07 was flagged. Clear your name!", ms: 8000 });
    }
    if (next.playerCleared && !prev.playerCleared) {
      Fx.flash("rgba(98, 208, 195, 0.35)");
      Fx.toast({ kind: "clue", icon: "check", title: "Name cleared", text: "Security access restored.", ms: 5000 });
    }
  }
};

const Guide = {
  // Returns { text, label?, go? } describing a sensible next step, or null.
  nextHint(state) {
    if (!state || state.phase !== "EXPLORING") return null;
    const loc = (state.locations || []).find((l) => l.id === state.currentLocationId);

    if (state.activeDialogue) {
      return { text: "Pick a question, or use Confront to challenge them with a recorded statement + evidence. Keys 1–9 choose options." };
    }

    if (state.playerFramed && !state.playerCleared) {
      return {
        text: "You are being framed. Gather alibi proof, then press “Clear My Name”.",
        label: "Clear my name",
        go: () => App.openModal("clear_name")
      };
    }

    const open = loc ? (loc.hotspots || []).filter((h) => !h.inspected && !h.locked) : [];
    if (UiState.activeTab === "room" && open.length) {
      return { text: `Examine the ${open.length} remaining ${open.length === 1 ? "object" : "objects"} in this room — press H to highlight them.`, label: "Highlight", go: () => { UiState.highlightHotspots = true; App.render(); } };
    }

    const here = (state.suspects || []).filter((s) => s.available && s.currentLocationId === state.currentLocationId && !s.interviewed);
    if (here.length) {
      return { text: `${here[0].name} is here and hasn’t been interviewed yet.`, label: "Interview", go: () => App.dispatch("/api/dialogue/start", { suspectId: here[0].id }) };
    }

    const fresh = (state.locations || []).find((l) => l.unlocked && !l.visited && l.id !== state.currentLocationId);
    if (fresh) {
      return { text: `${fresh.name} is open and unexplored.`, label: "Go to map", go: () => { UiState.activeTab = "map"; App.render(); } };
    }

    const lockedCount = (loc ? (loc.hotspots || []).filter((h) => h.locked && !h.inspected).length : 0);
    if (lockedCount) {
      return { text: "Some objects here are locked — another clue elsewhere may open them." };
    }

    const sus = (state.suspects || []).find((s) => s.available && !s.interviewed);
    if (sus) {
      return { text: `${sus.name} hasn’t been questioned yet.`, label: "Suspects", go: () => { UiState.activeTab = "suspects"; App.render(); } };
    }

    if ((state.deductionConnections || []).length === 0 && (state.evidence || []).length >= 3) {
      return { text: "Link related clues on the Deduction Board to test your theories.", label: "Open board", go: () => { UiState.activeTab = "board"; App.render(); } };
    }

    if ((state.puzzles || []).some((p) => !p.solved)) {
      return { text: "The Forensics workbench has timed puzzles that unlock more evidence.", label: "Open forensics", go: () => { UiState.activeTab = "forensics"; App.render(); } };
    }

    const locked = (state.locations || []).some((l) => !l.unlocked);
    if (locked) {
      return { text: "Some wings open only as the night passes. Wait on the Map or keep questioning suspects.", label: "Open map", go: () => { UiState.activeTab = "map"; App.render(); } };
    }

    return { text: "When your theory is solid, press Accuse. Check the Notebook to separate facts from claims.", label: "Accuse", go: () => App.openModal("accuse") };
  }
};
