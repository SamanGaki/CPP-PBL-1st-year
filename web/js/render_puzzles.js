const RenderPuzzles = {
  timerHandle: null,
  telemetryHandle: null,

  stopTimers() {
    if (this.timerHandle) { clearInterval(this.timerHandle); this.timerHandle = null; }
    if (this.telemetryHandle) { clearInterval(this.telemetryHandle); this.telemetryHandle = null; }
  },

  typeMeta: {
    CCTV_CONTRAST: { icon: "eye", label: "IMAGE ANALYSIS" },
    TORN_DOCUMENT: { icon: "doc", label: "DOCUMENT RECONSTRUCTION" },
    RELAY_CIPHER: { icon: "wave", label: "SIGNAL DECODING" }
  },

  renderForensicLab(stage, state) {
    this.stopTimers();
    const puzzles = state.puzzles || [];
    const solved = puzzles.filter((p) => p.solved).length;

    stage.innerHTML = `
      <section class="panel lab-panel">
        <div class="row" style="justify-content: space-between; margin-bottom: 14px;">
          <div>
            <h2 class="panel-title" style="margin-bottom:2px;"><i data-icon="flask"></i> Forensic Workbench <span class="count-chip">${solved}/${puzzles.length} solved</span></h2>
            <p class="muted" style="font-size:0.88rem;">
              Beat the timer for +20 CR. If it expires the puzzle stays open and a hint unlocks (−10 CR). Hints are never shown automatically.
            </p>
          </div>
          <button id="btn-launch-os" class="btn btn-cyan"><i data-icon="monitor"></i> Open Lab OS</button>
        </div>
        <div class="pz-grid">
          ${puzzles.map((pz) => this.renderPuzzleCard(pz)).join("")}
        </div>
      </section>
    `;

    document.getElementById("btn-launch-os").onclick = () => {
      App.dispatch("/api/desktop/open", {}).then(() => App.openModal("desktop"));
    };
    stage.querySelectorAll("[data-pz-start]").forEach((btn) => {
      btn.onclick = () => App.dispatch("/api/puzzle/start", { puzzleId: btn.dataset.pzStart });
    });
    stage.querySelectorAll("[data-pz-hint]").forEach((btn) => {
      btn.onclick = () => App.dispatch("/api/puzzle/hint", { puzzleId: btn.dataset.pzHint });
    });

    // Live CCTV preview
    const brSlider = document.getElementById("pz-cctv-bright");
    const ctSlider = document.getElementById("pz-cctv-contrast");
    const preview = document.getElementById("cctv-preview-box");
    const updateCctvPreview = () => {
      if (!brSlider || !ctSlider || !preview) return;
      const b = Number(brSlider.value);
      const c = Number(ctSlider.value);
      UiState.cctvBrightness = b;
      UiState.cctvContrast = c;
      document.getElementById("val-cctv-b").textContent = b + "%";
      document.getElementById("val-cctv-c").textContent = c + "%";
      preview.style.filter = `brightness(${b / 45}) contrast(${c / 45})`;
      const closeEnough = Math.abs(b - 75) <= 12 && Math.abs(c - 85) <= 12;
      const badgeEl = document.getElementById("cctv-hidden-badge");
      if (badgeEl) badgeEl.style.opacity = closeEnough ? "0.95" : "0.1";
    };
    if (brSlider && ctSlider) {
      brSlider.oninput = updateCctvPreview;
      ctSlider.oninput = updateCctvPreview;
      updateCctvPreview();
    }

    // Torn strips: click to add to the ordered tray
    const recInput = document.getElementById("pz-input-pz_receipt");
    const syncTray = () => {
      if (!recInput) return;
      recInput.value = UiState.receiptOrder.join(",");
      stage.querySelectorAll("[data-frag-idx]").forEach((b) => {
        const pos = UiState.receiptOrder.indexOf(b.dataset.fragIdx);
        b.classList.toggle("used", pos >= 0);
        const num = b.querySelector(".frag-num");
        if (num) num.textContent = pos >= 0 ? pos + 1 : "";
      });
    };
    stage.querySelectorAll("[data-frag-idx]").forEach((btn) => {
      btn.onclick = () => {
        AudioSys.playPaper();
        const idx = btn.dataset.fragIdx;
        const at = UiState.receiptOrder.indexOf(idx);
        if (at >= 0) UiState.receiptOrder.splice(at, 1);
        else UiState.receiptOrder.push(idx);
        syncTray();
      };
    });
    const clr = document.getElementById("btn-frag-clear");
    if (clr) clr.onclick = () => { UiState.receiptOrder = []; syncTray(); };
    if (recInput) {
      recInput.oninput = () => { UiState.receiptOrder = recInput.value.split(",").map((s) => s.trim()).filter(Boolean); syncTray(); };
      syncTray();
    }

    stage.querySelectorAll("[data-pz-submit]").forEach((btn) => {
      btn.onclick = () => {
        const id = btn.dataset.pzSubmit;
        if (id === "pz_cctv") {
          App.dispatch("/api/puzzle/submit", {
            puzzleId: id,
            brightness: Number(document.getElementById("pz-cctv-bright").value),
            contrast: Number(document.getElementById("pz-cctv-contrast").value),
            answer: ""
          });
        } else {
          const inp = document.getElementById(`pz-input-${id}`);
          App.dispatch("/api/puzzle/submit", { puzzleId: id, brightness: 0, contrast: 0, answer: inp ? inp.value : "" });
        }
      };
    });

    // display-only tick synced to the C++ countdown
    const activeTimers = puzzles.filter((p) => p.started && !p.solved && p.remainingSeconds > 0);
    if (activeTimers.length > 0) {
      this.timerHandle = setInterval(() => {
        let anyReachedZero = false;
        activeTimers.forEach((p) => {
          if (p.remainingSeconds > 0) {
            p.remainingSeconds -= 1;
            const el = document.getElementById(`pz-timer-${p.id}`);
            if (el) el.textContent = `${p.remainingSeconds}s`;
            const bar = document.getElementById(`pz-bar-${p.id}`);
            if (bar) bar.style.width = (p.remainingSeconds / p.timeLimitSeconds * 100) + "%";
            if (p.remainingSeconds <= 10 && el) el.classList.add("urgent");
            if (p.remainingSeconds === 0) anyReachedZero = true;
          }
        });
        if (anyReachedZero) { this.stopTimers(); App.render(); }
      }, 1000);
    }
  },

  renderPuzzleCard(pz) {
    const meta = this.typeMeta[pz.type] || { icon: "flask", label: "PUZZLE" };
    const expired = pz.started && !pz.solved && pz.remainingSeconds <= 0;
    const pct = pz.timeLimitSeconds ? Math.max(0, pz.remainingSeconds / pz.timeLimitSeconds * 100) : 0;
    const statusPill = pz.solved
      ? `<span class="pill pill-corroborating">SOLVED ${pz.solvedInTime ? "• IN TIME +20 CR" : "• +5 CR"}</span>`
      : pz.started
        ? (expired
            ? `<span class="pill pill-misleading">TIME’S UP — HINT AVAILABLE</span>`
            : `<span class="pill pill-key mono" id="pz-timer-${escapeHtml(pz.id)}">${pz.remainingSeconds}s</span>`)
        : `<span class="pill">READY • ${pz.timeLimitSeconds}s</span>`;

    let controlsHtml = "";
    if (!pz.started && !pz.solved) {
      controlsHtml = `<button class="btn btn-primary" data-pz-start="${escapeHtml(pz.id)}"><i data-icon="play"></i> Start timer (${pz.timeLimitSeconds}s)</button>`;
    } else if (!pz.solved) {
      if (pz.type === "CCTV_CONTRAST") {
        controlsHtml = `
          <div id="cctv-preview-box" class="cctv-preview">
            <div class="cctv-noise"></div>
            <div class="cctv-hud mono"><span><i class="rec"></i> REC</span><span>CORRIDOR CAM 3B</span><span>11:22 PM</span></div>
            <svg class="cctv-figure" viewBox="0 0 120 200" aria-hidden="true">
              <ellipse cx="60" cy="38" rx="20" ry="24" fill="#16222c"/>
              <path d="M20 200 C22 110 36 70 60 70 C84 70 98 110 100 200Z" fill="#101a22"/>
              <path d="M60 70 L60 200" stroke="#0a1118" stroke-width="3"/>
            </svg>
            <div id="cctv-hidden-badge" class="cctv-badge mono">LANYARD ID: #00-A</div>
            <div class="cctv-glare"></div>
          </div>
          <div class="slider-row"><label>Brightness</label><input id="pz-cctv-bright" type="range" min="10" max="100" value="${UiState.cctvBrightness}" /><span id="val-cctv-b" class="mono">${UiState.cctvBrightness}%</span></div>
          <div class="slider-row"><label>Contrast</label><input id="pz-cctv-contrast" type="range" min="10" max="100" value="${UiState.cctvContrast}" /><span id="val-cctv-c" class="mono">${UiState.cctvContrast}%</span></div>`;
      } else if (pz.type === "TORN_DOCUMENT") {
        controlsHtml = `
          <p class="muted" style="font-size:0.82rem; margin-bottom:6px;">Click strips in the order they should read, top to bottom. Click again to remove.</p>
          <div class="strips">
            ${(pz.fragments || []).map((f, idx) => `
              <button class="strip" data-frag-idx="${idx}" style="--rot:${((idx * 53) % 5) - 2}deg">
                <span class="frag-num"></span><span class="strip-text">${escapeHtml(f.replace(/^\[Strip \d+\]\s*/, ""))}</span>
              </button>`).join("")}
          </div>
          <div class="row" style="margin-top:8px;">
            <input id="pz-input-${escapeHtml(pz.id)}" class="field mono" style="flex:1" placeholder="Order, e.g. 2,0,3,1" />
            <button id="btn-frag-clear" class="btn btn-sm btn-ghost">Reset</button>
          </div>`;
      } else {
        controlsHtml = `
          <div class="wave" aria-hidden="true">${Array.from({ length: 36 }, (_, i) => `<i style="--i:${i}"></i>`).join("")}</div>
          <input id="pz-input-${escapeHtml(pz.id)}" class="field mono" placeholder="Enter decoded relay key (e.g. XX-XXX-0000)" />`;
      }

      controlsHtml += `
        <div class="row" style="margin-top:10px;">
          <button class="btn btn-primary" data-pz-submit="${escapeHtml(pz.id)}"><i data-icon="check"></i> Submit analysis</button>
          <button class="btn btn-danger" data-pz-hint="${escapeHtml(pz.id)}" ${expired ? "" : "disabled"} title="${expired ? "" : "Unlocks when the timer runs out"}">
            ${pz.hintUsed ? "View hint" : "Request hint (−10 CR)"}
          </button>
        </div>`;
    }

    return `
      <article class="pz-card ${pz.solved ? "solved" : ""} ${expired ? "expired" : ""}">
        <header>
          <span class="pz-ico">${Icon.svg(meta.icon, 22)}</span>
          <div><span class="stat-label">${meta.label}</span><strong>${escapeHtml(pz.title)}</strong></div>
          ${statusPill}
        </header>
        ${pz.started && !pz.solved ? `<div class="pz-timebar"><span id="pz-bar-${escapeHtml(pz.id)}" style="width:${pct}%"></span></div>` : ""}
        <p class="muted" style="font-size:0.88rem; margin-bottom: 10px;">${escapeHtml(pz.prompt)}</p>
        ${pz.hintUsed && pz.hintText ? `<div class="result-note meh">${Icon.svg("bulb", 18)}<span><b>Hint:</b> ${escapeHtml(pz.hintText)}</span></div>` : ""}
        ${pz.solved && pz.successText ? `<div class="result-note good">${Icon.svg("check", 18)}<span>${escapeHtml(pz.successText)}</span></div>` : controlsHtml}
      </article>`;
  },

  // ---------------- Simulated desktop OS ----------------
  renderDesktopModal(modalRoot, state) {
    this.stopTimers();
    const d = state.desktop || {};
    const tab = UiState.desktopTab || "emails";
    const emails = d.emails || [];
    const folder = d.lockedFolder || {};
    const del = d.deletedFile || {};
    const logs = d.activityLog || [];

    let bodyHtml = "";
    if (tab === "emails") {
      bodyHtml = `<div class="mail-list">
        ${emails.map((em) => `
          <div class="mail ${em.read ? "" : "unread"}">
            <div class="mail-head"><strong>${em.read ? "" : "<i class='dot'></i>"}${escapeHtml(em.subject)}</strong><span class="mono">${escapeHtml(em.timestamp)}</span></div>
            <small>From: ${escapeHtml(em.sender)}</small>
            ${em.read ? `<p>${escapeHtml(em.body)}</p>` : `<button class="btn btn-sm btn-cyan" data-read-email="${escapeHtml(em.id)}">Open email</button>`}
          </div>`).join("")}
      </div>`;
    } else if (tab === "vault") {
      bodyHtml = `
        <div class="os-card">
          <div class="os-big-ico">${Icon.svg(folder.locked ? "lock" : "unlock", 44)}</div>
          <h4>${escapeHtml(folder.name)}</h4>
          ${folder.locked
            ? `<p class="muted">Hint: ${escapeHtml(folder.passwordHint)}</p>
               <div class="row"><input id="desk-pwd" class="field mono" placeholder="Password…" style="flex:1" /><button id="btn-desk-unlock" class="btn btn-primary">Unlock (+15 CR)</button></div>`
            : `<p class="cyan">${escapeHtml(folder.contentsSummary)}</p>`}
        </div>`;
    } else if (tab === "recovery") {
      bodyHtml = `
        <div class="os-card">
          <div class="os-big-ico">${Icon.svg("trash", 44)}</div>
          <h4>${escapeHtml(del.filename)} <small class="muted">(${escapeHtml(del.sizeLabel)})</small></h4>
          ${del.recovered
            ? `<pre class="term">${escapeHtml(del.recoveredContent)}</pre>`
            : `<p class="muted">${escapeHtml(del.sectorHint)}</p>
               <div class="row"><input id="desk-rec-code" class="field mono" placeholder="Recovery code" style="flex:1" /><button id="btn-desk-recover" class="btn btn-primary">Recover (+15 CR)</button></div>`}
        </div>`;
    } else if (tab === "logs") {
      bodyHtml = `<div class="term">${logs.map((l) => `<div><span class="amber">[${escapeHtml(l.timestamp)}]</span> <span class="cyan">${escapeHtml(l.actor)}</span> — ${escapeHtml(l.action)}</div>`).join("")}</div>`;
    } else if (tab === "telemetry") {
      const hasTelemetry = (state.evidence || []).some((e) => e.id === "ev_relay_telemetry") || del.recovered;
      bodyHtml = `
        <div class="os-card">
          <div class="wave big ${d.telemetryScreenOpen ? "live" : ""}" aria-hidden="true">${Array.from({ length: 48 }, (_, i) => `<i style="--i:${i}"></i>`).join("")}</div>
          <h4>Dead-Man’s-Switch Telemetry Carrier</h4>
          <p class="muted">${hasTelemetry
            ? "Carrier stream locked. Leave this monitor open for 60 continuous seconds to trigger the broadcast."
            : "Recover the deleted audit file or decode the Relay Cipher puzzle first to arm the carrier."}</p>
          <div class="row">
            <button id="btn-tel-toggle" class="btn ${d.telemetryScreenOpen ? "btn-danger" : "btn-primary"}" ${hasTelemetry ? "" : "disabled"}>
              ${d.telemetryScreenOpen ? "Stop monitor" : "Open carrier monitor (60s)"}
            </button>
            <span id="tel-status" class="mono cyan">${d.telemetryScreenOpen ? "Listening…" : "Idle"}</span>
          </div>
        </div>`;
    }

    const apps = [
      ["emails", "mail", `Inbox (${emails.length})`],
      ["vault", folder.locked ? "lock" : "unlock", "Vault"],
      ["recovery", "trash", "Recovery"],
      ["logs", "log", "Activity log"],
      ["telemetry", "wave", "Telemetry"]
    ];

    modalRoot.innerHTML = `
      <div class="os-window">
        <div class="os-title"><span class="os-lights"><i></i><i></i><i></i></span><span>Ravencrest Workstation OS <small>(simulated)</small></span>
          <button id="modal-close" class="icon-btn small" aria-label="Close">${Icon.svg("close", 16)}</button></div>
        <div class="os-main">
          <nav class="os-side">
            ${apps.map(([id, ico, label]) => `<button class="os-app ${tab === id ? "on" : ""}" data-dtab="${id}">${Icon.svg(ico, 22)}<span>${label}</span></button>`).join("")}
          </nav>
          <div class="os-body">${bodyHtml}</div>
        </div>
        <div class="os-status mono"><span>● ONLINE (LOCAL)</span><span>${escapeHtml(d.lastStatus)}</span></div>
      </div>`;

    document.getElementById("modal-close").onclick = () => { this.stopTimers(); App.closeModal(); };
    modalRoot.querySelectorAll("[data-dtab]").forEach((btn) => {
      btn.onclick = () => { AudioSys.playClick(); UiState.desktopTab = btn.dataset.dtab; this.renderDesktopModal(modalRoot, UiState.state); };
    });
    modalRoot.querySelectorAll("[data-read-email]").forEach((btn) => {
      btn.onclick = () => App.dispatch("/api/desktop/read-email", { emailId: btn.dataset.readEmail });
    });
    const unlBtn = document.getElementById("btn-desk-unlock");
    if (unlBtn) unlBtn.onclick = () => App.dispatch("/api/desktop/unlock-folder", { password: document.getElementById("desk-pwd").value });
    const recBtn = document.getElementById("btn-desk-recover");
    if (recBtn) recBtn.onclick = () => App.dispatch("/api/desktop/recover-file", { recoveryCode: document.getElementById("desk-rec-code").value });
    const telBtn = document.getElementById("btn-tel-toggle");
    if (telBtn) telBtn.onclick = () => App.dispatch("/api/desktop/telemetry-open", { open: !d.telemetryScreenOpen });

    if (tab === "telemetry" && d.telemetryScreenOpen) {
      this.telemetryHandle = setInterval(async () => {
        const res = await Api.post("/api/desktop/telemetry-poll", {});
        const stEl = document.getElementById("tel-status");
        if (stEl && res) {
          stEl.textContent = res.triggered ? "BROADCAST TRIGGERED!" : `Carrier pulse… ${res.remainingSeconds}s remaining`;
        }
        if (res && res.triggered && res.state) {
          this.stopTimers();
          App.closeModal();
          UiState.state = res.state;
          Fx.flash("rgba(98, 208, 195, 0.4)");
          Fx.shake();
          AudioSys.playTwist();
          App.render();
        }
      }, 2000);
    }
  },

  // ---------------- Ending ----------------
  renderEndingScreen(stage, state) {
    this.stopTimers();
    const end = state.ending || {};
    const sc = end.score || {};
    const rank = sc.rankLetter || "D";
    const good = rank === "S" || rank === "A" || rank === "B";
    const rows = [
      ["Clue Discovery", sc.clueScore || 0, "evidence"],
      ["Evidence Accuracy", sc.evidenceAccuracy || 0, "magnify"],
      ["Interrogation", sc.interrogationScore || 0, "chat"],
      ["Puzzles & OS", sc.puzzleScore || 0, "flask"],
      ["Time Performance", sc.timeScore || 0, "clock"]
    ];

    stage.innerHTML = `
      <section class="ending ${good ? "good" : "bad"}">
        <div class="end-head">
          <span class="pill pill-key">${escapeHtml(end.endingId)}</span>
          <h1 class="end-title" id="end-title"></h1>
          <p class="end-sub">${escapeHtml(end.subtitle)}</p>
        </div>

        <div class="end-body">
          <div class="end-rank">
            <div class="rank-stamp rank-${escapeHtml(rank)}"><span>${escapeHtml(rank)}</span></div>
            <div class="rank-title">${escapeHtml(sc.rankTitle || "")}</div>
            <div class="rank-total mono"><b id="end-total">0</b> / 500</div>
          </div>
          <div class="end-main">
            <div class="paper epilogue"><p>${escapeHtml(end.epilogue)}</p></div>
            <div class="end-bars">
              ${rows.map(([label, val, ico], i) => `
                <div class="end-bar" style="--d:${600 + i * 200}ms">
                  <div class="row" style="justify-content: space-between; font-size:0.88rem;">
                    <span>${Icon.svg(ico, 15)} ${label}</span><strong class="mono"><span data-count="${val}">0</span> / 100</strong>
                  </div>
                  <div class="score-bar-track"><div class="score-bar-fill" data-w="${val}" style="width:0%"></div></div>
                </div>`).join("")}
            </div>
          </div>
        </div>

        <div class="row end-actions">
          <button id="btn-end-menu" class="btn"><i data-icon="back"></i> Main menu</button>
          <button id="btn-end-new" class="btn btn-primary"><i data-icon="play"></i> New investigation</button>
        </div>
      </section>`;

    Typewriter.run(document.getElementById("end-title"), end.title || "", { sound: false });
    setTimeout(() => AudioSys.playStamp(), 900);
    setTimeout(() => Fx.shake(), 950);
    Fx.countUp(document.getElementById("end-total"), 0, sc.totalScore || 0, 1800);
    stage.querySelectorAll("[data-w]").forEach((el, i) => setTimeout(() => { el.style.width = el.dataset.w + "%"; }, 700 + i * 200));
    stage.querySelectorAll("[data-count]").forEach((el, i) => setTimeout(() => Fx.countUp(el, 0, Number(el.dataset.count), 900), 700 + i * 200));

    document.getElementById("btn-end-menu").onclick = () => App.dispatch("/api/game/menu", {});
    document.getElementById("btn-end-new").onclick = () => App.dispatch("/api/game/new", {}, true);
  }
};
