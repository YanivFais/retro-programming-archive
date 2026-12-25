import { generateMaze, type GeneratedMaze } from '../engine/mazeGen';
import { SoftwareRaycaster } from '../engine/raycaster';
import { loadRaycasterTextures, type TextureSet } from '../engine/textures';
import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

const RENDER_W = 500;
const RENDER_H = 300;

export const maze3dApplet: AppletDefinition = {
  meta: {
    id: 'maze-3d',
    title: 'Maze 3D Explorer',
    subtitle: 'Textured Raycasting Engine',
    year: '2000',
    javaSourcePath: 'java/applets/maze-3d/maze.java',
    badge: '3D Engine',
    description:
      'Pure first-person textured maze explorer based on the Java Maze raycaster (Jonathan Thomas GPL engine customized by Yaniv). Navigate from the blue entrance wall to the green exit portal with optional atmospheric lighting.',
    controls: [
      'W / Up: Move forward',
      'S / Down: Move backward',
      'A / D or Left / Right: Turn',
      'Q / E: Strafe left / right',
      'Tab / M: Toggle 2D overhead map',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'DDA Raycasting', 'Lighting'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/pacman/sound', ['launch', 'applause']);

    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>Maze Size
              <select data-el="size">
                <option value="11">11 × 11</option>
                <option value="17" selected>17 × 17</option>
                <option value="25">25 × 25</option>
              </select>
            </label>
            <label class="checkbox-pill">
              <input type="checkbox" checked data-el="fog" /> Distance Fog
            </label>
            <button class="btn primary" data-el="newBtn">New Maze</button>
            <button class="btn" data-el="mapBtn">Map (Tab)</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="timer">Time: 0.0s</span>
            <span class="pill" data-el="status">Reach the Green Exit</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="${RENDER_W}" height="${RENDER_H}" tabindex="0" data-el="canvas"></canvas>
          <div class="touch-dpad" aria-label="Touch controls">
            <button class="dpad-btn" data-key="ArrowUp">▲</button>
            <div class="dpad-row">
              <button class="dpad-btn" data-key="ArrowLeft">◀</button>
              <button class="dpad-btn" data-key="ArrowDown">▼</button>
              <button class="dpad-btn" data-key="ArrowRight">▶</button>
            </div>
          </div>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const sizeSelect = container.querySelector<HTMLSelectElement>('[data-el="size"]')!;
    const fogInput = container.querySelector<HTMLInputElement>('[data-el="fog"]')!;
    const newBtn = container.querySelector<HTMLButtonElement>('[data-el="newBtn"]')!;
    const mapBtn = container.querySelector<HTMLButtonElement>('[data-el="mapBtn"]')!;
    const timerEl = container.querySelector<HTMLElement>('[data-el="timer"]')!;
    const statusEl = container.querySelector<HTMLElement>('[data-el="status"]')!;

    const raycaster = new SoftwareRaycaster(RENDER_W, RENDER_H);
    let textures: TextureSet | null = null;
    let destroyed = false;
    let rafId = 0;

    let maze!: GeneratedMaze;
    let playerX = 1.5;
    let playerY = 1.5;
    let playerAngle = Math.PI / 2;
    let showMap = false;
    let won = false;
    let startTime = performance.now();
    let lastTick = performance.now();
    const keys = new Set<string>();

    const initMaze = () => {
      const sz = Number(sizeSelect.value) || 17;
      maze = generateMaze(sz, sz, 11, 9);
      playerX = maze.startX + 0.5;
      playerY = maze.startY + 0.5;
      playerAngle = Math.PI / 2;
      won = false;
      startTime = performance.now();
      statusEl.textContent = 'Reach the Green Exit Portal';
      statusEl.className = 'pill';
      audio.play('assets/pacman/sound/launch');
    };

    const canWalk = (cx: number, cy: number) =>
      cx >= 0 && cy >= 0 && cx < maze.width && cy < maze.height && maze.map[cy * maze.width + cx] < 0;

    const drawMap = () => {
      ctx.fillStyle = '#071127';
      ctx.fillRect(0, 0, RENDER_W, RENDER_H);
      const cellW = Math.floor(Math.min(RENDER_W / maze.width, RENDER_H / maze.height));
      const offX = Math.floor((RENDER_W - cellW * maze.width) / 2);
      const offY = Math.floor((RENDER_H - cellW * maze.height) / 2);

      for (let y = 0; y < maze.height; y++) {
        for (let x = 0; x < maze.width; x++) {
          const v = maze.map[y * maze.width + x];
          ctx.fillStyle = v === 0 ? '#22c55e' : v === 1 ? '#3b82f6' : v > 1 ? '#475569' : '#090d16';
          ctx.fillRect(offX + x * cellW, offY + y * cellW, cellW - 0.5, cellW - 0.5);
        }
      }

      ctx.fillStyle = '#38bdf8';
      ctx.beginPath();
      const px = offX + playerX * cellW;
      const py = offY + playerY * cellW;
      ctx.arc(px, py, Math.max(3, cellW * 0.38), 0, Math.PI * 2);
      ctx.fill();
      ctx.strokeStyle = '#facc15';
      ctx.lineWidth = 2;
      ctx.beginPath();
      ctx.moveTo(px, py);
      ctx.lineTo(px + Math.cos(playerAngle) * cellW * 0.8, py + Math.sin(playerAngle) * cellW * 0.8);
      ctx.stroke();
    };

    const frame = (now: number) => {
      if (destroyed) return;
      const dt = Math.min(0.05, (now - lastTick) / 1000);
      lastTick = now;

      if (!won) {
        timerEl.textContent = `Time: ${((now - startTime) / 1000).toFixed(1)}s`;
        const speed = 3.4 * dt;
        const rot = 2.4 * dt;
        if (keys.has('ArrowLeft') || keys.has('KeyA')) playerAngle -= rot;
        if (keys.has('ArrowRight') || keys.has('KeyD')) playerAngle += rot;

        let mx = 0;
        let my = 0;
        const cos = Math.cos(playerAngle);
        const sin = Math.sin(playerAngle);
        if (keys.has('ArrowUp') || keys.has('KeyW')) {
          mx += cos * speed;
          my += sin * speed;
        }
        if (keys.has('ArrowDown') || keys.has('KeyS')) {
          mx -= cos * speed;
          my -= sin * speed;
        }
        if (keys.has('KeyQ')) {
          mx += sin * speed;
          my -= cos * speed;
        }
        if (keys.has('KeyE')) {
          mx -= sin * speed;
          my += cos * speed;
        }

        const margin = 0.22;
        const stepAxis = (nx: number, ny: number) => {
          const tx = Math.floor(nx + Math.sign(nx - playerX) * margin);
          const ty = Math.floor(ny + Math.sign(ny - playerY) * margin);
          if (tx >= 0 && ty >= 0 && tx < maze.width && ty < maze.height && maze.map[ty * maze.width + tx] === 0) {
            won = true;
            statusEl.textContent = 'EXIT FOUND!';
            statusEl.className = 'pill ok';
            audio.play('assets/pacman/sound/applause');
            return;
          }
          if (
            canWalk(Math.floor(nx - margin), Math.floor(ny - margin)) &&
            canWalk(Math.floor(nx + margin), Math.floor(ny - margin)) &&
            canWalk(Math.floor(nx - margin), Math.floor(ny + margin)) &&
            canWalk(Math.floor(nx + margin), Math.floor(ny + margin))
          ) {
            playerX = nx;
            playerY = ny;
          }
        };
        if (mx !== 0) stepAxis(playerX + mx, playerY);
        if (my !== 0) stepAxis(playerX, playerY + my);
      }

      if (showMap) {
        drawMap();
      } else if (textures) {
        raycaster.render(
          ctx,
          {
            width: RENDER_W,
            height: RENDER_H,
            mapWidth: maze.width,
            mapHeight: maze.height,
            map: maze.map,
            floorMap: maze.floorMap,
            ceilingMap: maze.ceilingMap,
            playerX,
            playerY,
            playerAngle,
            sprites: [
              { x: maze.exitX + 0.5, y: maze.exitY - 0.5, textureIndex: 0, scale: 0.45 },
            ],
            fogEnabled: fogInput.checked,
            fogDistance: 10.5,
          },
          textures,
        );
      }

      if (won) {
        ctx.fillStyle = 'rgba(8, 10, 20, 0.72)';
        ctx.fillRect(0, 0, RENDER_W, RENDER_H);
        ctx.textAlign = 'center';
        ctx.fillStyle = '#4ade80';
        ctx.font = 'bold 26px system-ui, sans-serif';
        ctx.fillText('MAZE SOLVED!', RENDER_W / 2, RENDER_H / 2 - 12);
        ctx.fillStyle = '#e2e8f0';
        ctx.font = '15px system-ui, sans-serif';
        ctx.fillText('Click "New Maze" to generate another labyrinth', RENDER_W / 2, RENDER_H / 2 + 18);
      }

      rafId = requestAnimationFrame(frame);
    };

    const onKeyDown = (e: KeyboardEvent) => {
      if (['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'Tab'].includes(e.code)) e.preventDefault();
      if (e.code === 'Tab' || e.code === 'KeyM') {
        showMap = !showMap;
        return;
      }
      keys.add(e.code);
    };
    const onKeyUp = (e: KeyboardEvent) => keys.delete(e.code);
    const onNew = () => {
      initMaze();
      canvas.focus();
    };
    const onMap = () => {
      showMap = !showMap;
      canvas.focus();
    };

    window.addEventListener('keydown', onKeyDown);
    window.addEventListener('keyup', onKeyUp);
    newBtn.addEventListener('click', onNew);
    mapBtn.addEventListener('click', onMap);

    const dpadBtns = container.querySelectorAll<HTMLButtonElement>('.dpad-btn');
    const cleanups: Array<() => void> = [];
    dpadBtns.forEach((btn) => {
      const code = btn.dataset.key!;
      const down = (e: Event) => {
        e.preventDefault();
        keys.add(code);
      };
      const up = () => keys.delete(code);
      btn.addEventListener('pointerdown', down);
      btn.addEventListener('pointerup', up);
      btn.addEventListener('pointerleave', up);
      cleanups.push(() => {
        btn.removeEventListener('pointerdown', down);
        btn.removeEventListener('pointerup', up);
        btn.removeEventListener('pointerleave', up);
      });
    });

    initMaze();
    loadRaycasterTextures(12, 10, 6).then((tex) => {
      if (!destroyed) textures = tex;
    });
    rafId = requestAnimationFrame(frame);

    return {
      destroy() {
        destroyed = true;
        cancelAnimationFrame(rafId);
        window.removeEventListener('keydown', onKeyDown);
        window.removeEventListener('keyup', onKeyUp);
        newBtn.removeEventListener('click', onNew);
        mapBtn.removeEventListener('click', onMap);
        cleanups.forEach((fn) => fn());
      },
    };
  },
};
