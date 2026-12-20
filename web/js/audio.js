// 100% offline procedural Web Audio synthesizer driven by C++ settings.
// Rain bed, per-room drone, thunder, door / paper / stamp foley and UI sounds.
const AudioSys = {
  ctx: null,
  ambientOsc: null,
  ambientOsc2: null,
  ambientGain: null,
  rainGain: null,
  noiseBuf: null,
  settings: { masterVolume: 80, musicVolume: 60, sfxVolume: 85, muted: false },

  roomPitch: { lab_302: 58, library: 49, hostel: 52, prof_office: 44, security_room: 62, menu: 55 },

  ensureContext() {
    if (!this.ctx && (window.AudioContext || window.webkitAudioContext)) {
      const Ctx = window.AudioContext || window.webkitAudioContext;
      this.ctx = new Ctx();
    }
    if (this.ctx && this.ctx.state === "suspended") {
      this.ctx.resume().catch(() => {});
    }
  },

  musicVol() {
    return this.settings.muted ? 0 : (this.settings.masterVolume / 100) * (this.settings.musicVolume / 100);
  },

  applySettings(settings) {
    if (!settings) return;
    this.settings = settings;
    if (this.ambientGain && this.ctx) {
      this.ambientGain.gain.setTargetAtTime(this.musicVol() * 0.05, this.ctx.currentTime, 0.1);
    }
    if (this.rainGain && this.ctx) {
      this.rainGain.gain.setTargetAtTime(this.musicVol() * 0.045, this.ctx.currentTime, 0.2);
    }
  },

  makeNoise() {
    if (this.noiseBuf) return this.noiseBuf;
    const len = this.ctx.sampleRate * 2;
    const buf = this.ctx.createBuffer(1, len, this.ctx.sampleRate);
    const d = buf.getChannelData(0);
    for (let i = 0; i < len; i++) d[i] = Math.random() * 2 - 1;
    this.noiseBuf = buf;
    return buf;
  },

  startAmbience() {
    this.ensureContext();
    if (!this.ctx || this.ambientOsc) return;

    // low moody drone (two detuned oscillators)
    const filter = this.ctx.createBiquadFilter();
    const gain = this.ctx.createGain();
    filter.type = "lowpass";
    filter.frequency.value = 190;
    gain.gain.value = 0;

    const osc = this.ctx.createOscillator();
    osc.type = "triangle";
    osc.frequency.value = this.roomPitch.menu;
    const osc2 = this.ctx.createOscillator();
    osc2.type = "sine";
    osc2.frequency.value = this.roomPitch.menu * 1.498;
    osc2.detune.value = 7;

    // slow tremolo
    const lfo = this.ctx.createOscillator();
    const lfoGain = this.ctx.createGain();
    lfo.frequency.value = 0.12;
    lfoGain.gain.value = 40;
    lfo.connect(lfoGain);
    lfoGain.connect(filter.frequency);
    lfo.start();

    osc.connect(filter);
    osc2.connect(filter);
    filter.connect(gain);
    gain.connect(this.ctx.destination);
    osc.start();
    osc2.start();

    // rain bed: looping filtered noise
    const src = this.ctx.createBufferSource();
    src.buffer = this.makeNoise();
    src.loop = true;
    const bp = this.ctx.createBiquadFilter();
    bp.type = "bandpass";
    bp.frequency.value = 2400;
    bp.Q.value = 0.4;
    const rg = this.ctx.createGain();
    rg.gain.value = 0;
    src.connect(bp);
    bp.connect(rg);
    rg.connect(this.ctx.destination);
    src.start();

    this.ambientOsc = osc;
    this.ambientOsc2 = osc2;
    this.ambientGain = gain;
    this.rainGain = rg;
    this.applySettings(this.settings);
  },

  // change the drone's pitch to match the location/mood
  setRoom(id) {
    if (!this.ctx || !this.ambientOsc) return;
    const f = this.roomPitch[id] || this.roomPitch.menu;
    const t = this.ctx.currentTime;
    this.ambientOsc.frequency.setTargetAtTime(f, t, 0.8);
    this.ambientOsc2.frequency.setTargetAtTime(f * 1.498, t, 0.8);
  },

  playTone(freq, duration = 0.09, type = "sine", scale = 0.12, delay = 0) {
    if (this.settings.muted) return;
    this.ensureContext();
    if (!this.ctx) return;

    const vol = (this.settings.masterVolume / 100) * (this.settings.sfxVolume / 100) * scale;
    if (vol <= 0.001) return;

    const t0 = this.ctx.currentTime + delay;
    const osc = this.ctx.createOscillator();
    const gain = this.ctx.createGain();
    osc.type = type;
    osc.frequency.setValueAtTime(freq, t0);
    gain.gain.setValueAtTime(vol, t0);
    gain.gain.exponentialRampToValueAtTime(0.0001, t0 + duration);

    osc.connect(gain);
    gain.connect(this.ctx.destination);
    osc.start(t0);
    osc.stop(t0 + duration);
  },

  playNoise(duration = 0.2, freq = 1200, q = 0.8, scale = 0.2, type = "bandpass", sweepTo = null) {
    if (this.settings.muted) return;
    this.ensureContext();
    if (!this.ctx) return;
    const vol = (this.settings.masterVolume / 100) * (this.settings.sfxVolume / 100) * scale;
    if (vol <= 0.001) return;
    const t0 = this.ctx.currentTime;
    const src = this.ctx.createBufferSource();
    src.buffer = this.makeNoise();
    const f = this.ctx.createBiquadFilter();
    f.type = type;
    f.frequency.setValueAtTime(freq, t0);
    if (sweepTo) f.frequency.exponentialRampToValueAtTime(sweepTo, t0 + duration);
    f.Q.value = q;
    const g = this.ctx.createGain();
    g.gain.setValueAtTime(vol, t0);
    g.gain.exponentialRampToValueAtTime(0.0001, t0 + duration);
    src.connect(f);
    f.connect(g);
    g.connect(this.ctx.destination);
    src.start(t0, Math.random());
    src.stop(t0 + duration);
  },

  playClick() { this.playTone(440, 0.05, "triangle", 0.07); },
  playHover() { this.playTone(880, 0.025, "sine", 0.025); },
  playTick() { this.playTone(1500 + Math.random() * 300, 0.012, "square", 0.012); },
  playClue() {
    this.playTone(523.25, 0.11, "sine", 0.12);
    this.playTone(659.25, 0.16, "sine", 0.11, 0.08);
    this.playTone(1046.5, 0.3, "sine", 0.05, 0.16);
  },
  playSuccess() {
    this.playTone(523.25, 0.1, "sine", 0.1);
    this.playTone(659.25, 0.1, "sine", 0.1, 0.08);
    this.playTone(783.99, 0.18, "sine", 0.11, 0.16);
    this.playTone(1046.5, 0.3, "sine", 0.08, 0.26);
  },
  playTwist() {
    this.playTone(196, 0.18, "sawtooth", 0.09);
    this.playTone(155.56, 0.28, "sawtooth", 0.1, 0.15);
    this.playTone(98, 0.6, "sawtooth", 0.08, 0.35);
  },
  playEnding(rank) {
    if (rank === "S" || rank === "A") this.playSuccess();
    else this.playTwist();
  },
  playAlert() { this.playTone(220, 0.14, "sawtooth", 0.07); },
  playWrong() {
    this.playTone(180, 0.16, "square", 0.06);
    this.playTone(140, 0.24, "square", 0.06, 0.12);
  },
  playDoor() {
    this.playNoise(0.35, 260, 1.2, 0.35, "lowpass", 90);
    this.playTone(70, 0.3, "sine", 0.18, 0.05);
    this.playNoise(0.12, 900, 2, 0.12, "bandpass", null);
  },
  playPaper() { this.playNoise(0.22, 3200, 0.6, 0.13, "highpass", 6000); },
  playStamp() {
    this.playTone(90, 0.22, "sine", 0.3);
    this.playNoise(0.12, 500, 0.8, 0.25, "lowpass", 160);
  },
  playThunder() {
    this.playNoise(2.2, 380, 0.7, 0.5, "lowpass", 60);
    this.playTone(48, 1.4, "sine", 0.22);
  },
  playFootsteps() {
    for (let i = 0; i < 4; i++) {
      this.playNoise(0.07, 320, 1.4, 0.16, "lowpass", 120);
      // spaced via tone delays (noise has no delay param)
    }
  },
  playUnlock() {
    this.playTone(392, 0.08, "triangle", 0.1);
    this.playTone(587.33, 0.14, "triangle", 0.1, 0.09);
  }
};
