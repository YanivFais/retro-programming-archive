import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

interface TankState {
  x: number;
  y: number; // ground height from bottom
  angle: number;
  speed: number;
  name: string;
  color: string;
}

interface Projectile {
  x0: number;
  y0: number;
  vx: number;
  vy: number;
  t: number;
  trail: Array<{ x: number; y: number }>;
  color: string;
}

const W = 700;
const H = 420;
const GRAVITY = 9.8 * 6; // scaled cleanly for 700x420 canvas

function deg2rad(d: number): number {
  return (d * Math.PI) / 180;
}

function generateTerrain(): number[] {
  const heights = new Array<number>(W).fill(80);
  let h = 90 + Math.random() * 140;
  let i = 0;
  while (i < W) {
    const segLen = (Math.floor(Math.random() * 5) + 1) * 5;
    const delta = Math.floor(Math.random() * 5) - 2;
    for (let s = 0; s < segLen && i < W; s++, i++) {
      h = Math.max(45, Math.min(H - 95, h + delta));
      heights[i] = h;
    }
  }
  return heights;
}

/**
 * Port of Tanks/playComputer.java ballistic solver with realistic slight variance.
 */
function solveCpuShot(from: TankState, to: TankState): { angle: number; speed: number } {
  const dx = to.x - from.x;
  const dy = to.y - from.y;
  const minAngle = dx >= 0 ? 15 : 95;
  const maxAngle = dx >= 0 ? 80 : 165;

  for (let speed = 40; speed <= 260; speed += 4) {
    for (let angle = minAngle; angle <= maxAngle; angle += 2) {
      const rad = deg2rad(angle);
      const vx = speed * Math.cos(rad);
      const vy = speed * Math.sin(rad);
      const disc = vy * vy - 2 * GRAVITY * dy;
      if (disc < 0) continue;
      const t = (vy + Math.sqrt(disc)) / GRAVITY;
      const landedX = vx * t;
      if (Math.abs(landedX - dx) < 10) {
        return {
          angle,
          speed: Math.round(speed + (Math.random() * 14 - 7)),
        };
      }
    }
  }
  return { angle: dx >= 0 ? 45 : 135, speed: 120 };
}

export const tanksApplet: AppletDefinition = {
  meta: {
    id: 'tanks',
    title: 'Tanks Artillery',
    subtitle: '2D Ballistic Terrain Combat',
    year: '2000',
    javaSourcePath: 'java/applets/tanks/TanksGame/TanksGame.java',
    badge: 'Arcade',
    description:
      'Turn-based 2D artillery duel ported from TanksGame.java, Tank.java, Shoot.java, and playComputer.java. Adjust barrel angle and muzzle velocity over procedural mountain terrain against a ballistic-solving CPU or a friend.',
    controls: [
      'Left / Right or slider: Aim barrel angle (0°–180°)',
      'Up / Down or slider: Adjust power (20–260)',
      'Space / Enter or Fire button: Launch shell',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'Projectile Physics', 'Ballistics AI'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/tanks/sound', ['launch', 'launch2', 'explode', 'applause', 'hdead']);

    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>Mode
              <select data-el="mode">
                <option value="1" selected>1 Player vs CPU</option>
                <option value="2">2 Players (Local)</option>
              </select>
            </label>
            <label>Angle <strong data-el="angleVal">45°</strong>
              <input type="range" min="0" max="180" value="45" data-el="angle" />
            </label>
            <label>Power <strong data-el="speedVal">120</strong>
              <input type="range" min="20" max="260" value="120" data-el="speed" />
            </label>
            <label class="checkbox-pill">
              <input type="checkbox" checked data-el="trace" /> Trajectory Trace
            </label>
            <button class="btn primary" data-el="fireBtn">Fire!</button>
            <button class="btn" data-el="newBtn">New Terrain</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="turn">Turn: Player 1</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="${W}" height="${H}" tabindex="0" data-el="canvas"></canvas>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const modeSel = container.querySelector<HTMLSelectElement>('[data-el="mode"]')!;
    const angleSlider = container.querySelector<HTMLInputElement>('[data-el="angle"]')!;
    const speedSlider = container.querySelector<HTMLInputElement>('[data-el="speed"]')!;
    const angleVal = container.querySelector<HTMLElement>('[data-el="angleVal"]')!;
    const speedVal = container.querySelector<HTMLElement>('[data-el="speedVal"]')!;
    const traceChk = container.querySelector<HTMLInputElement>('[data-el="trace"]')!;
    const fireBtn = container.querySelector<HTMLButtonElement>('[data-el="fireBtn"]')!;
    const newBtn = container.querySelector<HTMLButtonElement>('[data-el="newBtn"]')!;
    const turnEl = container.querySelector<HTMLElement>('[data-el="turn"]')!;

    let terrain = generateTerrain();
    let tanks: [TankState, TankState];
    let turn: 0 | 1 = 0;
    let projectile: Projectile | null = null;
    let lastTrails: Array<{ points: Array<{ x: number; y: number }>; color: string }> = [];
    let explosion: { x: number; y: number; r: number; maxR: number } | null = null;
    let winner: string | null = null;
    let destroyed = false;
    let rafId = 0;
    let lastTime = performance.now();
    let cpuTimer: number | null = null;

    const syncControls = () => {
      const t = tanks[turn];
      angleSlider.value = String(t.angle);
      speedSlider.value = String(t.speed);
      angleVal.textContent = `${t.angle}°`;
      speedVal.textContent = `${t.speed}`;
      if (winner) {
        turnEl.textContent = `${winner} Wins!`;
        turnEl.className = 'pill ok';
      } else {
        turnEl.textContent = `Turn: ${t.name}`;
        turnEl.className = turn === 0 ? 'pill warn' : 'pill danger';
      }
    };

    const initGame = () => {
      if (cpuTimer !== null) clearTimeout(cpuTimer);
      terrain = generateTerrain();
      const x1 = 45 + Math.floor(Math.random() * 140);
      const x2 = W - 55 - Math.floor(Math.random() * 140);
      tanks = [
        { x: x1, y: terrain[x1], angle: 45, speed: 120, name: 'Ginges Han', color: '#facc15' },
        {
          x: x2,
          y: terrain[x2],
          angle: 135,
          speed: 120,
          name: modeSel.value === '1' ? 'CPU Mau' : 'Mau',
          color: '#ef4444',
        },
      ];
      turn = 0;
      projectile = null;
      lastTrails = [];
      explosion = null;
      winner = null;
      syncControls();
    };

    const fire = () => {
      if (projectile || explosion || winner) return;
      const t = tanks[turn];
      const rad = deg2rad(t.angle);
      const barrelX = t.x + Math.cos(rad) * 16;
      const barrelY = H - t.y - 6 - Math.sin(rad) * 16;
      projectile = {
        x0: barrelX,
        y0: barrelY,
        vx: t.speed * Math.cos(rad),
        vy: t.speed * Math.sin(rad),
        t: 0,
        trail: [{ x: barrelX, y: barrelY }],
        color: t.color,
      };
      audio.play(turn === 0 ? 'assets/tanks/sound/launch' : 'assets/tanks/sound/launch2');
    };

    const drawTank = (t: TankState) => {
      const baseY = H - t.y;
      ctx.fillStyle = t.color;
      ctx.fillRect(t.x - 11, baseY - 8, 22, 8);
      ctx.fillRect(t.x - 6, baseY - 12, 12, 4);

      const rad = deg2rad(t.angle);
      ctx.strokeStyle = t.color;
      ctx.lineWidth = 3;
      ctx.beginPath();
      ctx.moveTo(t.x, baseY - 8);
      ctx.lineTo(t.x + Math.cos(rad) * 18, baseY - 8 - Math.sin(rad) * 18);
      ctx.stroke();
    };

    const draw = () => {
      // Sky gradient
      const sky = ctx.createLinearGradient(0, 0, 0, H);
      sky.addColorStop(0, '#0c4a6e');
      sky.addColorStop(1, '#38bdf8');
      ctx.fillStyle = sky;
      ctx.fillRect(0, 0, W, H);

      // Terrain
      ctx.fillStyle = '#15803d';
      ctx.beginPath();
      ctx.moveTo(0, H);
      for (let x = 0; x < W; x++) {
        ctx.lineTo(x, H - terrain[x]);
      }
      ctx.lineTo(W, H);
      ctx.closePath();
      ctx.fill();

      // Previous trails
      if (traceChk.checked) {
        for (const tr of lastTrails) {
          ctx.strokeStyle = tr.color;
          ctx.globalAlpha = 0.45;
          ctx.lineWidth = 1.5;
          ctx.beginPath();
          tr.points.forEach((pt, idx) => {
            if (idx === 0) ctx.moveTo(pt.x, pt.y);
            else ctx.lineTo(pt.x, pt.y);
          });
          ctx.stroke();
          ctx.globalAlpha = 1;
        }
      }

      drawTank(tanks[0]);
      drawTank(tanks[1]);

      if (projectile) {
        if (traceChk.checked) {
          ctx.strokeStyle = projectile.color;
          ctx.lineWidth = 2;
          ctx.beginPath();
          projectile.trail.forEach((pt, idx) => {
            if (idx === 0) ctx.moveTo(pt.x, pt.y);
            else ctx.lineTo(pt.x, pt.y);
          });
          ctx.stroke();
        }
        const tip = projectile.trail[projectile.trail.length - 1];
        ctx.fillStyle = '#ffffff';
        ctx.beginPath();
        ctx.arc(tip.x, tip.y, 3.5, 0, Math.PI * 2);
        ctx.fill();
      }

      if (explosion) {
        ctx.fillStyle = 'rgba(251, 146, 60, 0.78)';
        ctx.beginPath();
        ctx.arc(explosion.x, explosion.y, explosion.r, 0, Math.PI * 2);
        ctx.fill();
        ctx.fillStyle = 'rgba(254, 240, 138, 0.9)';
        ctx.beginPath();
        ctx.arc(explosion.x, explosion.y, explosion.r * 0.5, 0, Math.PI * 2);
        ctx.fill();
      }

      if (winner) {
        ctx.fillStyle = 'rgba(8, 12, 24, 0.72)';
        ctx.fillRect(0, 0, W, H);
        ctx.textAlign = 'center';
        ctx.fillStyle = '#fde047';
        ctx.font = 'bold 30px system-ui, sans-serif';
        ctx.fillText(`${winner} WINS!`, W / 2, H / 2 - 10);
        ctx.fillStyle = '#e2e8f0';
        ctx.font = '15px system-ui, sans-serif';
        ctx.fillText('Click "New Terrain" for another match', W / 2, H / 2 + 22);
      }
    };

    const endTurn = () => {
      turn = turn === 0 ? 1 : 0;
      syncControls();
      if (!winner && modeSel.value === '1' && turn === 1) {
        const shot = solveCpuShot(tanks[1], tanks[0]);
        tanks[1].angle = shot.angle;
        tanks[1].speed = shot.speed;
        syncControls();
        cpuTimer = window.setTimeout(() => {
          fire();
        }, 450);
      }
    };

    const loop = (now: number) => {
      if (destroyed) return;
      const dt = Math.min(0.04, (now - lastTime) / 1000);
      lastTime = now;

      if (projectile) {
        const steps = 4;
        const subDt = (dt * 2.1) / steps;
        for (let s = 0; s < steps && projectile; s++) {
          projectile.t += subDt;
          const px = projectile.x0 + projectile.vx * projectile.t;
          const py = projectile.y0 - (projectile.vy * projectile.t - 0.5 * GRAVITY * projectile.t * projectile.t);
          projectile.trail.push({ x: px, y: py });

          const enemy = tanks[turn === 0 ? 1 : 0];
          const enemyBaseY = H - enemy.y;
          if (Math.abs(px - enemy.x) <= 13 && py >= enemyBaseY - 14 && py <= enemyBaseY + 2) {
            winner = tanks[turn].name;
            explosion = { x: px, y: py, r: 4, maxR: 36 };
            lastTrails.push({ points: projectile.trail, color: projectile.color });
            projectile = null;
            audio.play('assets/tanks/sound/explode');
            audio.play('assets/tanks/sound/applause');
            syncControls();
            break;
          }

          const xi = Math.round(px);
          if (xi < 0 || xi >= W) {
            lastTrails.push({ points: projectile.trail, color: projectile.color });
            projectile = null;
            endTurn();
            break;
          }
          if (py >= H - terrain[xi]) {
            explosion = { x: px, y: py, r: 4, maxR: 22 };
            // Carve a small crater in terrain!
            for (let cx = Math.max(0, xi - 14); cx <= Math.min(W - 1, xi + 14); cx++) {
              const dist = Math.abs(cx - xi);
              const dent = Math.sqrt(Math.max(0, 14 * 14 - dist * dist)) * 0.7;
              terrain[cx] = Math.max(15, terrain[cx] - dent);
            }
            tanks[0].y = terrain[tanks[0].x];
            tanks[1].y = terrain[tanks[1].x];
            lastTrails.push({ points: projectile.trail, color: projectile.color });
            projectile = null;
            audio.play('assets/tanks/sound/explode');
            endTurn();
            break;
          }
        }
      }

      if (explosion) {
        explosion.r += dt * 95;
        if (explosion.r >= explosion.maxR) {
          explosion = null;
        }
      }

      draw();
      rafId = requestAnimationFrame(loop);
    };

    const onAngle = () => {
      if (modeSel.value === '1' && turn === 1) return;
      tanks[turn].angle = Number(angleSlider.value);
      syncControls();
    };
    const onSpeed = () => {
      if (modeSel.value === '1' && turn === 1) return;
      tanks[turn].speed = Number(speedSlider.value);
      syncControls();
    };
    const onKeyDown = (e: KeyboardEvent) => {
      if (['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight', 'Space'].includes(e.code)) {
        e.preventDefault();
      }
      if (modeSel.value === '1' && turn === 1) return;
      const t = tanks[turn];
      if (e.code === 'ArrowLeft') t.angle = Math.min(180, t.angle + (e.shiftKey ? 10 : 1));
      if (e.code === 'ArrowRight') t.angle = Math.max(0, t.angle - (e.shiftKey ? 10 : 1));
      if (e.code === 'ArrowUp') t.speed = Math.min(260, t.speed + (e.shiftKey ? 15 : 3));
      if (e.code === 'ArrowDown') t.speed = Math.max(20, t.speed - (e.shiftKey ? 15 : 3));
      if (e.code === 'Space' || e.code === 'Enter') fire();
      syncControls();
    };

    angleSlider.addEventListener('input', onAngle);
    speedSlider.addEventListener('input', onSpeed);
    fireBtn.addEventListener('click', fire);
    newBtn.addEventListener('click', initGame);
    modeSel.addEventListener('change', initGame);
    window.addEventListener('keydown', onKeyDown);

    initGame();
    rafId = requestAnimationFrame(loop);

    return {
      destroy() {
        destroyed = true;
        cancelAnimationFrame(rafId);
        if (cpuTimer !== null) clearTimeout(cpuTimer);
        angleSlider.removeEventListener('input', onAngle);
        speedSlider.removeEventListener('input', onSpeed);
        fireBtn.removeEventListener('click', fire);
        newBtn.removeEventListener('click', initGame);
        modeSel.removeEventListener('change', initGame);
        window.removeEventListener('keydown', onKeyDown);
      },
    };
  },
};
