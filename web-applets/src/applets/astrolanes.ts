import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';
import { DEMOS } from '../lanes/demos';
import { STEP_DT, decodeDemo, newFlight, stepFlight, type Controls, type Flight, type FlightEvent, type FlightStatus } from '../lanes/physics';
import { LanesRenderer, SURFACE_COLOR, VIEW_H, VIEW_W } from '../lanes/renderer';
import { ROUTES } from '../lanes/routes';
import { LanesSound } from '../lanes/sound';

type Mode = 'menu' | 'playing' | 'paused' | 'ended';
type Action = 'left' | 'right' | 'faster' | 'slower' | 'jump';

const KEYS: Record<string, Action> = {
  ArrowLeft: 'left',
  KeyA: 'left',
  ArrowRight: 'right',
  KeyD: 'right',
  ArrowUp: 'faster',
  KeyW: 'faster',
  ArrowDown: 'slower',
  KeyS: 'slower',
  Space: 'jump',
};

const ENDINGS: Record<Exclude<FlightStatus, 'flying' | 'won'>, [string, string]> = {
  crashed: ['Ship destroyed', 'Blocks and burning tiles are both fatal. Slow down or jump sooner.'],
  fell: ['Lost in space', 'You left the road. More speed makes a longer jump.'],
  'no-oxygen': ['Out of oxygen', 'Fly faster, or cross a blue refill tile on the way.'],
  'no-fuel': ['Out of fuel', 'Cross a blue refill tile before the tank runs dry.'],
};

const BEST_KEY = 'astro-lanes-best';

function loadBest(): Record<string, number> {
  try {
    const saved: unknown = JSON.parse(localStorage.getItem(BEST_KEY) ?? '{}');
    return saved && typeof saved === 'object' ? (saved as Record<string, number>) : {};
  } catch {
    return {};
  }
}

function saveBest(best: Record<string, number>): void {
  try {
    localStorage.setItem(BEST_KEY, JSON.stringify(best));
  } catch {
    // Private browsing: best times last until the page closes.
  }
}

export const astroLanesApplet: AppletDefinition = {
  meta: {
    id: 'astro-lanes',
    title: 'Astro Lanes',
    subtitle: 'Space Road Jumping Game',
    year: '2026',
    originNote:
      'A new game made for this site, in the spirit of SkyRoads (Bluemoon, 1993). The code, graphics, sounds and all ten routes are original.',
    badge: 'New Game',
    description:
      'Fly a small ship along roads hanging in space. Control your speed, jump the gaps, read the surface ahead and reach the gate before oxygen or fuel runs out. Ten routes, each with its own gravity.',
    controls: [
      'Up / Down (or W / S): Faster / slower. The ship holds its speed',
      'Left / Right (or A / D): Steer',
      'Space: Jump. Hold it to jump again on landing',
      'R: Restart route, P: Pause, Esc: Route list',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', '3D Projection', 'Synth Audio'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <button class="btn" data-el="routesBtn">Routes</button>
            <button class="btn" data-el="restartBtn">Restart (R)</button>
            <button class="btn" data-el="pauseBtn" style="min-width:104px">Pause (P)</button>
            <button class="btn" data-el="demoBtn">Watch demo</button>
            <label class="checkbox-pill"><input type="checkbox" checked data-el="music" /> Music</label>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="routeName"></span>
            <span class="pill" data-el="timer"></span>
            <span class="pill" data-el="best"></span>
          </div>
        </div>
        <div class="canvas-stage">
          <div class="lanes-screen" data-el="screen">
            <canvas width="${VIEW_W}" height="${VIEW_H}" tabindex="0" aria-label="Astro Lanes game view" data-el="canvas"></canvas>
            <div class="lanes-overlay" data-el="overlay"></div>
          </div>
          <div class="lanes-touch" data-el="touch" aria-label="Touch controls">
            <div>
              <button class="dpad-btn" data-act="left" aria-label="Left">◀</button>
              <button class="dpad-btn" data-act="right" aria-label="Right">▶</button>
            </div>
            <div>
              <button class="dpad-btn" data-act="slower" aria-label="Slower">▼</button>
              <button class="dpad-btn" data-act="faster" aria-label="Faster">▲</button>
              <button class="dpad-btn lanes-jump" data-act="jump">Jump</button>
            </div>
          </div>
        </div>
      </div>
    `;

    const el = <T extends HTMLElement>(name: string) => container.querySelector<T>(`[data-el="${name}"]`)!;
    const canvas = el<HTMLCanvasElement>('canvas');
    const screen = el('screen');
    const overlay = el('overlay');
    const pauseBtn = el<HTMLButtonElement>('pauseBtn');
    const demoBtn = el<HTMLButtonElement>('demoBtn');
    const restartBtn = el<HTMLButtonElement>('restartBtn');
    const musicInput = el<HTMLInputElement>('music');
    const routeNameEl = el('routeName');
    const timerEl = el('timer');
    const bestEl = el('best');

    const renderer = new LanesRenderer(canvas.getContext('2d')!);
    const sound = new LanesSound();
    const best = loadBest();
    const held = new Set<Action>();
    const abort = new AbortController();
    const { signal } = abort;

    let mode: Mode = 'menu';
    let routeIndex = 0;
    let demo = false;
    let flight: Flight = newFlight(ROUTES[0]);
    let previous: Flight = { ...flight };
    let controls: Controls = { steer: 0, throttle: 0, jump: false };
    let wreck = -1;
    let endedFor = 0;
    let backlog = 0;
    let lastFrame = performance.now();
    let time = 0;
    let rafId = 0;

    const routeKey = (i: number) => ROUTES[i].name;

    const refreshBar = () => {
      const record = best[routeKey(routeIndex)];
      routeNameEl.textContent = `${routeIndex + 1}. ${ROUTES[routeIndex].name}`;
      bestEl.textContent = record ? `Best: ${record.toFixed(1)}s` : 'Best: none';
      bestEl.className = record ? 'pill ok' : 'pill';
      pauseBtn.textContent = mode === 'paused' ? 'Resume (P)' : 'Pause (P)';
      pauseBtn.disabled = mode !== 'playing' && mode !== 'paused';
      restartBtn.disabled = mode === 'menu';
      demoBtn.disabled = mode === 'menu';
      screen.classList.toggle('menu', mode === 'menu');
    };

    const setOverlay = (html: string) => {
      overlay.innerHTML = html;
      overlay.hidden = html === '';
      overlay.scrollTop = 0;
      overlay.querySelector<HTMLButtonElement>('[data-primary]')?.focus({ preventScroll: true });
    };

    const start = (index: number, asDemo = false) => {
      sound.unlock();
      routeIndex = index;
      demo = asDemo;
      flight = newFlight(ROUTES[index]);
      previous = { ...flight };
      controls = { steer: 0, throttle: 0, jump: false };
      wreck = -1;
      endedFor = 0;
      backlog = 0;
      held.clear();
      renderer.reset();
      mode = 'playing';
      setOverlay('');
      refreshBar();
      // On a phone the route list is much taller than the game that replaces it.
      screen.parentElement?.scrollIntoView({ block: 'nearest' });
      canvas.focus({ preventScroll: true });
    };

    const showMenu = () => {
      mode = 'menu';
      demo = false;
      held.clear();
      const cards = ROUTES.map((r, i) => {
        const record = best[routeKey(i)];
        const level = '●'.repeat(r.difficulty) + '○'.repeat(5 - r.difficulty);
        return `
          <button class="lanes-route" data-route="${i}" style="--route:${r.theme.nebula}" ${i === routeIndex ? 'data-primary' : ''}>
            <strong>${i + 1}. ${r.name}</strong>
            <span aria-label="Difficulty ${r.difficulty} of 5">${level}</span>
            <span>${r.tagline}</span>
            <span class="lanes-best">${record ? `Best ${record.toFixed(1)}s` : ''}</span>
          </button>`;
      }).join('');
      const legend = (
        [
          ['boost', 'Boost: faster than full speed'],
          ['sticky', 'Tar: slows you down'],
          ['ice', 'Ice: no steering'],
          ['burn', 'Burning: destroys the ship'],
          ['refill', 'Refill: oxygen and fuel'],
        ] as const
      )
        .map(([key, text]) => `<span><i style="background:${SURFACE_COLOR[key]}"></i>${text}</span>`)
        .join('');
      setOverlay(`
        <h3>Choose a route</h3>
        <div class="lanes-routes">${cards}</div>
        <div class="lanes-legend">${legend}</div>
      `);
      refreshBar();
    };

    const setPaused = (paused: boolean) => {
      if (paused && mode === 'playing') {
        mode = 'paused';
        held.clear();
        setOverlay(`
          <h3>Paused</h3>
          <div class="lanes-buttons">
            <button class="btn primary" data-do="resume" data-primary>Resume</button>
            <button class="btn" data-do="restart">Restart</button>
            <button class="btn" data-do="menu">Routes</button>
          </div>`);
      } else if (!paused && mode === 'paused') {
        sound.unlock();
        mode = 'playing';
        setOverlay('');
        canvas.focus({ preventScroll: true });
      }
      refreshBar();
    };

    const showEnding = () => {
      const seconds = flight.ticks * STEP_DT;
      const again = `<button class="btn" data-do="restart">Fly again</button>`;
      const menu = `<button class="btn" data-do="menu">Routes</button>`;
      if (demo) {
        setOverlay(`
          <h3>Demo finished</h3>
          <p>Your turn on ${ROUTES[routeIndex].name}.</p>
          <div class="lanes-buttons">
            <button class="btn primary" data-do="restart" data-primary>Fly it yourself</button>${menu}
          </div>`);
      } else if (flight.status === 'won') {
        const key = routeKey(routeIndex);
        const record = !best[key] || seconds < best[key];
        if (record) {
          best[key] = seconds;
          saveBest(best);
        }
        const done = ROUTES.filter((_, i) => best[routeKey(i)]).length;
        const next =
          routeIndex + 1 < ROUTES.length
            ? `<button class="btn primary" data-do="next" data-primary>Next: ${ROUTES[routeIndex + 1].name}</button>`
            : '';
        setOverlay(`
          <h3>Route complete</h3>
          <p>${seconds.toFixed(1)} seconds${record ? ', your best so far' : `. Your best is ${best[key].toFixed(1)}`}. ${done} of ${ROUTES.length} routes finished.</p>
          <div class="lanes-buttons">${next}${again}${menu}</div>`);
      } else if (flight.status !== 'flying') {
        const [title, hint] = ENDINGS[flight.status];
        const percent = Math.min(99, Math.floor((flight.z / ROUTES[routeIndex].rows.length) * 100));
        setOverlay(`
          <h3>${title}</h3>
          <p>You made it ${percent}% of the way. ${hint}</p>
          <div class="lanes-buttons">
            <button class="btn primary" data-do="restart" data-primary>Try again</button>${menu}
          </div>`);
      }
      refreshBar();
    };

    const finishFlight = () => {
      mode = 'ended';
      endedFor = 0;
      if (flight.status === 'won') sound.play('win');
      else if (flight.status === 'crashed') {
        wreck = 0;
        sound.play('crash');
      } else sound.play('fall');
    };

    const tick = () => {
      const route = ROUTES[routeIndex];
      previous = { ...flight };
      controls = demo
        ? decodeDemo(DEMOS[routeIndex], flight.ticks)
        : {
            steer: Number(held.has('right')) - Number(held.has('left')),
            throttle: Number(held.has('faster')) - Number(held.has('slower')),
            jump: held.has('jump'),
          };
      const events: FlightEvent[] = [];
      stepFlight(route, flight, controls, events);
      for (const e of events) sound.play(e);
      if (flight.status !== 'flying') finishFlight();
    };

    const frame = (now: number) => {
      rafId = requestAnimationFrame(frame);
      const dt = Math.min(0.1, (now - lastFrame) / 1000);
      lastFrame = now;
      const running = mode === 'playing';
      if (mode !== 'paused') time += dt;

      if (running) {
        backlog += dt;
        while (backlog >= STEP_DT && mode === 'playing') {
          backlog -= STEP_DT;
          tick();
        }
      } else if (mode === 'ended') {
        const before = endedFor;
        endedFor += dt;
        if (wreck >= 0) wreck += dt;
        // Let the explosion or the glide through the gate play out first.
        if (before < 0.9 && endedFor >= 0.9) showEnding();
      }

      const mix = mode === 'playing' ? backlog / STEP_DT : 1;
      const lerp = (a: number, b: number) => a + (b - a) * mix;
      const glide = mode === 'ended' && flight.status === 'won' ? flight.speed * endedFor : 0;
      let banner = '';
      if (mode === 'playing' && demo) banner = 'Demo flight';
      else if (mode === 'playing' && flight.speed === 0 && flight.ticks > 20) {
        banner = flight.z < 3 ? 'Hold Up to launch, Space to jump' : 'Hold Up to move';
      }
      renderer.draw(ROUTES[routeIndex], {
        flight,
        x: lerp(previous.x, flight.x),
        y: lerp(previous.y, flight.y),
        z: lerp(previous.z, flight.z) + glide,
        steer: mode === 'playing' ? controls.steer : 0,
        thrust: mode === 'playing' && controls.throttle > 0 && flight.fuel > 0,
        wreck,
        time,
        banner,
      });
      timerEl.textContent = `Time: ${(flight.ticks * STEP_DT).toFixed(1)}s`;
      sound.update(audio.muted, mode === 'playing', flight.speed, musicInput.checked, ROUTES[routeIndex].theme.root);
    };

    const perform = (what: string | undefined) => {
      if (what === 'resume') setPaused(false);
      else if (what === 'restart') start(routeIndex);
      else if (what === 'next') start(routeIndex + 1);
      else if (what === 'menu') showMenu();
    };

    overlay.addEventListener('click', (e) => {
      const button = (e.target as HTMLElement).closest('button');
      if (!button) return;
      if (button.dataset.route) start(Number(button.dataset.route));
      else perform(button.dataset.do);
    });
    el('routesBtn').addEventListener('click', showMenu);
    restartBtn.addEventListener('click', () => start(routeIndex));
    pauseBtn.addEventListener('click', () => setPaused(mode === 'playing'));
    demoBtn.addEventListener('click', () => start(routeIndex, true));
    musicInput.addEventListener('change', () => {
      if (mode === 'playing') canvas.focus({ preventScroll: true });
    });

    window.addEventListener(
      'keydown',
      (e) => {
        if (e.ctrlKey || e.metaKey || e.altKey) return;
        if (e.code === 'Escape' && mode !== 'menu') showMenu();
        else if (e.code === 'KeyP' && !e.repeat) setPaused(mode === 'playing');
        else if (e.code === 'KeyR' && mode !== 'menu' && !e.repeat) start(routeIndex);
        else if (mode === 'playing' && KEYS[e.code]) {
          held.add(KEYS[e.code]);
          e.preventDefault();
        } else if (mode === 'ended' && KEYS[e.code] && (e.repeat || endedFor < 0.9)) {
          // A jump key still held from the flight must not press "Try again".
          e.preventDefault();
        }
      },
      { signal },
    );
    window.addEventListener(
      'keyup',
      (e) => {
        const action = KEYS[e.code];
        if (!action) return;
        held.delete(action);
        // Stops Space from pressing whichever button was clicked last.
        if (mode === 'playing' || mode === 'ended') {
          if (!overlay.contains(document.activeElement)) e.preventDefault();
        }
      },
      { signal },
    );
    window.addEventListener('blur', () => setPaused(true), { signal });
    document.addEventListener('visibilitychange', () => document.hidden && setPaused(true), { signal });

    el('touch')
      .querySelectorAll<HTMLButtonElement>('[data-act]')
      .forEach((button) => {
        const action = button.dataset.act as Action;
        button.addEventListener('pointerdown', (e) => {
          e.preventDefault();
          if (mode === 'playing') held.add(action);
        });
        for (const type of ['pointerup', 'pointercancel', 'pointerleave', 'lostpointercapture']) {
          button.addEventListener(type, () => held.delete(action));
        }
        button.addEventListener('contextmenu', (e) => e.preventDefault());
      });

    showMenu();
    rafId = requestAnimationFrame(frame);

    return {
      destroy() {
        cancelAnimationFrame(rafId);
        abort.abort();
        sound.destroy();
      },
    };
  },
};
