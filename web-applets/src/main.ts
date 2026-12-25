import './style.css';
import { astroLanesApplet } from './applets/astrolanes';
import { checkersApplet } from './applets/checkers';
import { ex4Applet } from './applets/ex4';
import { maze3dApplet } from './applets/maze3d';
import { pacman3dApplet } from './applets/pacman3d';
import { tanksApplet } from './applets/tanks';
import { tttApplet } from './applets/ttt';
import { world3dApplet } from './applets/world3d';
import { RetroSoundBank } from './engine/audio';
import type { AppletDefinition, AppletInstance } from './engine/types';

const APPLETS: AppletDefinition[] = [
  pacman3dApplet,
  maze3dApplet,
  world3dApplet,
  checkersApplet,
  tanksApplet,
  tttApplet,
  ex4Applet,
  astroLanesApplet,
];

const audio = new RetroSoundBank();
const root = document.querySelector<HTMLDivElement>('#app')!;

root.innerHTML = `
  <div class="app-layout">
    <header class="topbar">
      <div class="brand">
        <h1>
          Retro Java Applets
          <span class="brand-chip">HTML5 + TypeScript</span>
        </h1>
        <p>
          Classic 1999–2003 Java Applets by Yaniv Fais, recreated natively for modern browsers using TypeScript, HTML5 Canvas, and Web Audio.
        </p>
      </div>
      <div class="topbar-actions">
        <button class="btn" data-el="muteBtn">🔊 Sound: On</button>
      </div>
    </header>

    <div class="workspace-grid">
      <aside class="sidebar">
        <div class="sidebar-title">Games &amp; Applets (${APPLETS.length})</div>
        <div data-el="navList" style="display:flex;flex-direction:column;gap:6px;"></div>
      </aside>

      <main class="stage-panel">
        <div class="stage-header">
          <div>
            <h2 data-el="title"></h2>
            <p data-el="desc"></p>
          </div>
          <div class="meta-tags" data-el="tags"></div>
        </div>

        <div class="applet-mount" data-el="mount"></div>

        <div class="info-footer">
          <div class="info-box">
            <h3>Controls</h3>
            <ul data-el="controls"></ul>
          </div>
          <div class="info-box">
            <h3 data-el="sourceTitle"></h3>
            <code class="source-path" data-el="javaPath"></code>
            <p style="margin:8px 0 0;font-size:0.82rem;color:var(--muted);" data-el="yearNote"></p>
          </div>
        </div>
      </main>
    </div>
  </div>
`;

const navList = root.querySelector<HTMLElement>('[data-el="navList"]')!;
const muteBtn = root.querySelector<HTMLButtonElement>('[data-el="muteBtn"]')!;
const titleEl = root.querySelector<HTMLElement>('[data-el="title"]')!;
const descEl = root.querySelector<HTMLElement>('[data-el="desc"]')!;
const tagsEl = root.querySelector<HTMLElement>('[data-el="tags"]')!;
const mountEl = root.querySelector<HTMLElement>('[data-el="mount"]')!;
const controlsEl = root.querySelector<HTMLElement>('[data-el="controls"]')!;
const javaPathEl = root.querySelector<HTMLElement>('[data-el="javaPath"]')!;
const sourceTitleEl = root.querySelector<HTMLElement>('[data-el="sourceTitle"]')!;
const yearNoteEl = root.querySelector<HTMLElement>('[data-el="yearNote"]')!;

let activeInstance: AppletInstance | null = null;
let activeId = '';

function selectApplet(id: string): void {
  const def = APPLETS.find((a) => a.meta.id === id) ?? APPLETS[0];
  if (def.meta.id === activeId) return;

  activeInstance?.destroy();
  audio.stopAll();
  mountEl.innerHTML = '';

  activeId = def.meta.id;
  window.location.hash = def.meta.id;

  titleEl.textContent = `${def.meta.title} — ${def.meta.subtitle}`;
  descEl.textContent = def.meta.description;
  const javaPath = def.meta.javaSourcePath;
  sourceTitleEl.textContent = javaPath ? 'Original Java Applet Source' : 'About This Game';
  javaPathEl.textContent = javaPath ?? '';
  javaPathEl.hidden = !javaPath;
  yearNoteEl.textContent = def.meta.originNote ?? `Original Java Applet archive (${def.meta.year}).`;

  tagsEl.innerHTML = def.meta.tags.map((t) => `<span class="tag">${t}</span>`).join('');
  controlsEl.innerHTML = def.meta.controls.map((c) => `<li>${c}</li>`).join('');

  navList.querySelectorAll<HTMLButtonElement>('.applet-card-btn').forEach((btn) => {
    btn.classList.toggle('active', btn.dataset.id === def.meta.id);
  });

  activeInstance = def.mount(mountEl, audio);
}

for (const app of APPLETS) {
  const btn = document.createElement('button');
  btn.className = 'applet-card-btn';
  btn.dataset.id = app.meta.id;
  btn.innerHTML = `
    <div class="card-row">
      <span class="card-title">${app.meta.title}</span>
      <span class="card-badge">${app.meta.badge}</span>
    </div>
    <span class="card-sub">${app.meta.subtitle}</span>
  `;
  btn.addEventListener('click', () => selectApplet(app.meta.id));
  navList.appendChild(btn);
}

muteBtn.addEventListener('click', () => {
  audio.setMuted(!audio.muted);
  muteBtn.textContent = audio.muted ? '🔇 Sound: Off' : '🔊 Sound: On';
});

const initialHash = window.location.hash.replace(/^#/, '');
selectApplet(initialHash || APPLETS[0].meta.id);

window.addEventListener('hashchange', () => {
  const next = window.location.hash.replace(/^#/, '');
  if (next && next !== activeId) {
    selectApplet(next);
  }
});
