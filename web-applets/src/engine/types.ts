export interface AppletMeta {
  id: string;
  title: string;
  subtitle: string;
  year: string;
  /** Path of the original Java source; leave out for games that never had one. */
  javaSourcePath?: string;
  /** Shown in place of the Java source for games made for this site. */
  originNote?: string;
  description: string;
  controls: string[];
  tags: string[];
  badge: string;
}

export interface AppletInstance {
  destroy(): void;
}

export interface AppletDefinition {
  meta: AppletMeta;
  mount(container: HTMLElement, audio: SoundBank): AppletInstance;
}

export interface SoundBank {
  muted: boolean;
  setMuted(muted: boolean): void;
  preload(basePath: string, names: string[]): void;
  play(key: string): void;
  stop(key: string): void;
  stopAll(): void;
}
