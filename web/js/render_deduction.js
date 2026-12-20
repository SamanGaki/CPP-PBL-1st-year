// Corkboard with red strings. Cards can be dragged around (visual only; saved locally).
const RenderDeduction = {
  layoutKey: "ah_board_layout",

  loadLayout() {
    try { return JSON.parse(localStorage.getItem(this.layoutKey) || "{}"); } catch (e) { return {}; }
  },
  saveLayout(l) {
    try { localStorage.setItem(this.layoutKey, JSON.stringify(l)); } catch (e) { /* ignore */ }
  },

  kindMeta: {
    CLUE: { icon: "evidence", cls: "k-clue", label: "CLUE" },
    SUSPECT: { icon: "people", cls: "k-suspect", label: "SUSPECT" },
    LOCATION: { icon: "pin", cls: "k-loc", label: "LOCATION" },
    STATEMENT: { icon: "chat", cls: "k-stmt", label: "STATEMENT" }
  },

  curve(a, b) {
    const mx = (a.x + b.x) / 2;
    const my = (a.y + b.y) / 2 + 6 + Math.hypot(a.x - b.x, a.y - b.y) * 0.08;
    return `M ${a.x} ${a.y} Q ${mx} ${my} ${b.x} ${b.y}`;
  },

  renderBoard(stage, state) {
    const nodes = state.deductionNodes || [];
    const conns = state.deductionConnections || [];
    const layout = this.loadLayout();
    const pos = {};
    nodes.forEach((n) => {
      const l = layout[n.id];
      pos[n.id] = { x: l ? l.x : n.xPercent, y: l ? l.y : n.yPercent };
    });
    const byId = {};
    nodes.forEach((n) => { byId[n.id] = n; });
    const selA = UiState.boardPinA;
    const selB = UiState.boardPinB;

    const stringsSvg = () => conns.map((c) => {
      const a = pos[c.nodeA], b = pos[c.nodeB];
      if (!a || !b) return "";
      return `<path data-a="${escapeHtml(c.nodeA)}" data-b="${escapeHtml(c.nodeB)}" class="string ${c.valid ? "valid" : "false"}" d="${this.curve(a, b)}" />`;
    }).join("");

    const preview = selA && selB && pos[selA] && pos[selB]
      ? `<path class="string preview" data-a="${escapeHtml(selA)}" data-b="${escapeHtml(selB)}" d="${this.curve(pos[selA], pos[selB])}" />` : "";

    stage.innerHTML = `
      <div class="two-col board-cols">
        <section class="panel">
          <div class="row" style="justify-content: space-between; margin-bottom: 10px;">
            <div>
              <h2 class="panel-title" style="margin-bottom:2px;"><i data-icon="board"></i> Deduction Board</h2>
              <p class="muted" style="font-size:0.86rem;">Click two cards, then <strong>Connect</strong>. Drag cards to arrange your theory. Wrong links become <em>unverified theories</em>.</p>
            </div>
            <button id="btn-connect-pins" class="btn btn-primary" ${selA && selB ? "" : "disabled"}><i data-icon="bolt"></i> Connect</button>
          </div>

          <div class="pin-status">
            <span class="slot a">${selA ? escapeHtml(byId[selA]?.label || "") : "Pick card A"}</span>
            <span class="slot-link">${Icon.svg("arrow", 16)}</span>
            <span class="slot b">${selB ? escapeHtml(byId[selB]?.label || "") : "Pick card B"}</span>
            ${(selA || selB) ? `<button id="btn-clear-pins" class="btn btn-sm btn-ghost">Clear</button>` : ""}
          </div>

          <div class="deduction-board" id="cork">
            <svg class="red-string-svg" viewBox="0 0 100 100" preserveAspectRatio="none" id="string-svg">
              ${stringsSvg()}${preview}
            </svg>
            ${nodes.length === 0
              ? `<div class="board-empty">${Icon.svg("board", 46)}<p>The board is empty.</p><small>Inspect clues and interview suspects to pin them here.</small></div>`
              : nodes.map((n, i) => {
                  const m = this.kindMeta[n.kind] || this.kindMeta.CLUE;
                  const p = pos[n.id];
                  return `
                    <div class="board-pin ${m.cls} ${selA === n.id ? "pin-a" : ""} ${selB === n.id ? "pin-b" : ""}" tabindex="0"
                         data-pin="${escapeHtml(n.id)}" style="left:${p.x}%; top:${p.y}%; --tilt:${((i * 37) % 7) - 3}deg;">
                      <span class="thumbtack"></span>
                      <span class="pin-kind">${Icon.svg(m.icon, 13)} ${m.label}</span>
                      <span class="pin-label">${escapeHtml(n.label)}</span>
                    </div>`;
                }).join("")}
          </div>
        </section>

        <aside class="stack">
          <section class="panel">
            <h3 class="panel-title">Connections <span class="count-chip">${conns.length}</span></h3>
            ${conns.length === 0
              ? `<p class="muted">No strings yet. Valid deductions award credits.</p>`
              : `<div class="stack">
                  ${conns.slice().reverse().map((c) => `
                    <article class="nb-entry ${c.valid ? "fact" : "theory"}">
                      <span class="nb-stamp">${Icon.svg(c.valid ? "check" : "bulb", 13)} ${c.valid ? "Confirmed" : "Unverified"}</span>
                      <h4>${escapeHtml(c.title)}</h4>
                      <p>${escapeHtml(c.summary)}</p>
                      <small class="mono">${escapeHtml(c.timeLabel)}</small>
                    </article>`).join("")}
                </div>`}
          </section>
        </aside>
      </div>
    `;

    this.bindBoard(stage, pos, conns);
  },

  bindBoard(stage, pos, conns) {
    const cork = document.getElementById("cork");
    const svg = document.getElementById("string-svg");
    const layout = this.loadLayout();

    const redraw = () => {
      svg.querySelectorAll("path").forEach((p) => {
        const a = pos[p.dataset.a], b = pos[p.dataset.b];
        if (a && b) p.setAttribute("d", this.curve(a, b));
      });
    };

    stage.querySelectorAll("[data-pin]").forEach((el) => {
      let drag = null;
      el.addEventListener("pointerdown", (e) => {
        drag = { sx: e.clientX, sy: e.clientY, moved: false, id: el.dataset.pin };
        el.setPointerCapture(e.pointerId);
        el.classList.add("dragging");
      });
      el.addEventListener("pointermove", (e) => {
        if (!drag) return;
        const dx = e.clientX - drag.sx, dy = e.clientY - drag.sy;
        if (!drag.moved && Math.hypot(dx, dy) < 5) return;
        drag.moved = true;
        const r = cork.getBoundingClientRect();
        const x = clamp((e.clientX - r.left) / r.width * 100, 6, 94);
        const y = clamp((e.clientY - r.top) / r.height * 100, 6, 94);
        pos[drag.id] = { x, y };
        el.style.left = x + "%";
        el.style.top = y + "%";
        redraw();
      });
      el.addEventListener("pointerup", () => {
        if (!drag) return;
        el.classList.remove("dragging");
        if (drag.moved) {
          layout[drag.id] = pos[drag.id];
          this.saveLayout(layout);
        } else {
          AudioSys.playClick();
          const id = drag.id;
          if (UiState.boardPinA === id) UiState.boardPinA = "";
          else if (UiState.boardPinB === id) UiState.boardPinB = "";
          else if (!UiState.boardPinA) UiState.boardPinA = id;
          else UiState.boardPinB = id;
          App.render();
        }
        drag = null;
      });
    });

    const clearBtn = document.getElementById("btn-clear-pins");
    if (clearBtn) clearBtn.onclick = () => { UiState.boardPinA = ""; UiState.boardPinB = ""; App.render(); };

    const connBtn = document.getElementById("btn-connect-pins");
    if (connBtn) {
      connBtn.onclick = async () => {
        const res = await App.dispatch("/api/deduction/connect", { nodeA: UiState.boardPinA, nodeB: UiState.boardPinB });
        if (res && res.ok) {
          UiState.boardPinA = "";
          UiState.boardPinB = "";
          App.render();
          const last = document.querySelector(".string:last-of-type");
          if (last) last.classList.add("snap");
        }
      };
    }
  }
};
