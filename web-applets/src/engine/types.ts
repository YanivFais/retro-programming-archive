export interface AppletMeta {
  id: string;
  title: string;
  subtitle: string;
  year: string;
  javaSourcePath: string;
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
