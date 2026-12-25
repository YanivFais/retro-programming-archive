import type { FlightEvent } from './physics';

type Effect = FlightEvent | 'crash' | 'fall' | 'win';

const MINOR = [0, 3, 5, 7, 10, 12, 15, 17];
const BASS = [0, 0, 7, 0, 5, 5, 3, 7];

/** Everything is synthesised, so the game ships no audio files. */
export class LanesSound {
  private ctx: AudioContext | null = null;
  private master!: GainNode;
  private engine!: OscillatorNode;
  private engineGain!: GainNode;
  private noise!: AudioBuffer;
  private nextNote = 0;
  private step = 0;

  /** Call from a key press or click; browsers block sound before one. */
  unlock(): void {
    if (this.ctx) {
      void this.ctx.resume();
      return;
    }
    if (!('AudioContext' in window)) return;
    const ctx = new AudioContext();
    this.ctx = ctx;
    this.master = ctx.createGain();
    this.master.connect(ctx.destination);

    this.engine = ctx.createOscillator();
    this.engine.type = 'sawtooth';
    this.engineGain = ctx.createGain();
    this.engineGain.gain.value = 0;
    const filter = ctx.createBiquadFilter();
    filter.type = 'lowpass';
    filter.frequency.value = 260;
    this.engine.connect(filter).connect(this.engineGain).connect(this.master);
    this.engine.start();

    this.noise = ctx.createBuffer(1, ctx.sampleRate, ctx.sampleRate);
    const data = this.noise.getChannelData(0);
    for (let i = 0; i < data.length; i++) data[i] = Math.random() * 2 - 1;
  }

  /** Run every frame: follows mute, engine speed and keeps the tune going. */
  update(muted: boolean, flying: boolean, speed: number, music: boolean, root: number): void {
    const ctx = this.ctx;
    if (!ctx) return;
    const now = ctx.currentTime;
    this.master.gain.setTargetAtTime(muted ? 0 : 0.8, now, 0.02);
    this.engineGain.gain.setTargetAtTime(flying ? 0.035 + speed * 0.004 : 0, now, 0.05);
    this.engine.frequency.setTargetAtTime(38 + speed * 6, now, 0.05);

    if (!flying || !music) {
      this.nextNote = 0;
      return;
    }
    if (this.nextNote < now) {
      this.nextNote = now + 0.05;
    }
    while (this.nextNote < now + 0.15) {
      const bar = Math.floor(this.step / 16);
      const shift = [0, 0, 5, 3][bar % 4];
      const at = this.nextNote - now;
      if (this.step % 2 === 0) {
        const semis = BASS[(this.step / 2) % 8] + shift;
        this.tone('triangle', root * 2 ** (semis / 12), 0.2, 0.16, at);
      }
      const note = MINOR[(this.step * 3 + bar * 2) % MINOR.length] + shift;
      if (this.step % 4 !== 3) this.tone('square', root * 4 * 2 ** (note / 12), 0.1, 0.022, at);
      this.nextNote += 0.125;
      this.step++;
    }
  }

  play(effect: Effect): void {
    switch (effect) {
      case 'jump':
        this.tone('square', 220, 0.18, 0.07, 0, 520);
        break;
      case 'land':
        this.tone('sine', 130, 0.12, 0.25, 0, 60);
        break;
      case 'boost':
        this.tone('sawtooth', 180, 0.45, 0.08, 0, 900);
        break;
      case 'sticky':
        this.tone('sawtooth', 160, 0.3, 0.09, 0, 50);
        break;
      case 'refill':
        [0, 4, 7, 12].forEach((n, i) => this.tone('square', 440 * 2 ** (n / 12), 0.12, 0.06, i * 0.06));
        break;
      case 'bump':
        this.tone('square', 90, 0.08, 0.1);
        break;
      case 'fall':
        this.tone('sine', 500, 1, 0.16, 0, 50);
        break;
      case 'win':
        [0, 4, 7, 12, 7, 12, 16].forEach((n, i) => this.tone('square', 330 * 2 ** (n / 12), 0.2, 0.07, i * 0.11));
        break;
      case 'crash':
        this.burst();
        break;
    }
  }

  destroy(): void {
    void this.ctx?.close();
    this.ctx = null;
  }

  private tone(type: OscillatorType, from: number, length: number, volume: number, delay = 0, to = from): void {
    const ctx = this.ctx;
    if (!ctx) return;
    const start = ctx.currentTime + delay;
    const osc = ctx.createOscillator();
    const gain = ctx.createGain();
    osc.type = type;
    osc.frequency.setValueAtTime(from, start);
    osc.frequency.exponentialRampToValueAtTime(to, start + length);
    gain.gain.setValueAtTime(volume, start);
    gain.gain.exponentialRampToValueAtTime(0.0005, start + length);
    osc.connect(gain).connect(this.master);
    osc.start(start);
    osc.stop(start + length);
  }

  private burst(): void {
    const ctx = this.ctx;
    if (!ctx) return;
    const now = ctx.currentTime;
    const src = ctx.createBufferSource();
    src.buffer = this.noise;
    const filter = ctx.createBiquadFilter();
    filter.type = 'lowpass';
    filter.frequency.setValueAtTime(2400, now);
    filter.frequency.exponentialRampToValueAtTime(80, now + 0.8);
    const gain = ctx.createGain();
    gain.gain.setValueAtTime(0.5, now);
    gain.gain.exponentialRampToValueAtTime(0.001, now + 0.9);
    src.connect(filter).connect(gain).connect(this.master);
    src.start(now);
    src.stop(now + 0.9);
  }
}
