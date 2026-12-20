// All modal dialogs: saves, settings, help, credits ledger, confrontation, alibi, accusation.
const RenderModals = {
  header(title, icon) {
    return `<div class="modal-header"><h2>${icon ? Icon.svg(icon, 22) : ""} ${title}</h2><button id="modal-close" class="icon-btn small" aria-label="Close">${Icon.svg("close", 16)}</button></div>`;
  },

  render(root, type, state) {
    const fn = this["m_" + type];
    if (fn) fn.call(this, root, state);
    const closeBtn = document.getElementById("modal-close");
    if (closeBtn) closeBtn.onclick = () => App.closeModal();
  },

  // ---------- saves ----------
  m_saves(root, state) {
    const canSave = state.phase === "EXPLORING" || state.phase === "PAUSED";
    const slots = state.saves || [];
    root.innerHTML = `
      ${this.header("Save &amp; Load", "save")}
      <div class="stack">
        ${slots.map((s) => `
          <div class="save-slot ${s.exists ? "full" : ""}">
            <div class="slot-no">${s.slot}</div>
            <div class="slot-info">
              <strong>${s.exists ? "Investigation in progress" : "Empty slot"}</strong>
              ${s.exists
                ? `<small>${escapeHtml(s.savedAt)}</small>
                   <div class="chips"><span class="chip">${Icon.svg("clock", 13)}${escapeHtml(s.clockLabel)}</span><span class="chip">${Icon.svg("evidence", 13)}${s.evidenceCount} clues</span><span class="chip">${Icon.svg("coin", 13)}${s.credits} CR</span></div>`
                : `<small>No data saved here yet.</small>`}
            </div>
            <div class="slot-actions">
              ${canSave ? `<button class="btn btn-sm btn-primary" data-save="${s.slot}">Save</button>` : ""}
              <button class="btn btn-sm btn-cyan" data-load="${s.slot}" ${s.exists ? "" : "disabled"}>Load</button>
            </div>
          </div>`).join("")}
      </div>`;
    root.querySelectorAll("[data-save]").forEach((btn) => {
      btn.onclick = async () => {
        const res = await App.dispatch("/api/game/save", { slot: Number(btn.dataset.save) });
        Fx.toast({ kind: res && res.ok ? "clue" : "warn", icon: "save", title: res && res.ok ? "Game saved" : "Save failed", text: res ? res.message : "", ms: 2800 });
      };
    });
    root.querySelectorAll("[data-load]").forEach((btn) => {
      btn.onclick = async () => {
        App.closeModal();
        await Fx.curtain(() => App.dispatch("/api/game/load", { slot: Number(btn.dataset.load) }), 350);
      };
    });
  },

  // ---------- settings ----------
  m_settings(root, state) {
    const st = state.settings || { masterVolume: 80, musicVolume: 60, sfxVolume: 85, muted: false };
    const fxq = Fx.quality;
    const ts = Typewriter.speed;
    root.innerHTML = `
      ${this.header("Settings", "volume")}
      <div class="stack">
        <h4 class="set-h">Audio</h4>
        ${[["master", "Master volume", st.masterVolume], ["music", "Music &amp; ambience", st.musicVolume], ["sfx", "Sound effects", st.sfxVolume]].map(([id, label, v]) => `
          <div class="slider-row"><label>${label}</label><input id="set-${id}" type="range" min="0" max="100" value="${v}" /><span id="val-${id}" class="mono">${v}%</span></div>`).join("")}
        <label class="check-row"><input id="set-muted" type="checkbox" ${st.muted ? "checked" : ""} /><span>Mute all audio</span></label>

        <h4 class="set-h">Visuals &amp; comfort</h4>
        <div class="seg" id="seg-fx"><span>Weather &amp; effects</span>
          <button data-v="full" class="${fxq === "full" ? "on" : ""}">Full</button><button data-v="reduced" class="${fxq === "reduced" ? "on" : ""}">Reduced</button></div>
        <div class="seg" id="seg-type"><span>Text speed</span>
          <button data-v="32" class="${ts >= 28 ? "on" : ""}">Slow</button><button data-v="17" class="${ts > 0 && ts < 28 ? "on" : ""}">Normal</button><button data-v="0" class="${ts === 0 ? "on" : ""}">Instant</button></div>
        <div class="seg" id="seg-hints"><span>Next-step hints</span>
          <button data-v="on" class="${UiState.hintsOn ? "on" : ""}">On</button><button data-v="off" class="${UiState.hintsOn ? "" : "on"}">Off</button></div>

        <div class="row" style="justify-content: space-between; margin-top: 8px;">
          <button id="btn-replay-tour" class="btn btn-ghost btn-sm"><i data-icon="help"></i> Replay tutorial</button>
          <button id="btn-save-settings" class="btn btn-primary">Save settings</button>
        </div>
      </div>`;
    ["master", "music", "sfx"].forEach((id) => {
      document.getElementById("set-" + id).oninput = () => {
        document.getElementById("val-" + id).textContent = document.getElementById("set-" + id).value + "%";
      };
    });
    const seg = (id, fn) => document.querySelectorAll(`#${id} button`).forEach((b) => {
      b.onclick = () => { document.querySelectorAll(`#${id} button`).forEach((x) => x.classList.remove("on")); b.classList.add("on"); fn(b.dataset.v); };
    });
    seg("seg-fx", (v) => Fx.setQuality(v));
    seg("seg-type", (v) => { Typewriter.speed = Number(v); try { localStorage.setItem("ah_type_speed", v); } catch (e) { /* ignore */ } });
    seg("seg-hints", (v) => { UiState.hintsOn = v === "on"; try { localStorage.setItem("ah_hints", v); } catch (e) { /* ignore */ } });
    document.getElementById("btn-replay-tour").onclick = () => {
      if (state.phase !== "EXPLORING") { Fx.toast({ kind: "info", icon: "help", title: "Start an investigation first", text: "The tour highlights the in-game interface." }); return; }
      App.closeModal(); Tutorial.start();
    };
    document.getElementById("btn-save-settings").onclick = async () => {
      await App.dispatch("/api/settings", {
        masterVolume: Number(document.getElementById("set-master").value),
        musicVolume: Number(document.getElementById("set-music").value),
        sfxVolume: Number(document.getElementById("set-sfx").value),
        muted: document.getElementById("set-muted").checked
      });
      App.closeModal();
    };
  },

  // ---------- how to play ----------
  m_controls(root) {
    const keys = [["1 – 7", "Switch tabs"], ["H", "Highlight hotspots"], ["F", "Flashlight mode"], ["C", "Confront a suspect"], ["M / N / E", "Map / Notebook / Evidence"], ["1 – 9", "Choose dialogue option"], ["Space", "Skip typing / continue"], ["Esc", "Close / pause"], ["?", "Replay tutorial"]];
    const steps = [
      ["room", "Examine the room", "Click glowing rings to inspect objects, unlock compartments and collect clues."],
      ["people", "Question suspects", "Talk in person or via the Suspects tab. New clues unlock sharper questions."],
      ["bolt", "Confront with proof", "Pair a recorded statement with contradicting evidence — wrong guesses cost credits."],
      ["notebook", "Trust the notebook", "Facts, claims and theories are kept apart. Never confuse what was said with what happened."],
      ["board", "Connect the dots", "Link clues on the deduction board, then press Accuse when you are sure."]
    ];
    root.innerHTML = `
      ${this.header("How to play", "keyboard")}
      <div class="howto">
        ${steps.map(([ico, h, t], i) => `<div class="how-step"><span class="how-n">${i + 1}</span><span class="how-ico">${Icon.svg(ico, 22)}</span><div><b>${h}</b><p>${t}</p></div></div>`).join("")}
      </div>
      <h4 class="set-h">Keyboard shortcuts</h4>
      <div class="keys">${keys.map(([k, d]) => `<div><kbd>${k}</kbd><span>${d}</span></div>`).join("")}</div>
      <p class="muted" style="font-size:0.82rem; margin-top:12px;">Progress is stored in up to 3 local JSON saves in the <code>saves/</code> folder.</p>`;
  },

  m_credits(root) {
    root.innerHTML = `
      ${this.header("Credits", "star")}
      <div class="credits-roll">
        <h3 class="serif amber">Ashen Hours</h3>
        <p><em>Case of the Midnight Lab</em></p>
        <p class="muted">A single-player offline psychological mystery.</p>
        <hr />
        <p><b>Game engine, logic, evidence, dialogue, saves</b><br/>Modular C++17 backend</p>
        <p><b>Local HTTP server</b><br/>Winsock2 / POSIX sockets</p>
        <p><b>Interface &amp; atmosphere</b><br/>HTML · CSS · JavaScript · hand-authored SVG art<br/>Procedural Web Audio (no downloads)</p>
        <hr />
        <p class="muted">Every character, event and institution is fictional.</p>
      </div>`;
  },

  // ---------- credits ledger ----------
  m_credit_log(root, state) {
    const log = (state.creditLog || []).slice().reverse();
    root.innerHTML = `
      ${this.header("Credits ledger", "coin")}
      <div class="balance"><span class="muted">Current balance</span><strong class="mono amber">${state.credits ?? 0} CR</strong></div>
      <div class="ledger">
        ${log.length === 0 ? `<p class="muted">No transactions yet.</p>` : log.map((tx) => `
          <div class="tx ${tx.delta >= 0 ? "plus" : "minus"}">
            <span class="tx-amt mono">${tx.delta >= 0 ? "+" : ""}${tx.delta}</span>
            <div><span>${escapeHtml(tx.reason)}</span><small class="mono">${escapeHtml(tx.timeLabel)} • balance ${tx.balanceAfter}</small></div>
          </div>`).join("")}
      </div>`;
  },

  // ---------- confrontation ----------
  m_confront(root, state) {
    const suspects = (state.suspects || []).filter((s) => s.available);
    const statements = state.recordedStatements || [];
    const evidence = state.evidence || [];
    if (!UiState.confrontSuspectId && suspects.length > 0) UiState.confrontSuspectId = state.activeSuspectId || suspects[0].id;
    const targetId = UiState.confrontSuspectId;
    const target = suspects.find((s) => s.id === targetId);
    const outcome = state.lastConfrontationOutcome;
    const meta = {
      correct: ["good", "CONTRADICTION PROVEN  +15 CR", "check"],
      insufficient: ["meh", "INSUFFICIENT PROOF  0 CR", "alert"],
      irrelevant: ["bad", "IRRELEVANT  −10 CR", "close"],
      already_used: ["meh", "ALREADY USED", "alert"]
    }[outcome];

    root.innerHTML = `
      ${this.header("Evidence confrontation", "bolt")}
      <p class="muted" style="font-size:0.86rem; margin-bottom:12px;">Pick who you are challenging, the statement that might be a lie, and the evidence that contradicts it. You can play another suspect’s quote too.</p>

      <div class="conf-grid">
        <div class="conf-col">
          <span class="stat-label">1 • WHO</span>
          <div class="conf-people">
            ${suspects.map((s) => `
              <button class="conf-person ${s.id === targetId ? "on" : ""}" data-sus="${escapeHtml(s.id)}">
                <img src="${escapeHtml(s.portraitAsset)}" alt="" /><span><b>${escapeHtml(s.name)}</b><small>${escapeHtml(s.currentEmotion || "Composed")}</small></span>
              </button>`).join("") || `<p class="muted">Nobody is available right now.</p>`}
          </div>
        </div>
        <div class="conf-col">
          <span class="stat-label">2 • STATEMENT</span>
          <div class="conf-list">
            ${statements.length === 0 ? `<p class="muted">No statements recorded yet. Interview suspects first.</p>` : statements.map((st) => `
              <button class="conf-quote ${UiState.confrontStatementId === st.id ? "on" : ""}" data-stmt="${escapeHtml(st.id)}">
                <small>${st.suspectId === targetId ? "THEIR OWN WORDS" : "CROSS-QUOTE • " + escapeHtml(st.suspectName)}</small>
                “${escapeHtml(st.quote)}”
              </button>`).join("")}
          </div>
        </div>
        <div class="conf-col">
          <span class="stat-label">3 • EVIDENCE</span>
          <div class="conf-list">
            ${evidence.length === 0 ? `<p class="muted">No evidence discovered yet.</p>` : evidence.map((ev) => `
              <button class="conf-ev ${UiState.confrontEvidenceId === ev.id ? "on" : ""}" data-evid="${escapeHtml(ev.id)}">
                ${Icon.svg(RenderNotebook.catIcon(ev.categoryLabel), 18)}<span><b>${escapeHtml(ev.name)}</b><small>${escapeHtml(ev.quality)}</small></span>
              </button>`).join("")}
          </div>
        </div>
      </div>

      <div class="conf-foot">
        <span class="muted">${target ? escapeHtml(target.name) : "—"}</span>
        <button id="btn-submit-confront" class="btn btn-primary btn-lg" ${statements.length && evidence.length && UiState.confrontStatementId && UiState.confrontEvidenceId && targetId ? "" : "disabled"}><i data-icon="bolt"></i> Present evidence</button>
      </div>

      ${state.lastConfrontationText ? `
        <div class="outcome ${meta ? meta[0] : "meh"}">
          ${meta ? `<div class="outcome-badge">${Icon.svg(meta[2], 16)} ${meta[1]}</div>` : ""}
          <p>${escapeHtml(state.lastConfrontationText)}</p>
        </div>` : ""}`;

    root.querySelectorAll("[data-sus]").forEach((b) => { b.onclick = () => { UiState.confrontSuspectId = b.dataset.sus; this.m_confront(root, UiState.state); Icon.hydrate(root); document.getElementById("modal-close").onclick = () => App.closeModal(); }; });
    root.querySelectorAll("[data-stmt]").forEach((b) => { b.onclick = () => { UiState.confrontStatementId = b.dataset.stmt; this.m_confront(root, UiState.state); Icon.hydrate(root); document.getElementById("modal-close").onclick = () => App.closeModal(); }; });
    root.querySelectorAll("[data-evid]").forEach((b) => { b.onclick = () => { UiState.confrontEvidenceId = b.dataset.evid; this.m_confront(root, UiState.state); Icon.hydrate(root); document.getElementById("modal-close").onclick = () => App.closeModal(); }; });
    const sub = document.getElementById("btn-submit-confront");
    if (sub) sub.onclick = async () => {
      const res = await App.dispatch("/api/confrontation/present", {
        targetSuspectId: UiState.confrontSuspectId,
        statementId: UiState.confrontStatementId,
        evidenceId: UiState.confrontEvidenceId
      });
      const o = UiState.state.lastConfrontationOutcome;
      if (o === "correct") { Fx.flash("rgba(98,208,195,0.35)"); AudioSys.playSuccess(); Fx.burst(window.innerWidth / 2, window.innerHeight / 2, "98, 208, 195", 50); }
      else if (res) { Fx.shake(document.getElementById("modal-content")); }
    };
  },

  // ---------- clear your name ----------
  m_clear_name(root, state) {
    const evidence = state.evidence || [];
    root.innerHTML = `
      ${this.header("<span class='crimson'>Clear your name — Badge #ETH-07</span>", "alert")}
      <p class="muted" style="font-size:0.88rem; margin-bottom:12px;">Security suspended your access over a cloned badge signature at 11:22 PM. Tick the evidence that proves you were somewhere else:</p>
      <div class="check-list">
        ${evidence.length === 0 ? `<p class="muted">You have no evidence yet.</p>` : evidence.map((ev) => `
          <label class="check-card"><input type="checkbox" class="alibi-chk" value="${escapeHtml(ev.id)}" />
            <span>${Icon.svg(RenderNotebook.catIcon(ev.categoryLabel), 18)}<b>${escapeHtml(ev.name)}</b><small>${escapeHtml(ev.shortSummary)}</small></span></label>`).join("")}
      </div>
      <button id="btn-submit-alibi" class="btn btn-primary btn-lg" style="margin-top:14px; width:100%;">Submit alibi proof (+25 CR)</button>`;
    document.getElementById("btn-submit-alibi").onclick = async () => {
      const ids = Array.from(root.querySelectorAll(".alibi-chk:checked")).map((c) => c.value);
      const res = await App.dispatch("/api/twist/clear-name", { evidenceIds: ids });
      if (res && res.ok) App.closeModal();
      else Fx.shake(document.getElementById("modal-content"));
    };
  },

  // ---------- accusation wizard ----------
  motives: [
    ["grant_fraud", "Concealing Subject 07 data fraud to save the ₹4.5 Cr grant"],
    ["academic_rivalry", "A personal co-author credit dispute"],
    ["blackmail_theft", "Hardware theft and thesis blackmail"],
    ["coverup_orders", "Covering up an accidental solvent leak"]
  ],
  timelines: [
    ["tl_nair_elena_conspiracy", "Elena disabled the exhaust at 10:55 PM; Nair cut Camera 3B via #00-A at 11:22 PM, dosed Vikram and staged the 11:40 PM blackout."],
    ["tl_kabir_solo", "Kabir acted alone during his 11:12 PM entry to steal the drive."],
    ["tl_mira_burn", "Mira slipped a burn order from the Library and silenced Vikram at 8 PM."],
    ["tl_accident", "Vikram suffered an accidental solvent overdose during a grid surge."]
  ],

  m_accuse(root, state) {
    const a = UiState.accuse;
    const suspects = state.suspects || [];
    const evidence = state.evidence || [];
    const steps = ["Culprit", "Motive", "Incident", "Evidence", "Confirm"];
    const sName = (id) => (suspects.find((s) => s.id === id) || {}).name || "—";

    let body = "";
    if (a.step === 0) {
      body = `<div class="acc-cards">${suspects.map((s) => `
        <button class="acc-person ${a.culprit === s.id ? "on" : ""}" data-pick="culprit:${escapeHtml(s.id)}">
          <img src="${escapeHtml(s.portraitAsset)}" alt="" /><b>${escapeHtml(s.name)}</b><small>${escapeHtml(s.role)}</small></button>`).join("")}</div>`;
    } else if (a.step === 1) {
      body = `<div class="acc-list">${this.motives.map(([id, t]) => `<button class="acc-opt ${a.motive === id ? "on" : ""}" data-pick="motive:${id}">${t}</button>`).join("")}</div>`;
    } else if (a.step === 2) {
      body = `<div class="acc-list">${this.timelines.map(([id, t]) => `<button class="acc-opt ${a.timeline === id ? "on" : ""}" data-pick="timeline:${id}">${t}</button>`).join("")}</div>`;
    } else if (a.step === 3) {
      body = `<p class="muted" style="font-size:0.84rem; margin-bottom:8px;">Select the evidence that supports your theory (${a.evidence.length} chosen).</p>
        <div class="check-list">${evidence.map((ev) => `
          <label class="check-card"><input type="checkbox" data-evchk="${escapeHtml(ev.id)}" ${a.evidence.includes(ev.id) ? "checked" : ""} />
            <span>${Icon.svg(RenderNotebook.catIcon(ev.categoryLabel), 18)}<b>${escapeHtml(ev.name)}</b><small>${escapeHtml(ev.quality)}</small></span></label>`).join("")}</div>`;
    } else {
      const mot = (this.motives.find((m) => m[0] === a.motive) || [])[1] || "—";
      const tl = (this.timelines.find((m) => m[0] === a.timeline) || [])[1] || "—";
      body = `
        <div class="paper verdict">
          <h3 class="paper-h">Your final explanation</h3>
          <p><b>Culprit:</b> ${escapeHtml(sName(a.culprit))}</p>
          <p><b>Motive:</b> ${escapeHtml(mot)}</p>
          <p><b>Reconstruction:</b> ${escapeHtml(tl)}</p>
          <p><b>Evidence:</b> ${a.evidence.length ? a.evidence.map((id) => escapeHtml((evidence.find((e) => e.id === id) || {}).name || id)).join(", ") : "none selected"}</p>
        </div>
        <p class="muted" style="font-size:0.82rem; margin-top:10px;">This cannot be undone. A wrong accusation costs credits and changes the ending.</p>`;
    }

    const canNext = (a.step === 0 && a.culprit) || (a.step === 1 && a.motive) || (a.step === 2 && a.timeline) || a.step === 3;

    root.innerHTML = `
      ${this.header("Final accusation", "gavel")}
      ${state.playerFramed && !state.playerCleared ? `<div class="result-note bad">${Icon.svg("alert", 18)}<span><b>Warning:</b> you are still framed. Accusing before clearing Badge #ETH-07 leads to dismissal.</span></div>` : ""}
      <ol class="stepper">${steps.map((s, i) => `<li class="${i === a.step ? "on" : (i < a.step ? "done" : "")}"><span>${i < a.step ? "✓" : i + 1}</span>${s}</li>`).join("")}</ol>
      <div class="acc-body">${body}</div>
      <div class="row" style="justify-content: space-between; margin-top:14px;">
        <button id="acc-back" class="btn" ${a.step === 0 ? "disabled" : ""}>Back</button>
        ${a.step < 4
          ? `<button id="acc-next" class="btn btn-primary" ${canNext ? "" : "disabled"}>Next</button>`
          : `<button id="acc-submit" class="btn btn-danger btn-lg"><i data-icon="gavel"></i> Submit accusation</button>`}
      </div>`;

    const redo = () => { this.m_accuse(root, UiState.state); Icon.hydrate(root); document.getElementById("modal-close").onclick = () => App.closeModal(); };
    root.querySelectorAll("[data-pick]").forEach((b) => {
      b.onclick = () => { const [k, v] = b.dataset.pick.split(":"); a[k] = v; AudioSys.playClick(); redo(); };
    });
    root.querySelectorAll("[data-evchk]").forEach((c) => {
      c.onchange = () => { const id = c.dataset.evchk; a.evidence = c.checked ? [...a.evidence, id] : a.evidence.filter((x) => x !== id); redo(); };
    });
    document.getElementById("acc-back").onclick = () => { a.step = Math.max(0, a.step - 1); redo(); };
    const nx = document.getElementById("acc-next");
    if (nx) nx.onclick = () => { a.step += 1; AudioSys.playClick(); redo(); };
    const sub = document.getElementById("acc-submit");
    if (sub) sub.onclick = async () => {
      Fx.flash("rgba(255,255,255,0.5)");
      const res = await App.dispatch("/api/game/accuse", { culpritId: a.culprit, motiveId: a.motive, timelineChoiceId: a.timeline, evidenceIds: a.evidence });
      if (res && res.ok) App.closeModal();
    };
  }
};
