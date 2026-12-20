// Typewriter text reveal. Click the text (or press Space/Enter) to finish instantly.
const Typewriter = {
  active: null,
  speed: 17, // ms per character

  loadSpeed() {
    try {
      const v = localStorage.getItem("ah_type_speed");
      if (v) this.speed = Number(v);
    } catch (e) { /* ignore */ }
  },

  // Types `text` into `el`. If `skip` is true, shows it all instantly.
  run(el, text, { skip = false, onDone = null, sound = true } = {}) {
    this.cancel();
    if (!el) return;
    const finish = () => {
      el.textContent = text;
      el.classList.remove("typing");
      if (this.active && this.active.el === el) this.active = null;
      if (onDone) onDone();
    };
    if (skip || this.speed <= 0 || document.body.classList.contains("fx-reduced")) {
      finish();
      return;
    }
    el.classList.add("typing");
    el.textContent = "";
    let i = 0;
    const job = { el, finish, timer: null };
    const tick = () => {
      i += 1;
      el.textContent = text.slice(0, i);
      if (sound && i % 3 === 0 && typeof AudioSys !== "undefined") AudioSys.playTick();
      if (i >= text.length) { finish(); return; }
      const ch = text[i - 1];
      const pause = ".!?".includes(ch) ? 190 : (",;:".includes(ch) ? 90 : 0);
      job.timer = setTimeout(tick, this.speed + pause);
    };
    job.timer = setTimeout(tick, this.speed);
    el.onclick = () => this.skip();
    this.active = job;
  },

  skip() {
    if (this.active) {
      clearTimeout(this.active.timer);
      this.active.finish();
      return true;
    }
    return false;
  },

  cancel() {
    if (this.active) {
      clearTimeout(this.active.timer);
      this.active = null;
    }
  }
};
