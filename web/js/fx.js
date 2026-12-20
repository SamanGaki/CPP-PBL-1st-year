// Visual effects: weather canvas, lightning, screen shake, toasts, scene cards, curtain fades.
// Pure presentation — contains no game logic.
const Fx = {
  canvas: null,
  ctx: null,
  w: 0,
  h: 0,
  drops: [],
  motes: [],
  bursts: [],
  mood: "rain",       // rain | storm | dust | embers | ash | none
  quality: "full",    // full | reduced
  lightningTimer: null,
  last: 0,

  init() {
    this.canvas = document.getElementById("fx-canvas");
    this.ctx = this.canvas.getContext("2d");
    try { this.quality = localStorage.getItem("ah_fx") || "full"; } catch (e) { /* ignore */ }
    document.body.classList.toggle("fx-reduced", this.quality === "reduced");
    window.addEventListener("resize", () => this.resize());
    this.resize();
    this.seed();
    requestAnimationFrame((t) => this.loop(t));
    this.scheduleLightning();
    Icon.hydrate();
  },

  setQuality(q) {
    this.quality = q;
    try { localStorage.setItem("ah_fx", q); } catch (e) { /* ignore */ }
    document.body.classList.toggle("fx-reduced", q === "reduced");
    this.seed();
  },

  resize() {
    const dpr = Math.min(window.devicePixelRatio || 1, 2);
    this.w = window.innerWidth;
    this.h = window.innerHeight;
    this.canvas.width = this.w * dpr;
    this.canvas.height = this.h * dpr;
    this.canvas.style.width = this.w + "px";
    this.canvas.style.height = this.h + "px";
    this.ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  },

  setMood(mood) {
    if (this.mood === mood) return;
    this.mood = mood;
    this.seed();
    document.body.dataset.mood = mood;
  },

  seed() {
    const scale = this.quality === "reduced" ? 0.35 : 1;
    const rainCount = { rain: 90, storm: 240, dust: 0, embers: 0, ash: 0, none: 0 }[this.mood] || 0;
    this.drops = Array.from({ length: Math.round(rainCount * scale) }, () => this.newDrop(true));
    const moteCount = { rain: 22, storm: 12, dust: 70, embers: 80, ash: 90, none: 0 }[this.mood] || 0;
    this.motes = Array.from({ length: Math.round(moteCount * scale) }, () => this.newMote(true));
  },

  newDrop(randomY) {
    return {
      x: Math.random() * (this.w + 200) - 100,
      y: randomY ? Math.random() * this.h : -20,
      len: 10 + Math.random() * 18,
      v: 14 + Math.random() * 14,
      a: 0.08 + Math.random() * 0.22
    };
  },

  newMote(randomY) {
    const up = this.mood === "embers";
    return {
      x: Math.random() * this.w,
      y: randomY ? Math.random() * this.h : (up ? this.h + 10 : -10),
      r: 0.6 + Math.random() * 2.2,
      vx: (Math.random() - 0.5) * 0.35,
      vy: up ? -(0.3 + Math.random() * 0.9) : (this.mood === "ash" ? 0.25 + Math.random() * 0.7 : (Math.random() - 0.5) * 0.18),
      a: 0.08 + Math.random() * 0.35,
      ph: Math.random() * Math.PI * 2
    };
  },

  loop(t) {
    requestAnimationFrame((tt) => this.loop(tt));
    if (document.hidden || this.mood === "none") {
      if (this.mood === "none") this.ctx.clearRect(0, 0, this.w, this.h);
      return;
    }
    if (t - this.last < 30) return; // ~33 fps is plenty for ambience
    this.last = t;
    const ctx = this.ctx;
    ctx.clearRect(0, 0, this.w, this.h);

    // rain
    ctx.lineWidth = 1;
    const slant = this.mood === "storm" ? 0.28 : 0.16;
    for (const d of this.drops) {
      ctx.strokeStyle = `rgba(170, 200, 235, ${d.a})`;
      ctx.beginPath();
      ctx.moveTo(d.x, d.y);
      ctx.lineTo(d.x - d.len * slant, d.y + d.len);
      ctx.stroke();
      d.y += d.v;
      d.x -= d.v * slant;
      if (d.y > this.h + 20) Object.assign(d, this.newDrop(false));
    }

    // motes / dust / embers / ash
    for (const m of this.motes) {
      m.ph += 0.02;
      m.x += m.vx + Math.sin(m.ph) * 0.2;
      m.y += m.vy;
      let color = "255, 220, 160";
      if (this.mood === "embers") color = "255, 170, 80";
      if (this.mood === "ash") color = "190, 190, 200";
      if (this.mood === "rain" || this.mood === "storm") color = "150, 190, 230";
      ctx.fillStyle = `rgba(${color}, ${m.a * (0.6 + 0.4 * Math.sin(m.ph * 2))})`;
      ctx.beginPath();
      ctx.arc(m.x, m.y, m.r, 0, Math.PI * 2);
      ctx.fill();
      if (m.y < -12 || m.y > this.h + 12 || m.x < -12 || m.x > this.w + 12) Object.assign(m, this.newMote(false));
    }

    // click bursts
    for (let i = this.bursts.length - 1; i >= 0; i--) {
      const b = this.bursts[i];
      b.x += b.vx; b.y += b.vy; b.vy += 0.06; b.life -= 0.02;
      if (b.life <= 0) { this.bursts.splice(i, 1); continue; }
      ctx.fillStyle = `rgba(${b.c}, ${b.life})`;
      ctx.beginPath();
      ctx.arc(b.x, b.y, b.r * b.life, 0, Math.PI * 2);
      ctx.fill();
    }
  },

  // sparkle burst at client coordinates
  burst(x, y, rgb = "255, 210, 127", n = 22) {
    if (this.quality === "reduced") n = 8;
    for (let i = 0; i < n; i++) {
      const ang = Math.random() * Math.PI * 2;
      const sp = 0.8 + Math.random() * 3.2;
      this.bursts.push({ x, y, vx: Math.cos(ang) * sp, vy: Math.sin(ang) * sp - 1, r: 1.5 + Math.random() * 3, life: 1, c: rgb });
    }
  },

  burstAtElement(el, rgb, n) {
    if (!el) return;
    const r = el.getBoundingClientRect();
    this.burst(r.left + r.width / 2, r.top + r.height / 2, rgb, n);
  },

  scheduleLightning() {
    clearTimeout(this.lightningTimer);
    const gap = this.mood === "storm" ? 5000 + Math.random() * 8000 : 16000 + Math.random() * 22000;
    this.lightningTimer = setTimeout(() => {
      if (!document.hidden && this.mood !== "none" && this.mood !== "embers" && this.mood !== "dust") this.lightning();
      this.scheduleLightning();
    }, gap);
  },

  lightning() {
    const el = document.getElementById("fx-flash");
    el.style.setProperty("--flash", "rgba(190, 215, 255, 0.5)");
    el.classList.remove("go");
    void el.offsetWidth;
    el.classList.add("go");
    setTimeout(() => { if (typeof AudioSys !== "undefined") AudioSys.playThunder(); }, 350 + Math.random() * 700);
  },

  flash(color = "rgba(255, 255, 255, 0.4)") {
    const el = document.getElementById("fx-flash");
    el.style.setProperty("--flash", color);
    el.classList.remove("go");
    void el.offsetWidth;
    el.classList.add("go");
  },

  shake(target) {
    const el = target || document.getElementById("app");
    el.classList.remove("shake");
    void el.offsetWidth;
    el.classList.add("shake");
    setTimeout(() => el.classList.remove("shake"), 600);
  },

  // ---------- toasts ----------
  toast({ kind = "info", title = "", text = "", icon = "bulb", ms = 4600 }) {
    const stack = document.getElementById("toast-stack");
    if (!stack) return;
    // collapse duplicates
    const key = kind + title + text;
    const dup = Array.from(stack.children).find((c) => c.dataset.key === key);
    if (dup) dup.remove();

    const el = document.createElement("div");
    el.className = `toast toast-${kind}`;
    el.dataset.key = key;
    el.innerHTML = `
      <span class="toast-ico">${Icon.svg(icon, 22)}</span>
      <span class="toast-body"><strong>${escapeHtml(title)}</strong>${text ? `<span>${escapeHtml(text)}</span>` : ""}</span>
      <span class="toast-bar" style="animation-duration:${ms}ms"></span>
    `;
    el.onclick = () => this.dismissToast(el);
    stack.appendChild(el);
    while (stack.children.length > 5) stack.firstChild.remove();
    setTimeout(() => this.dismissToast(el), ms);
  },

  dismissToast(el) {
    if (!el || !el.parentNode || el.classList.contains("out")) return;
    el.classList.add("out");
    setTimeout(() => el.remove(), 350);
  },

  // ---------- big scene title card (e.g., entering a room) ----------
  sceneCard(title, subtitle = "", ms = 2100) {
    const el = document.getElementById("scene-card");
    el.innerHTML = `<div class="scene-card-inner"><span class="scene-rule"></span><h2>${escapeHtml(title)}</h2><p>${escapeHtml(subtitle)}</p><span class="scene-rule"></span></div>`;
    el.classList.remove("hidden", "out");
    void el.offsetWidth;
    el.classList.add("in");
    clearTimeout(this._sceneT);
    this._sceneT = setTimeout(() => {
      el.classList.remove("in");
      el.classList.add("out");
      setTimeout(() => el.classList.add("hidden"), 600);
    }, ms);
  },

  // fade to black, run cb in the dark, fade back
  async curtain(cb, ms = 320) {
    const c = document.getElementById("fade-curtain");
    c.classList.add("on");
    await new Promise((r) => setTimeout(r, ms));
    try { await cb(); } finally {
      await new Promise((r) => setTimeout(r, 60));
      c.classList.remove("on");
    }
  },

  // animated number
  countUp(el, from, to, ms = 900, suffix = "") {
    if (!el) return;
    const start = performance.now();
    const step = (now) => {
      const p = Math.min(1, (now - start) / ms);
      const eased = 1 - Math.pow(1 - p, 3);
      el.textContent = Math.round(from + (to - from) * eased) + suffix;
      if (p < 1) requestAnimationFrame(step);
    };
    requestAnimationFrame(step);
  }
};
