// First-run guided tour with a spotlight. Re-open anytime with the ? button or "?" key.
const Tutorial = {
  idx: 0,
  steps: [
    { sel: ".room-stage", title: "Search the scene", text: "Glowing rings mark objects you can examine. Click one to inspect it. Press H to reveal every hotspot, or F for flashlight mode.", place: "top" },
    { sel: ".hud-tabs", title: "Your investigation toolkit", text: "Switch between the Room, campus Map, Suspects, Evidence, Deduction Board, Forensics and your Notebook. Keys 1–7 jump between them.", place: "bottom" },
    { sel: "[data-tab='notebook']", title: "The notebook writes itself", text: "Facts, suspect claims and theories are logged automatically and kept separate — never confuse what someone said with what actually happened.", place: "bottom" },
    { sel: "#btn-open-confront", title: "Catch them in a lie", text: "Select a recorded statement, attach the evidence that contradicts it, and present it. Wrong accusations cost credits.", place: "bottom" },
    { sel: "#hud-clock", title: "Time keeps moving", text: "Every action advances the campus clock. Some people leave and some wings unlock only at certain hours. Watch your credits — they decide your final rating.", place: "bottom" },
    { sel: null, title: "You’re ready, Detective", text: "Shortcuts: 1–7 tabs · H highlight · F flashlight · Esc pause · 1–9 choose dialogue · Space skips text. Reopen this tour with the ? button.", place: "center" }
  ],

  shouldAutoStart() {
    try { return localStorage.getItem("ah_tutorial_done") !== "1"; } catch (e) { return true; }
  },

  markDone() {
    try { localStorage.setItem("ah_tutorial_done", "1"); } catch (e) { /* ignore */ }
  },

  start() {
    this.idx = 0;
    const layer = document.getElementById("tutorial-layer");
    layer.classList.remove("hidden");
    this.show();
  },

  end() {
    document.getElementById("tutorial-layer").classList.add("hidden");
    this.markDone();
  },

  isOpen() {
    return !document.getElementById("tutorial-layer").classList.contains("hidden");
  },

  show() {
    const step = this.steps[this.idx];
    const layer = document.getElementById("tutorial-layer");
    let target = step.sel ? document.querySelector(step.sel) : null;
    if (target && step.sel === ".room-stage" && UiState.activeTab !== "room") target = null;
    const last = this.idx === this.steps.length - 1;

    let hole = "";
    let cardPos = "left:50%;top:50%;transform:translate(-50%,-50%);";
    if (target) {
      target.scrollIntoView({ block: "nearest", behavior: "instant" });
      const r = target.getBoundingClientRect();
      const pad = 8;
      hole = `<div class="tut-hole" style="left:${r.left - pad}px;top:${r.top - pad}px;width:${r.width + pad * 2}px;height:${r.height + pad * 2}px;"></div>`;
      const cw = 340;
      let left = clamp(r.left + r.width / 2 - cw / 2, 12, window.innerWidth - cw - 12);
      if (step.place === "top") {
        // card inside the target's lower area so it never leaves the screen
        cardPos = `left:${left}px;top:${clamp(r.top + r.height - 200, 80, window.innerHeight - 230)}px;`;
      } else if (r.bottom + 190 < window.innerHeight) {
        cardPos = `left:${left}px;top:${r.bottom + 18}px;`;
      } else {
        cardPos = `left:${left}px;top:${Math.max(12, r.top - 190)}px;`;
      }
    } else {
      hole = `<div class="tut-dim"></div>`;
    }

    layer.innerHTML = `
      ${hole}
      <div class="tut-card" style="${cardPos}">
        <div class="tut-step">STEP ${this.idx + 1} / ${this.steps.length}</div>
        <h3>${escapeHtml(step.title)}</h3>
        <p>${escapeHtml(step.text)}</p>
        <div class="tut-actions">
          <button class="btn btn-sm btn-ghost" id="tut-skip">${last ? "Close" : "Skip tour"}</button>
          <span class="tut-dots">${this.steps.map((_, i) => `<i class="${i === this.idx ? "on" : ""}"></i>`).join("")}</span>
          <button class="btn btn-sm btn-primary" id="tut-next">${last ? "Start investigating" : "Next"}</button>
        </div>
      </div>
    `;
    document.getElementById("tut-skip").onclick = () => this.end();
    document.getElementById("tut-next").onclick = () => {
      AudioSys.playClick();
      if (last) { this.end(); return; }
      this.idx += 1;
      this.show();
    };
  }
};
