import { generateMaze, type GeneratedMaze } from '../engine/mazeGen';
import { SoftwareRaycaster, type SpriteEntity } from '../engine/raycaster';
import { loadRaycasterTextures, type TextureSet } from '../engine/textures';
import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

interface Monster {
  x: number;
  y: number;
  prevX: number;
  prevY: number;
  dir: number; // 0=N, 1=S, 2=W, 3=E
}

const RENDER_W = 500;
const RENDER_H = 300;
const OBJ_PELLET = 0;
const OBJ_POWER = 1;
const OBJ_GHOST_FRONT = 2;
const OBJ_GHOST_BACK = 3;
const OBJ_GHOST_SCARED_FRONT = 4;
const OBJ_GHOST_SCARED_BACK = 5;

export const pacman3dApplet: AppletDefinition = {
  meta: {
    id: 'pacman-3d',
    title: 'Pac-Man 3D',
    subtitle: 'First-Person Textured Raycaster',
    year: '2000',
    javaSourcePath: 'java/applets/pacman-3d/pacman.java',
    badge: '3D Raycaster',
    description:
      'First-person 3D Pac-Man built on a software DDA raycasting engine with procedural mazes, textured walls/floors/ceilings, roaming ghosts, power-pill eat mode, and a toggleable TAB radar map.',
    controls: [
      'W / Up: Move forward',
      'S / Down: Move backward',
      'A / D or Left / Right: Turn',
      'Q / E or Shift+Arrows: Strafe',
      'Tab / M: Toggle 2D radar map',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'Software Raycaster', 'Procedural Maze'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/pacman/sound', [
      'launch',
      'eatnormal',
      'caneat',
      'hdead',
      'hrescue',
      'gameover',
      'applause',
      'hwrkdone',
    ]);

    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>Maze Size
              <select data-el="size">
                <option value="11">11 × 11 (Quick)</option>
                <option value="15" selected>15 × 15 (Classic)</option>
                <option value="21">21 × 21 (Large)</option>
              </select>
            </label>
            <label>Ghosts
              <input type="range" min="1" max="8" value="4" data-el="ghosts" />
              <span data-el="ghostsVal">4</span>
            </label>
            <button class="btn primary" data-el="newBtn">New Maze</button>
            <button class="btn" data-el="mapBtn">Map (Tab)</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="score">Score: 0</span>
            <span class="pill" data-el="pellets">Pellets: 0</span>
            <span class="pill" data-el="status">Loading textures...</span>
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
    const ghostsInput = container.querySelector<HTMLInputElement>('[data-el="ghosts"]')!;
    const ghostsVal = container.querySelector<HTMLElement>('[data-el="ghostsVal"]')!;
    const newBtn = container.querySelector<HTMLButtonElement>('[data-el="newBtn"]')!;
    const mapBtn = container.querySelector<HTMLButtonElement>('[data-el="mapBtn"]')!;
    const scoreEl = container.querySelector<HTMLElement>('[data-el="score"]')!;
    const pelletsEl = container.querySelector<HTMLElement>('[data-el="pellets"]')!;
    const statusEl = container.querySelector<HTMLElement>('[data-el="status"]')!;

    const raycaster = new SoftwareRaycaster(RENDER_W, RENDER_H);
    let textures: TextureSet | null = null;
    let destroyed = false;
    let rafId = 0;

    let maze!: GeneratedMaze;
    let objectsMap!: Int32Array;
    let monsters: Monster[] = [];
    let playerX = 1.5;
    let playerY = 1.5;
    let playerAngle = Math.PI / 2;
    let score = 0;
    let eatingUntil = 0;
    let showMap = false;
    let gameOver: 'none' | 'won' | 'lost' = 'none';
    let lastTick = performance.now();
    let monsterStepProgress = 0;
    let remainingPellets = 0;

    const keys = new Set<string>();

    const canWalk = (cx: number, cy: number): boolean => {
      if (cx < 0 || cy < 0 || cx >= maze.width || cy >= maze.height) return false;
      return maze.map[cy * maze.width + cx] < 0;
    };

    const spawnMonsters = (count: number) => {
      monsters = [];
      const openCells: { x: number; y: number }[] = [];
      for (let y = 1; y < maze.height - 1; y++) {
        for (let x = 1; x < maze.width - 1; x++) {
          if (maze.map[y * maze.width + x] < 0) {
            const dist = Math.hypot(x + 0.5 - playerX, y + 0.5 - playerY);
            if (dist > 3.5) openCells.push({ x, y });
          }
        }
      }
      for (let i = 0; i < count && openCells.length > 0; i++) {
        const pick = openCells.splice(Math.floor(Math.random() * openCells.length), 1)[0];
        monsters.push({
          x: pick.x,
          y: pick.y,
          prevX: pick.x,
          prevY: pick.y,
          dir: Math.floor(Math.random() * 4),
        });
      }
    };

    const initGame = () => {
      const sz = Number(sizeSelect.value) || 15;
      const ghostCount = Number(ghostsInput.value) || 4;
      maze = generateMaze(sz, sz, 11, 9);
      objectsMap = new Int32Array(maze.width * maze.height).fill(-1);

      playerX = maze.startX + 0.5;
      playerY = maze.startY + 0.5;
      playerAngle = Math.PI / 2;
      score = 0;
      eatingUntil = 0;
      gameOver = 'none';
      monsterStepProgress = 0;

      // Populate pellets and power pills (object 1) matching Java logic
      let pelletCount = 0;
      const open: number[] = [];
      for (let y = 1; y < maze.height - 1; y++) {
        for (let x = 1; x < maze.width - 1; x++) {
          const i = y * maze.width + x;
          if (maze.map[i] < 0 && !(x === maze.startX && y === maze.startY)) {
            objectsMap[i] = OBJ_PELLET;
            open.push(i);
            pelletCount++;
          }
        }
      }
      // Place 4 power pills
      const powerCount = Math.min(4, open.length);
      for (let k = 0; k < powerCount; k++) {
        const idx = open.splice(Math.floor(Math.random() * open.length), 1)[0];
        objectsMap[idx] = OBJ_POWER;
      }
      remainingPellets = pelletCount;

      spawnMonsters(ghostCount);
      updateHud();
      audio.play('assets/pacman/sound/launch');
    };

    const updateHud = () => {
      scoreEl.textContent = `Score: ${score}`;
      pelletsEl.textContent = `Pellets: ${remainingPellets}`;
      const now = performance.now();
      if (gameOver === 'won') {
        statusEl.textContent = 'EXIT REACHED — YOU WIN!';
        statusEl.className = 'pill ok';
      } else if (gameOver === 'lost') {
        statusEl.textContent = 'CAUGHT BY GHOST!';
        statusEl.className = 'pill danger';
      } else if (eatingUntil > now) {
        const sec = Math.ceil((eatingUntil - now) / 1000);
        statusEl.textContent = `POWER MODE: ${sec}s`;
        statusEl.className = 'pill warn';
      } else {
        statusEl.textContent = 'Find Exit (Green Portal) or Clear Pellets';
        statusEl.className = 'pill';
      }
    };

    const stepMonsters = () => {
      const deltas = [
        { dx: 0, dy: -1 },
        { dx: 0, dy: 1 },
        { dx: -1, dy: 0 },
        { dx: 1, dy: 0 },
      ];
      const opposite = [1, 0, 3, 2];
      const px = Math.floor(playerX);
      const py = Math.floor(playerY);
      const scared = eatingUntil > performance.now();

      for (const m of monsters) {
        m.prevX = m.x;
        m.prevY = m.y;

        const valid: number[] = [];
        for (let d = 0; d < 4; d++) {
          if (canWalk(m.x + deltas[d].dx, m.y + deltas[d].dy)) {
            valid.push(d);
          }
        }
        if (valid.length === 0) continue;

        const nonReverse = valid.length > 1 ? valid.filter((d) => d !== opposite[m.dir]) : valid;
        // Slight bias toward chasing player (or fleeing when scared)
        if (Math.random() < 0.55) {
          nonReverse.sort((a, b) => {
            const da = Math.hypot(m.x + deltas[a].dx - px, m.y + deltas[a].dy - py);
            const db = Math.hypot(m.x + deltas[b].dx - px, m.y + deltas[b].dy - py);
            return scared ? db - da : da - db;
          });
          m.dir = nonReverse[0];
        } else {
          m.dir = nonReverse[Math.floor(Math.random() * nonReverse.length)];
        }

        m.x += deltas[m.dir].dx;
        m.y += deltas[m.dir].dy;
      }
    };

    const drawMap = () => {
      ctx.fillStyle = '#071127';
      ctx.fillRect(0, 0, RENDER_W, RENDER_H);

      const cellW = Math.floor(Math.min(RENDER_W / maze.width, RENDER_H / maze.height));
      const offX = Math.floor((RENDER_W - cellW * maze.width) / 2);
      const offY = Math.floor((RENDER_H - cellW * maze.height) / 2);

      for (let y = 0; y < maze.height; y++) {
        for (let x = 0; x < maze.width; x++) {
          const v = maze.map[y * maze.width + x];
          if (v === 0) ctx.fillStyle = '#22c55e'; // exit
          else if (v === 1) ctx.fillStyle = '#3b82f6'; // entrance
          else if (v > 1) ctx.fillStyle = '#334155'; // wall
          else ctx.fillStyle = '#0b1020'; // path
          ctx.fillRect(offX + x * cellW, offY + y * cellW, cellW - 0.5, cellW - 0.5);

          const obj = objectsMap[y * maze.width + x];
          if (obj === OBJ_PELLET) {
            ctx.fillStyle = '#f8fafc';
            ctx.beginPath();
            ctx.arc(offX + (x + 0.5) * cellW, offY + (y + 0.5) * cellW, Math.max(1.5, cellW * 0.16), 0, Math.PI * 2);
            ctx.fill();
          } else if (obj === OBJ_POWER) {
            ctx.fillStyle = '#fb923c';
            ctx.fillRect(
              offX + x * cellW + cellW * 0.25,
              offY + y * cellW + cellW * 0.25,
              cellW * 0.5,
              cellW * 0.5,
            );
          }
        }
      }

      // Draw ghosts
      const scared = eatingUntil > performance.now();
      for (const m of monsters) {
        const mx = m.prevX + (m.x - m.prevX) * monsterStepProgress + 0.5;
        const my = m.prevY + (m.y - m.prevY) * monsterStepProgress + 0.5;
        ctx.fillStyle = scared ? '#38bdf8' : '#ef4444';
        ctx.beginPath();
        ctx.arc(offX + mx * cellW, offY + my * cellW, Math.max(3, cellW * 0.36), 0, Math.PI * 2);
        ctx.fill();
      }

      // Draw Pac-Man wedge
      ctx.fillStyle = '#facc15';
      ctx.beginPath();
      const px = offX + playerX * cellW;
      const py = offY + playerY * cellW;
      ctx.moveTo(px, py);
      ctx.arc(px, py, Math.max(4, cellW * 0.42), playerAngle + 0.45, playerAngle + Math.PI * 2 - 0.45);
      ctx.closePath();
      ctx.fill();
    };

    const drawOverlay = () => {
      if (gameOver === 'none') return;
      ctx.fillStyle = 'rgba(8, 10, 20, 0.72)';
      ctx.fillRect(0, 0, RENDER_W, RENDER_H);
      ctx.textAlign = 'center';
      ctx.fillStyle = gameOver === 'won' ? '#4ade80' : '#f87171';
      ctx.font = 'bold 28px system-ui, sans-serif';
      ctx.fillText(gameOver === 'won' ? 'MAZE CLEARED!' : 'GAME OVER', RENDER_W / 2, RENDER_H / 2 - 14);
      ctx.fillStyle = '#e2e8f0';
      ctx.font = '16px system-ui, sans-serif';
      ctx.fillText(`Final Score: ${score}  •  Press Enter or New Maze`, RENDER_W / 2, RENDER_H / 2 + 20);
    };

    const update = (dt: number) => {
      if (gameOver !== 'none') return;

      const moveSpeed = 3.2 * dt;
      const rotSpeed = 2.35 * dt;
      const strafing = keys.has('ShiftLeft') || keys.has('ShiftRight');

      if (keys.has('ArrowLeft') && !strafing) playerAngle -= rotSpeed;
      if (keys.has('ArrowRight') && !strafing) playerAngle += rotSpeed;
      if (keys.has('KeyA') && !strafing) playerAngle -= rotSpeed;
      if (keys.has('KeyD') && !strafing) playerAngle += rotSpeed;

      let moveX = 0;
      let moveY = 0;
      const cos = Math.cos(playerAngle);
      const sin = Math.sin(playerAngle);

      if (keys.has('ArrowUp') || keys.has('KeyW')) {
        moveX += cos * moveSpeed;
        moveY += sin * moveSpeed;
      }
      if (keys.has('ArrowDown') || keys.has('KeyS')) {
        moveX -= cos * moveSpeed;
        moveY -= sin * moveSpeed;
      }
      if (keys.has('KeyQ') || (strafing && (keys.has('ArrowLeft') || keys.has('KeyA')))) {
        moveX += sin * moveSpeed;
        moveY -= cos * moveSpeed;
      }
      if (keys.has('KeyE') || (strafing && (keys.has('ArrowRight') || keys.has('KeyD')))) {
        moveX -= sin * moveSpeed;
        moveY += cos * moveSpeed;
      }

      // Collision with wall margin, plus exit check
      const margin = 0.22;
      const tryMove = (nx: number, ny: number) => {
        const cx = Math.floor(nx + Math.sign(nx - playerX) * margin);
        const cy = Math.floor(ny + Math.sign(ny - playerY) * margin);
        if (cx >= 0 && cy >= 0 && cx < maze.width && cy < maze.height) {
          const tile = maze.map[cy * maze.width + cx];
          if (tile === 0) {
            gameOver = 'won';
            score += 5000;
            audio.play('assets/pacman/sound/applause');
            updateHud();
            return;
          }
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

      if (moveX !== 0) tryMove(playerX + moveX, playerY);
      if (moveY !== 0) tryMove(playerX, playerY + moveY);

      // Collect pellets / power pills
      const cellIdx = Math.floor(playerY) * maze.width + Math.floor(playerX);
      const item = objectsMap[cellIdx];
      if (item >= 0) {
        objectsMap[cellIdx] = -1;
        remainingPellets--;
        if (item === OBJ_POWER) {
          score += 2500;
          eatingUntil = performance.now() + 10000;
          audio.play('assets/pacman/sound/caneat');
        } else {
          score += 100;
          audio.play('assets/pacman/sound/eatnormal');
        }
        if (remainingPellets <= 0) {
          gameOver = 'won';
          score += 5000;
          audio.play('assets/pacman/sound/hwrkdone');
        }
      }

      // Update monsters
      monsterStepProgress += dt * 1.45;
      if (monsterStepProgress >= 1) {
        monsterStepProgress -= 1;
        stepMonsters();
      }

      // Monster collisions
      const scared = eatingUntil > performance.now();
      for (let i = monsters.length - 1; i >= 0; i--) {
        const m = monsters[i];
        const mx = m.prevX + (m.x - m.prevX) * monsterStepProgress + 0.5;
        const my = m.prevY + (m.y - m.prevY) * monsterStepProgress + 0.5;
        if (Math.hypot(mx - playerX, my - playerY) < 0.52) {
          if (scared) {
            monsters.splice(i, 1);
            score += 4000;
            audio.play('assets/pacman/sound/hrescue');
          } else {
            gameOver = 'lost';
            audio.play('assets/pacman/sound/hdead');
            break;
          }
        }
      }

      updateHud();
    };

    const frame = (now: number) => {
      if (destroyed) return;
      const dt = Math.min(0.05, (now - lastTick) / 1000);
      lastTick = now;

      update(dt);

      if (showMap) {
        drawMap();
      } else if (textures) {
        const sprites: SpriteEntity[] = [];
        for (let y = 0; y < maze.height; y++) {
          for (let x = 0; x < maze.width; x++) {
            const obj = objectsMap[y * maze.width + x];
            if (obj >= 0) {
              sprites.push({
                x: x + 0.5,
                y: y + 0.5,
                textureIndex: obj,
                scale: obj === OBJ_POWER ? 0.52 : 0.36,
              });
            }
          }
        }
        const scared = eatingUntil > now;
        for (const m of monsters) {
          const mx = m.prevX + (m.x - m.prevX) * monsterStepProgress + 0.5;
          const my = m.prevY + (m.y - m.prevY) * monsterStepProgress + 0.5;
          // Choose front/back ghost sprite based on movement relative to player
          const moveDx = m.x - m.prevX;
          const moveDy = m.y - m.prevY;
          const towardPlayer = (playerX - mx) * moveDx + (playerY - my) * moveDy >= 0;
          const texIdx = scared
            ? towardPlayer
              ? OBJ_GHOST_SCARED_FRONT
              : OBJ_GHOST_SCARED_BACK
            : towardPlayer
              ? OBJ_GHOST_FRONT
              : OBJ_GHOST_BACK;
          sprites.push({ x: mx, y: my, textureIndex: texIdx, scale: 0.78 });
        }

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
            sprites,
            fogEnabled: true,
            fogDistance: 12,
          },
          textures,
        );
      }

      drawOverlay();
      rafId = requestAnimationFrame(frame);
    };

    const onKeyDown = (e: KeyboardEvent) => {
      if (['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'Tab', 'Space'].includes(e.code)) {
        e.preventDefault();
      }
      if (e.code === 'Tab' || e.code === 'KeyM') {
        showMap = !showMap;
        return;
      }
      if (e.code === 'Enter' && gameOver !== 'none') {
        initGame();
        return;
      }
      keys.add(e.code);
    };

    const onKeyUp = (e: KeyboardEvent) => {
      keys.delete(e.code);
    };

    const onGhostsChange = () => {
      ghostsVal.textContent = ghostsInput.value;
    };

    const onNew = () => {
      initGame();
      canvas.focus();
    };

    const onMapToggle = () => {
      showMap = !showMap;
      canvas.focus();
    };

    window.addEventListener('keydown', onKeyDown);
    window.addEventListener('keyup', onKeyUp);
    ghostsInput.addEventListener('input', onGhostsChange);
    newBtn.addEventListener('click', onNew);
    mapBtn.addEventListener('click', onMapToggle);

    // Touch / pointer D-pad support
    const dpadBtns = container.querySelectorAll<HTMLButtonElement>('.dpad-btn');
    const dpadHandlers: Array<() => void> = [];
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
      dpadHandlers.push(() => {
        btn.removeEventListener('pointerdown', down);
        btn.removeEventListener('pointerup', up);
        btn.removeEventListener('pointerleave', up);
      });
    });

    initGame();
    loadRaycasterTextures(12, 10, 6).then((tex) => {
      if (destroyed) return;
      textures = tex;
      updateHud();
    });
    rafId = requestAnimationFrame(frame);

    return {
      destroy() {
        destroyed = true;
        cancelAnimationFrame(rafId);
        window.removeEventListener('keydown', onKeyDown);
        window.removeEventListener('keyup', onKeyUp);
        ghostsInput.removeEventListener('input', onGhostsChange);
        newBtn.removeEventListener('click', onNew);
        mapBtn.removeEventListener('click', onMapToggle);
        dpadHandlers.forEach((fn) => fn());
      },
    };
  },
};
