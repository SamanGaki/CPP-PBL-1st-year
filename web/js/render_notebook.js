const RenderNotebook = {
  qualityClass(q) {
    if (q === "Key Clue") return "pill-key";
    if (q === "Corroborating") return "pill-corroborating";
    if (q === "Misleading") return "pill-misleading";
    return "pill-incomplete";
  },

  catIcon(label) {
    const l = String(label || "").toLowerCase();
    if (l.includes("digital")) return "chip";
    if (l.includes("doc")) return "doc";
    if (l.includes("phys")) return "cube";
    if (l.includes("photo")) return "eye";
    return "evidence";
  },

  renderEvidence(stage, state) {
    const items = state.evidence || [];
    if (!UiState.selectedEvidenceId && items.length > 0) {
      UiState.selectedEvidenceId = items[0].id;
    }
    const selected = items.find((e) => e.id === UiState.selectedEvidenceId) || null;
    const A = items.find((e) => e.id === UiState.compareIdA);
    const B = items.find((e) => e.id === UiState.compareIdB);
    const total = state.totalEvidenceCount || 0;
    const empties = Math.max(0, Math.min(6, total - items.length));

    const slot = (e, label) => e
      ? `<div class="cmp-slot filled"><span class="cmp-tag">${label}</span>${Icon.svg(this.catIcon(e.categoryLabel), 22)}<b>${escapeHtml(e.name)}</b><button class="cmp-x" data-clear="${label}" aria-label="Clear">${Icon.svg("close", 12)}</button></div>`
      : `<div class="cmp-slot"><span class="cmp-tag">${label}</span><small>Pick a clue below</small></div>`;

    stage.innerHTML = `
      <div class="two-col">
        <section class="panel">
          <h2 class="panel-title"><i data-icon="evidence"></i> Evidence Locker <span class="count-chip">${items.length} / ${total}</span></h2>
          ${items.length === 0
            ? `<div class="empty-state">${Icon.svg("evidence", 44)}<p>No evidence collected yet.</p><small>Click the glowing markers in a room to examine objects.</small></div>`
            : `<div class="ev-grid">
                ${items.map((e, i) => `
                  <article class="ev-card q-${escapeHtml(e.quality.replace(/\s+/g, "-"))} ${selected && selected.id === e.id ? "selected" : ""}" data-ev="${escapeHtml(e.id)}" style="--d:${i * 40}ms">
                    <div class="ev-top">
                      <span class="ev-ico">${Icon.svg(this.catIcon(e.categoryLabel), 22)}</span>
                      <span class="ev-no mono">EXHIBIT ${String(i + 1).padStart(2, "0")}</span>
                      ${e.markedImportant ? `<span class="ev-star">${Icon.svg("starfill", 16)}</span>` : ""}
                    </div>
                    <strong>${escapeHtml(e.name)}</strong>
                    <p>${escapeHtml(e.shortSummary)}</p>
                    <div class="ev-foot">
                      <span class="pill ${this.qualityClass(e.quality)}">${escapeHtml(e.quality)}</span>
                      <span class="ev-ab">
                        <button class="mini ${UiState.compareIdA === e.id ? "on" : ""}" data-set-a="${escapeHtml(e.id)}" title="Use as Clue A">A</button>
                        <button class="mini ${UiState.compareIdB === e.id ? "on" : ""}" data-set-b="${escapeHtml(e.id)}" title="Use as Clue B">B</button>
                      </span>
                    </div>
                  </article>`).join("")}
                ${Array.from({ length: empties }, () => `<div class="ev-card ghost"><span>?</span><small>Undiscovered</small></div>`).join("")}
              </div>`}
        </section>

        <aside class="stack">
          <section class="panel">
            <h3 class="panel-title">Close inspection</h3>
            ${selected
              ? `
                <div class="doc-sheet">
                  <div class="row" style="justify-content: space-between; margin-bottom: 6px;">
                    <strong class="doc-title">${escapeHtml(selected.name)}</strong>
                    <button id="btn-mark-ev" class="btn btn-sm">${selected.markedImportant ? "★ Important" : "☆ Mark important"}</button>
                  </div>
                  <div class="doc-meta mono">${escapeHtml(selected.categoryLabel)} • Logged ${escapeHtml(selected.foundTimeLabel)}</div>
                  <p class="doc-body">${escapeHtml(selected.detailedInspection)}</p>
                </div>`
              : `<p class="muted">Select a clue to inspect its details.</p>`}
          </section>

          <section class="panel">
            <h3 class="panel-title"><i data-icon="magnify"></i> Compare two clues</h3>
            <p class="muted" style="font-size:0.84rem; margin-bottom: 10px;">
              Press <b>A</b> and <b>B</b> on two exhibits to cross-check them for contradictions or hidden links.
            </p>
            <div class="cmp-row">${slot(A, "A")}<span class="cmp-vs">VS</span>${slot(B, "B")}</div>
            <button id="btn-compare" class="btn btn-primary" style="width:100%; margin-top:10px;" ${A && B && A.id !== B.id ? "" : "disabled"}>Compare clues</button>
            ${state.lastComparisonResult
              ? `<div class="result-note ${state.comparisonSuccess ? "good" : "meh"}">${Icon.svg(state.comparisonSuccess ? "check" : "alert", 18)}<span>${escapeHtml(state.lastComparisonResult)}</span></div>`
              : ""}
          </section>
        </aside>
      </div>
    `;

    stage.querySelectorAll("[data-ev]").forEach((card) => {
      card.onclick = (ev) => {
        if (ev.target.closest(".mini")) return;
        AudioSys.playPaper();
        UiState.selectedEvidenceId = card.dataset.ev;
        App.render();
      };
    });
    stage.querySelectorAll("[data-set-a]").forEach((b) => { b.onclick = () => { UiState.compareIdA = b.dataset.setA; App.render(); }; });
    stage.querySelectorAll("[data-set-b]").forEach((b) => { b.onclick = () => { UiState.compareIdB = b.dataset.setB; App.render(); }; });
    stage.querySelectorAll("[data-clear]").forEach((b) => {
      b.onclick = () => { if (b.dataset.clear === "A") UiState.compareIdA = ""; else UiState.compareIdB = ""; App.render(); };
    });

    const markBtn = document.getElementById("btn-mark-ev");
    if (markBtn && selected) {
      markBtn.onclick = () => App.dispatch("/api/evidence/mark", { evidenceId: selected.id });
    }
    const cmpBtn = document.getElementById("btn-compare");
    if (cmpBtn) {
      cmpBtn.onclick = () => App.dispatch("/api/evidence/compare", { idA: UiState.compareIdA, idB: UiState.compareIdB });
    }
  },

  catMeta: {
    CONFIRMED_FACT: { label: "Confirmed fact", cls: "fact", icon: "check" },
    SUSPECT_CLAIM: { label: "Suspect claim", cls: "claim", icon: "chat" },
    UNVERIFIED_THEORY: { label: "Unverified theory", cls: "theory", icon: "bulb" },
    TIMELINE_EVENT: { label: "Timeline", cls: "time", icon: "clock" },
    UNRESOLVED_QUESTION: { label: "Open question", cls: "quest", icon: "help" }
  },

  renderNotebook(stage, state) {
    const entries = state.notebookEntries || [];
    const notes = state.playerNotes || [];
    const filter = UiState.notebookFilter || "ALL";
    const q = (UiState.notebookSearch || "").toLowerCase();

    const categories = [
      { id: "ALL", label: "All" },
      { id: "CONFIRMED_FACT", label: "Facts" },
      { id: "SUSPECT_CLAIM", label: "Claims" },
      { id: "UNVERIFIED_THEORY", label: "Theories" },
      { id: "TIMELINE_EVENT", label: "Timeline" },
      { id: "UNRESOLVED_QUESTION", label: "Questions" }
    ];

    let filtered = filter === "ALL" ? entries : entries.filter((e) => e.category === filter);
    if (q) filtered = filtered.filter((e) => (e.title + " " + e.detail + " " + e.source).toLowerCase().includes(q));
    const visited = (state.locations || []).filter((l) => l.visited);
    const interviewed = (state.suspects || []).filter((s) => s.interviewed);
    const countOf = (id) => id === "ALL" ? entries.length : entries.filter((e) => e.category === id).length;

    stage.innerHTML = `
      <div class="notebook">
        <section class="nb-page nb-left">
          <header class="nb-header">
            <h2><i data-icon="notebook"></i> Detective Notebook</h2>
            <label class="nb-search"><i data-icon="magnify"></i><input id="nb-search" placeholder="Search entries…" value="${escapeHtml(UiState.notebookSearch)}" /></label>
          </header>
          <div class="nb-tabs">
            ${categories.map((c) => `<button class="nb-tab ${filter === c.id ? "on" : ""} t-${c.id}" data-nb-cat="${c.id}">${c.label}<b>${countOf(c.id)}</b></button>`).join("")}
          </div>
          <p class="nb-legend">Facts are verified. Claims are only what someone <i>said</i>. Theories are unproven.</p>

          <div class="nb-entries">
            ${filtered.length === 0
              ? `<div class="empty-state paper-empty"><p>Nothing recorded here yet.</p><small>Examine objects and question suspects — entries are written for you.</small></div>`
              : filtered.map((e, i) => {
                const m = this.catMeta[e.category] || { label: e.category, cls: "fact", icon: "doc" };
                return `
                <article class="nb-entry ${m.cls}" style="--d:${Math.min(i, 12) * 30}ms">
                  <span class="nb-stamp">${Icon.svg(m.icon, 13)} ${m.label}</span>
                  <h4>${escapeHtml(e.title)}</h4>
                  <p>${escapeHtml(e.detail)}</p>
                  <small class="mono">Source: ${escapeHtml(e.source)}</small>
                </article>`;
              }).join("")}
          </div>
        </section>

        <aside class="nb-right">
          <section class="nb-page">
            <h3 class="nb-sub">Case activity</h3>
            <div class="nb-sec"><span class="stat-label">LOCATIONS VISITED</span>
              <div class="chips">${visited.length ? visited.map((l) => `<span class="chip">${Icon.svg("pin", 13)}${escapeHtml(l.name)}</span>`).join("") : `<span class="muted">None</span>`}</div>
            </div>
            <div class="nb-sec"><span class="stat-label">PEOPLE INTERVIEWED</span>
              <div class="chips">${interviewed.length ? interviewed.map((s) => `<span class="chip"><img src="${escapeHtml(s.portraitAsset)}" alt="" />${escapeHtml(s.name)}</span>`).join("") : `<span class="muted">None yet</span>`}</div>
            </div>
          </section>

          <section class="nb-page">
            <h3 class="nb-sub">My notes</h3>
            <textarea id="note-input" rows="3" placeholder="Write your own hypothesis or reminder…"></textarea>
            <button id="btn-add-note" class="btn btn-primary" style="width:100%; margin-top:8px;">Pin note</button>
            <div class="sticky-grid">
              ${notes.length === 0
                ? `<p class="muted" style="grid-column:1/-1;">No personal notes yet.</p>`
                : notes.map((n, i) => `
                  <div class="sticky" style="--r:${(i % 2 ? 1 : -1) * (1 + (i % 3))}deg">
                    <span class="sticky-time mono">${escapeHtml(n.timeLabel)}</span>
                    <p>${escapeHtml(n.text)}</p>
                    <button class="sticky-del" data-del-note="${escapeHtml(n.id)}" aria-label="Delete">${Icon.svg("close", 12)}</button>
                  </div>`).join("")}
            </div>
          </section>
        </aside>
      </div>
    `;

    stage.querySelectorAll("[data-nb-cat]").forEach((btn) => {
      btn.onclick = () => {
        AudioSys.playPaper();
        UiState.notebookFilter = btn.dataset.nbCat;
        App.render();
      };
    });
    const search = document.getElementById("nb-search");
    search.oninput = () => {
      UiState.notebookSearch = search.value;
      const pos = search.selectionStart;
      App.render();
      const s2 = document.getElementById("nb-search");
      s2.focus();
      s2.setSelectionRange(pos, pos);
    };

    document.getElementById("btn-add-note").onclick = () => {
      const text = document.getElementById("note-input").value;
      App.dispatch("/api/notebook/note", { text });
    };
    stage.querySelectorAll("[data-del-note]").forEach((btn) => {
      btn.onclick = () => App.dispatch("/api/notebook/delete-note", { noteId: btn.dataset.delNote });
    });
  }
};
