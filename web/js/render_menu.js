const RenderMenu = {
  renderMainMenu(stage, state) {
    const hasAnySave = (state.saves || []).some((s) => s.exists);
    stage.innerHTML = `
      <div class="menu-screen">
        <div class="menu-bg"><img src="assets/ui/menu_bg.svg" alt="" /></div>
        <div class="menu-shade"></div>
        <section class="menu-content">
          <div class="menu-kicker">RAVENCREST UNIVERSITY • PSYCHOLOGICAL MYSTERY</div>
          <h1 class="menu-title" aria-label="Ashen Hours">
            ${"ASHEN".split("").map((c, i) => `<span style="--i:${i}">${c}</span>`).join("")}
            <br class="menu-title-br" />
            ${"HOURS".split("").map((c, i) => `<span class="amber" style="--i:${i + 5}">${c}</span>`).join("")}
          </h1>
          <p class="menu-sub">Case of the Midnight Lab</p>
          <div class="menu-tags"><span>Fixed hard difficulty</span><span>100% offline</span><span>1 player</span></div>
          <nav class="menu-actions">
            <button id="btn-new-game" class="menu-btn primary"><i data-icon="play"></i><span>New Investigation</span></button>
            <button id="btn-continue" class="menu-btn" ${hasAnySave ? "" : "disabled"}><i data-icon="folder"></i><span>Continue</span><small>${hasAnySave ? "load a save" : "no saves yet"}</small></button>
            <button id="btn-controls" class="menu-btn"><i data-icon="keyboard"></i><span>How to Play</span></button>
            <button id="btn-settings" class="menu-btn"><i data-icon="volume"></i><span>Settings</span></button>
            <button id="btn-credits" class="menu-btn"><i data-icon="star"></i><span>Credits</span></button>
            <button id="btn-exit" class="menu-btn danger"><i data-icon="power"></i><span>Exit</span></button>
          </nav>
        </section>
        <div class="menu-meta mono">Powered by a local C++17 backend • Best with sound on, in a dark room</div>
      </div>
    `;

    document.getElementById("btn-new-game").onclick = () => {
      Fx.curtain(() => App.dispatch("/api/game/new", {}, true), 500);
    };
    document.getElementById("btn-continue").onclick = () => App.openModal("saves");
    document.getElementById("btn-controls").onclick = () => App.openModal("controls");
    document.getElementById("btn-settings").onclick = () => App.openModal("settings");
    document.getElementById("btn-credits").onclick = () => App.openModal("credits");
    document.getElementById("btn-exit").onclick = () => App.exitGame();
  },

  renderIntro(stage, state) {
    const beats = state.introBeats || [];
    const step = Math.min(state.introStep || 0, Math.max(0, beats.length - 1));
    const beat = beats[step] || { timeLabel: "", title: "", narration: "" };
    const key = "intro" + step;
    const skip = UiState.lastTypedKey === key;
    UiState.lastTypedKey = key;
    const zoom = [1.05, 1.15, 1.25, 1.1, 1.3][step % 5];
    const px = [30, 45, 60, 25, 50][step % 5];

    stage.innerHTML = `
      <div class="intro-screen">
        <div class="intro-bg"><img src="assets/ui/menu_bg.svg" alt="" style="transform: scale(${zoom}); object-position: ${px}% 40%;" /></div>
        <div class="letterbox top"></div><div class="letterbox bottom"></div>
        <div class="intro-body">
          <div class="intro-time mono">${escapeHtml(beat.timeLabel)}</div>
          <h2 class="intro-title">${escapeHtml(beat.title)}</h2>
          <p id="intro-text" class="intro-narration"></p>
          <div class="intro-progress">${beats.map((_, i) => `<i class="${i <= step ? "on" : ""}"></i>`).join("")}</div>
          <div class="intro-actions">
            <button id="btn-skip-intro" class="btn btn-ghost">Skip to briefing</button>
            <button id="btn-next-intro" class="btn btn-primary">${step + 1 < beats.length ? "Continue" : "Open case file"} <i data-icon="arrow"></i></button>
          </div>
          <div class="intro-hint">Click the text or press Space to reveal it faster</div>
        </div>
      </div>
    `;

    Typewriter.run(document.getElementById("intro-text"), beat.narration, { skip, sound: true });
    document.getElementById("btn-next-intro").onclick = () => App.dispatch("/api/game/advance-intro", {}, true);
    document.getElementById("btn-skip-intro").onclick = () => App.dispatch("/api/game/skip-intro", {});
  },

  portraitFor(state, line) {
    const s = (state.suspects || []).find((x) => line.indexOf(x.name) === 0);
    return s ? s.portraitAsset : "";
  },

  renderBriefing(stage, state) {
    const b = state.briefing || {};
    stage.innerHTML = `
      <section class="dossier">
        <div class="dossier-head">
          <div>
            <span class="stamp stamp-red">CONFIDENTIAL</span>
            <div class="dossier-no mono">CASE FILE No. AH-0417 • ${escapeHtml(b.campusName)}</div>
            <h1 class="dossier-title">${escapeHtml(b.caseTitle)}</h1>
          </div>
          <button id="btn-begin-explore" class="btn btn-primary btn-lg">Enter the lab <i data-icon="arrow"></i></button>
        </div>

        <div class="dossier-grid">
          <div class="dossier-col">
            <div class="paper victim-card">
              <div class="polaroid"><img src="assets/ui/briefing_victim.svg" alt="Victim" /><span class="tape"></span><em>${escapeHtml(b.victimName)}</em></div>
              <div class="victim-text">
                <h3 class="paper-h">The victim</h3>
                <p><strong>${escapeHtml(b.victimName)}</strong></p>
                <p class="paper-muted">${escapeHtml(b.victimRole)}</p>
                <h3 class="paper-h" style="margin-top:12px;">What happened</h3>
                <p>${escapeHtml(b.incidentContext)}</p>
              </div>
            </div>
            <div class="paper objective-card">
              <h3 class="paper-h">Your objective</h3>
              <p class="hand">${escapeHtml(b.objective)}</p>
            </div>
          </div>

          <div class="dossier-col">
            <div class="panel">
              <h3 class="panel-title"><i data-icon="people"></i> Persons of interest</h3>
              <ul class="suspect-strip">
                ${(b.initialSuspects || []).map((s) => {
                  const img = this.portraitFor(state, s);
                  const parts = s.split(" — ");
                  return `<li>${img ? `<img src="${escapeHtml(img)}" alt="" />` : `<span class="avatar-ph"></span>`}<div><strong>${escapeHtml(parts[0])}</strong><small>${escapeHtml(parts.slice(1).join(" — "))}</small></div></li>`;
                }).join("")}
              </ul>
            </div>
            <div class="panel">
              <h3 class="panel-title"><i data-icon="clock"></i> Known timeline</h3>
              <ol class="timeline">
                ${(b.initialTimeline || []).map((t) => {
                  const i = t.indexOf(" — ");
                  const time = i > 0 ? t.slice(0, i) : "";
                  const rest = i > 0 ? t.slice(i + 3) : t;
                  return `<li><span class="tl-dot"></span><b class="mono">${escapeHtml(time)}</b><span>${escapeHtml(rest)}</span></li>`;
                }).join("")}
              </ol>
            </div>
          </div>
        </div>
      </section>
    `;

    document.getElementById("btn-begin-explore").onclick = () => {
      Fx.curtain(async () => {
        await App.dispatch("/api/game/start-explore", {}, true);
        UiState.activeTab = "room";
      }, 450);
    };
  },

  renderPauseOverlay(stage) {
    stage.innerHTML = `
      <div class="menu-screen pause-screen">
        <div class="menu-shade strong"></div>
        <section class="menu-content">
          <div class="menu-kicker">INVESTIGATION PAUSED</div>
          <h2 class="menu-title small">Case Suspended</h2>
          <nav class="menu-actions">
            <button id="btn-resume" class="menu-btn primary"><i data-icon="play"></i><span>Resume</span></button>
            <button id="btn-pause-save" class="menu-btn"><i data-icon="save"></i><span>Save / Load</span></button>
            <button id="btn-pause-settings" class="menu-btn"><i data-icon="volume"></i><span>Settings</span></button>
            <button id="btn-pause-controls" class="menu-btn"><i data-icon="keyboard"></i><span>Controls</span></button>
            <button id="btn-pause-menu" class="menu-btn danger"><i data-icon="back"></i><span>Main menu</span></button>
          </nav>
        </section>
      </div>
    `;

    document.getElementById("btn-resume").onclick = () => App.dispatch("/api/game/pause", { paused: false });
    document.getElementById("btn-pause-save").onclick = () => App.openModal("saves");
    document.getElementById("btn-pause-settings").onclick = () => App.openModal("settings");
    document.getElementById("btn-pause-controls").onclick = () => App.openModal("controls");
    document.getElementById("btn-pause-menu").onclick = () => App.dispatch("/api/game/menu", {});
  },

  renderModal(modalRoot, modalType, state) {
    if (modalType === "desktop") {
      RenderPuzzles.renderDesktopModal(modalRoot, state);
    } else {
      RenderModals.render(modalRoot, modalType, state);
    }
    Icon.hydrate(modalRoot);
  }
};
