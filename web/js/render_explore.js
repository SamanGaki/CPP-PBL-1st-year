const RenderExplore = {
  renderRoom(stage, state) {
    const loc = (state.locations || []).find((l) => l.id === state.currentLocationId);
    if (!loc) {
      stage.innerHTML = `<div class="panel">Location not found.</div>`;
      return;
    }

    const hotspots = loc.hotspots || [];
    const done = hotspots.filter((h) => h.inspected).length;
    const people = (state.suspects || []).filter((s) => s.available && s.currentLocationId === loc.id);
    const insp = UiState.inspection;
    const hl = UiState.highlightHotspots;
    const fl = UiState.flashlight;

    stage.innerHTML = `
      <div class="room-wrap">
        <div class="room-stage ${hl ? "show-all" : ""} ${fl ? "flashlight" : ""}" id="room-stage">
          <img class="room-img" src="${escapeHtml(loc.svgAsset)}" alt="${escapeHtml(loc.name)}" draggable="false" />
          <div class="room-tint"></div>
          <div class="room-dark"></div>

          <div class="room-title">
            <span class="room-kicker mono">${escapeHtml(loc.subtitle)}</span>
            <h2>${escapeHtml(loc.name)}</h2>
          </div>

          <div class="room-tools">
            <button class="chip-btn ${hl ? "on" : ""}" id="tool-highlight" title="Highlight all hotspots (H)"><i data-icon="eye"></i> Highlight <kbd>H</kbd></button>
            <button class="chip-btn ${fl ? "on" : ""}" id="tool-flash" title="Flashlight mode (F)"><i data-icon="torch"></i> Flashlight <kbd>F</kbd></button>
          </div>

          ${hotspots.map((hs) => {
            const cls = hs.locked ? "locked" : (hs.inspected ? "inspected" : "fresh");
            const ico = hs.locked ? "lock" : (hs.inspected ? "check" : "magnify");
            return `
              <button class="hotspot ${cls}" data-hotspot="${escapeHtml(hs.id)}"
                      aria-label="${escapeHtml(hs.name)}"
                      style="left:${hs.xPercent}%; top:${hs.yPercent}%; width:${hs.widthPercent}%; height:${hs.heightPercent}%;">
                <span class="hs-ring"><span class="hs-core">${Icon.svg(ico, 15)}</span></span>
                <span class="hs-label"><b>${escapeHtml(hs.name)}</b><small>${escapeHtml(hs.locked ? "Locked — " + (hs.hoverHint || "needs another clue") : (hs.hoverHint || (hs.inspected ? "Examined" : "Click to examine")))}</small></span>
              </button>`;
          }).join("")}

          <div class="room-bottom">
            <div class="people">
              ${people.length === 0
                ? `<span class="people-none">No one else is here.</span>`
                : people.map((s) => `
                  <button class="person" data-talk="${escapeHtml(s.id)}" title="Talk to ${escapeHtml(s.name)}">
                    <img src="${escapeHtml(s.portraitAsset)}" alt="" />
                    <span><b>${escapeHtml(s.name)}</b><small>${s.interviewed ? "Question again" : "Interview"}</small></span>
                    <i data-icon="chat"></i>
                  </button>`).join("")}
            </div>
            <div class="scan-meter" title="Objects examined in this room">
              <span class="mono">${done}/${hotspots.length}</span>
              <div class="scan-dots">${hotspots.map((h) => `<i class="${h.inspected ? "on" : (h.locked ? "lock" : "")}"></i>`).join("")}</div>
            </div>
          </div>

          ${insp ? this.inspectionHtml(insp) : ""}
        </div>
      </div>
    `;

    stage.querySelectorAll("[data-hotspot]").forEach((el) => {
      el.onclick = () => {
        const r = el.getBoundingClientRect();
        Fx.burst(r.left + r.width / 2, r.top + r.height / 2, "255, 210, 127", 10);
        UiState.lastClickEl = el;
        App.dispatch("/api/hotspot/inspect", { hotspotId: el.dataset.hotspot });
      };
    });
    stage.querySelectorAll("[data-talk]").forEach((el) => {
      el.onclick = () => App.dispatch("/api/dialogue/start", { suspectId: el.dataset.talk });
    });
    document.getElementById("tool-highlight").onclick = () => { UiState.highlightHotspots = !UiState.highlightHotspots; App.render(); };
    document.getElementById("tool-flash").onclick = () => { UiState.flashlight = !UiState.flashlight; App.render(); };
    const close = document.getElementById("insp-close");
    if (close) close.onclick = () => { UiState.inspection = null; App.render(); };
    const toEv = document.getElementById("insp-evidence");
    if (toEv) toEv.onclick = () => { UiState.inspection = null; UiState.activeTab = "evidence"; App.render(); };

    if (fl) {
      const rs = document.getElementById("room-stage");
      rs.onmousemove = (e) => {
        const r = rs.getBoundingClientRect();
        rs.style.setProperty("--mx", ((e.clientX - r.left) / r.width * 100).toFixed(1) + "%");
        rs.style.setProperty("--my", ((e.clientY - r.top) / r.height * 100).toFixed(1) + "%");
      };
    }
  },

  inspectionHtml(insp) {
    const ev = insp.evidence || [];
    return `
      <div class="inspect-card ${insp.ok ? "" : "denied"}" role="dialog">
        <button id="insp-close" class="icon-btn small" aria-label="Close">${Icon.svg("close", 16)}</button>
        <div class="insp-head">
          <span class="insp-ico">${Icon.svg(insp.ok ? "magnify" : "lock", 20)}</span>
          <div><span class="stat-label">${insp.ok ? "INSPECTING" : "CAN’T DO THAT YET"}</span><h3>${escapeHtml(insp.title)}</h3></div>
        </div>
        <p class="insp-text">${escapeHtml(insp.text)}</p>
        ${ev.map((e) => `
          <div class="insp-evidence">
            <span class="tag">NEW EVIDENCE</span>
            <strong>${escapeHtml(e.name)}</strong>
            <small>${escapeHtml(e.categoryLabel)} • ${escapeHtml(e.quality)}</small>
          </div>`).join("")}
        <div class="insp-actions">
          ${ev.length ? `<button id="insp-evidence" class="btn btn-sm btn-cyan">View in evidence</button>` : ""}
          <button class="btn btn-sm" onclick="UiState.inspection=null;App.render();">Continue</button>
        </div>
      </div>`;
  },

  renderCampusMap(stage, state) {
    const locations = state.locations || [];
    const people = state.suspects || [];
    stage.innerHTML = `
      <section class="map-wrap">
        <div class="map-head">
          <div>
            <h2 class="panel-title" style="margin-bottom:2px;">Ravencrest University — Night Map</h2>
            <p class="muted" style="font-size:0.9rem;">Click a building to travel there (+5 min). Padlocked wings open as clues surface and the night wears on.</p>
          </div>
          <div class="row">
            <span class="clock-pill mono">${Icon.svg("clock", 16)} ${escapeHtml(state.clockLabel)}</span>
            <button id="btn-wait-time" class="btn btn-sm"><i data-icon="moon"></i> Wait 10 min</button>
          </div>
        </div>

        <div class="campus-map-canvas">
          <img class="map-img" src="assets/map/campus.svg" alt="Campus map" draggable="false" />
          <div class="map-dark"></div>
          ${locations.map((loc) => {
            const isActive = loc.id === state.currentLocationId;
            const here = people.filter((s) => s.available && s.currentLocationId === loc.id);
            const status = !loc.unlocked ? "locked" : (isActive ? "active" : (loc.visited ? "visited" : "new"));
            const ico = !loc.unlocked ? "lock" : (isActive ? "pin" : (loc.visited ? "check" : "sparkle"));
            return `
              <button class="map-pin ${status}" data-enter-loc="${escapeHtml(loc.id)}" style="left:${loc.mapXPercent}%; top:${loc.mapYPercent}%;">
                <span class="pin-pulse"></span>
                <span class="pin-dot">${Icon.svg(ico, 18)}</span>
                <span class="pin-card">
                  <b>${escapeHtml(loc.name)}</b>
                  <small>${loc.unlocked ? escapeHtml(loc.subtitle) : escapeHtml(loc.lockReason)}</small>
                  ${here.length ? `<span class="pin-people">${here.map((s) => `<img src="${escapeHtml(s.portraitAsset)}" title="${escapeHtml(s.name)}" alt="" />`).join("")}</span>` : ""}
                </span>
              </button>`;
          }).join("")}
          <div class="map-legend">
            <span><i class="lg active"></i> You are here</span>
            <span><i class="lg new"></i> Unexplored</span>
            <span><i class="lg visited"></i> Visited</span>
            <span><i class="lg locked"></i> Locked</span>
          </div>
        </div>
      </section>
    `;

    document.getElementById("btn-wait-time").onclick = () => App.dispatch("/api/clock/advance", { minutes: 10 });
    stage.querySelectorAll("[data-enter-loc]").forEach((btn) => {
      btn.onclick = () => App.travel(btn.dataset.enterLoc);
    });
  }
};
