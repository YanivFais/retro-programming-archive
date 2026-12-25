import type { SoundBank } from './types';

/**
 * Lightweight retro WAV audio manager for converted Java .au clips.
 * Gracefully handles browser autoplay restrictions and missing files.
 */
export class RetroSoundBank implements SoundBank {
  public muted = false;
  private cache = new Map<string, HTMLAudioElement>();

  public setMuted(muted: boolean): void {
    this.muted = muted;
    if (muted) {
      this.stopAll();
    }
  }

  public preload(basePath: string, names: string[]): void {
    for (const name of names) {
      const key = `${basePath}/${name}`;
      if (!this.cache.has(key)) {
        const audio = new Audio(`${import.meta.env.BASE_URL}${basePath}/${name}.wav`);
        audio.preload = 'auto';
        this.cache.set(key, audio);
      }
    }
  }

  public play(key: string): void {
    if (this.muted) return;
    let audio = this.cache.get(key);
    if (!audio) {
      audio = new Audio(`${import.meta.env.BASE_URL}${key}.wav`);
      this.cache.set(key, audio);
    }
    try {
      audio.currentTime = 0;
      void audio.play().catch(() => {
        // Ignore browser autoplay policy errors before first user gesture
      });
    } catch {
      // Ignore playback errors
    }
  }

  public stop(key: string): void {
    const audio = this.cache.get(key);
    if (audio) {
      audio.pause();
      audio.currentTime = 0;
    }
  }

  public stopAll(): void {
    for (const audio of this.cache.values()) {
      audio.pause();
      audio.currentTime = 0;
    }
  }
}
