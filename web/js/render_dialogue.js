const RenderDialogue = {
  moodClass(emotion) {
    return "mood-" + String(emotion || "composed").toLowerCase().replace(/[^a-z]/g, "");
  },

  renderSuspectsList(stage, state) {
    const suspects = state.suspects || [];
    stage.innerHTML = `
      <section class="panel">
        <h2 class="panel-title"><i data-icon="people"></i> Suspects &amp; Witnesses</h2>
        <p class="muted" style="margin-bottom: 16px;">
          Question anyone who is available. Clues you discover unlock sharper lines of inquiry — and moods shift when you push too hard.
        </p>
        <div class="suspects-grid">
          ${suspects.map((s) => `
            <article class="suspect-card ${s.available ? "" : "away"} ${this.moodClass(s.currentEmotion)}">
              <div class="sc-photo">
                <img src="${escapeHtml(s.portraitAsset)}" alt="${escapeHtml(s.name)}" />
                <span class="sc-mood">${escapeHtml(s.currentEmotion || "Composed")}</span>
                ${s.interviewed ? `<span class="sc-seen" title="Interviewed">${Icon.svg("check", 14)}</span>` : ""}
              </div>
              <div class="sc-body">
                <strong class="sc-name">${escapeHtml(s.name)}</strong>
                <div class="sc-role">${escapeHtml(s.role)}</div>
                <p class="sc-rel">${escapeHtml(s.relationToVictim)}</p>
                <p class="sc-bio">${escapeHtml(s.bio)}</p>
                ${s.available
                  ? `<div class="row">
                      <button class="btn btn-sm btn-primary" data-talk="${escapeHtml(s.id)}"><i data-icon="chat"></i>${s.interviewed ? "Question again" : "Interview"}</button>
                      <button class="btn btn-sm btn-cyan" data-confront="${escapeHtml(s.id)}"><i data-icon="bolt"></i>Confront</button>
                    </div>`
                  : `<div class="away-note"><i data-icon="lock"></i> ${escapeHtml(s.unavailableReason)}</div>`}
              </div>
            </article>
          `).join("")}
        </div>
      </section>
    `;

    stage.querySelectorAll("[data-talk]").forEach((btn) => {
      btn.onclick = () => App.dispatch("/api/dialogue/start", { suspectId: btn.dataset.talk });
    });
    stage.querySelectorAll("[data-confront]").forEach((btn) => {
      btn.onclick = () => {
        UiState.confrontSuspectId = btn.dataset.confront;
        App.openModal("confront");
      };
    });
  },

  // Visual-novel style interview screen over a blurred room backdrop.
  renderActiveDialogue(stage, state) {
    const dlg = state.activeDialogue;
    const loc = (state.locations || []).find((l) => l.id === state.currentLocationId);
    const choices = dlg.choices || [];
    const key = state.activeSuspectId + "|" + state.activeDialogueNodeId + "|" + dlg.text.length;
    const skip = UiState.lastTypedKey === key;
    UiState.lastTypedKey = key;
    const log = UiState.dialogueLog.slice(-8);

    stage.innerHTML = `
      <section class="vn ${this.moodClass(dlg.emotion)}">
        <div class="vn-bg"><img src="${escapeHtml(loc ? loc.svgAsset : "")}" alt="" /></div>
        <div class="vn-shade"></div>

        <div class="vn-top">
          <span class="pill pill-corroborating"><i class="rec"></i> ACTIVE INTERVIEW</span>
          <div class="row">
            <button id="btn-dlg-log" class="btn btn-sm btn-ghost"><i data-icon="log"></i> Transcript</button>
            <button id="btn-dlg-confront" class="btn btn-sm btn-cyan"><i data-icon="bolt"></i> Confront <kbd>C</kbd></button>
            <button id="btn-close-dialogue" class="btn btn-sm"><i data-icon="back"></i> End interview <kbd>Esc</kbd></button>
          </div>
        </div>

        <div class="vn-portrait">
          <div class="vn-aura"></div>
          <img src="${escapeHtml(dlg.portraitAsset)}" alt="${escapeHtml(dlg.speakerName)}" />
          <div class="vn-mood"><i></i>${escapeHtml(dlg.emotion)}</div>
        </div>

        <div class="vn-panel">
          <div class="vn-name">${escapeHtml(dlg.speakerName)}</div>
          <p class="vn-text" id="vn-text"></p>
          <div class="vn-choices">
            ${choices.map((c, i) => `
              <button class="choice-btn ${c.requiresEvidence ? "evi" : ""}" data-choice="${escapeHtml(c.id)}">
                <kbd>${i + 1}</kbd><span>${escapeHtml(c.text)}</span>
                ${c.requiresEvidence ? `<span class="pill pill-corroborating">CLUE</span>` : ""}
              </button>`).join("")}
            ${choices.length === 0 ? `<p class="muted">The conversation has reached its end. Close the interview to continue investigating.</p>` : ""}
          </div>
        </div>

        <aside class="vn-log ${UiState.showDialogueLog ? "open" : ""}">
          <h4>Transcript</h4>
          ${log.length === 0 ? `<p class="muted">Nothing said yet.</p>` : log.map((l) => `<p><b>${escapeHtml(l.who)}:</b> ${escapeHtml(l.text)}</p>`).join("")}
        </aside>
      </section>
    `;

    Typewriter.run(document.getElementById("vn-text"), dlg.text, { skip });
    // choices appear immediately but the player can still read; make them clickable right away
    document.getElementById("btn-close-dialogue").onclick = () => App.dispatch("/api/dialogue/close", {});
    document.getElementById("btn-dlg-confront").onclick = () => {
      UiState.confrontSuspectId = dlg.suspectId;
      App.openModal("confront");
    };
    document.getElementById("btn-dlg-log").onclick = () => {
      UiState.showDialogueLog = !UiState.showDialogueLog;
      document.querySelector(".vn-log").classList.toggle("open", UiState.showDialogueLog);
    };
    stage.querySelectorAll("[data-choice]").forEach((btn) => {
      btn.onclick = () => {
        Typewriter.cancel();
        App.dispatch("/api/dialogue/choose", { choiceId: btn.dataset.choice });
      };
    });
  }
};
