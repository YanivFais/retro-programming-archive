import { LANES, supportAt, type Cell, type Flight, type RouteSpec, type RouteTheme, type Surface } from './physics';

export const VIEW_W = 960;
export const VIEW_H = 600;

const DASH_H = 78;
const ROW_LEN = 1.4;
const VIEW_ROWS = 40;
const FOCAL = 560;
const HORIZON = 178;
const CAM_BACK = 6.4;
const CAM_HEIGHT = 3.1;
const NEAR = 0.7;
const SLAB = 0.28;

export const SURFACE_COLOR: Record<Exclude<Surface, 'road'>, string> = {
  boost: '#22c55e',
  sticky: '#6b4a1f',
  ice: '#c9f1ff',
  burn: '#ef4423',
  refill: '#3b82f6',
};

type P3 = [number, number, number];

/** What to draw this frame. Position is already smoothed between physics ticks. */
export interface Scene {
  flight: Flight;
  x: number;
  y: number;
  z: number;
  steer: number;
  thrust: boolean;
  /** Seconds since the ship was destroyed, or -1 while it is intact. */
  wreck: number;
  time: number;
  banner: string;
}

function rgb(hex: string): [number, number, number] {
  const n = parseInt(hex.slice(1), 16);
  return [n >> 16, (n >> 8) & 255, n & 255];
}

function shade(hex: string, amount: number): string {
  const [r, g, b] = rgb(hex).map((c) => Math.round(Math.max(0, Math.min(255, c * amount))));
  return `rgb(${r},${g},${b})`;
}

export class LanesRenderer {
  private camY = CAM_HEIGHT;
  private camX = 0;
  private camZ = 0;
  private bank = 0;
  private sky = document.createElement('canvas');
  private skyFor: RouteTheme | null = null;

  constructor(private ctx: CanvasRenderingContext2D) {
    this.sky.width = VIEW_W + 120;
    this.sky.height = VIEW_H;
  }

  reset(): void {
    this.camY = CAM_HEIGHT;
    this.camX = 0;
    this.bank = 0;
  }

  draw(route: RouteSpec, scene: Scene): void {
    const { ctx } = this;
    const ease = 0.1;
    this.camX += (scene.x * 0.45 - this.camX) * ease;
    this.camY += (CAM_HEIGHT + Math.max(0, scene.y) * 0.55 - this.camY) * ease;
    this.bank += (scene.steer - this.bank) * 0.16;
    this.camZ = scene.z * ROW_LEN - CAM_BACK;

    this.drawSky(route.theme);

    const first = Math.max(0, Math.floor((this.camZ + NEAR) / ROW_LEN));
    const shipRow = Math.floor(scene.z);
    const last = Math.min(route.rows.length - 1, shipRow + VIEW_ROWS);
    if (route.rows.length <= shipRow + VIEW_ROWS) this.drawGate(route, scene.time);
    // Far to near, so nearer tiles hide farther ones. A falling ship goes in
    // between, where the road can hide it; otherwise it stays on top.
    const falling = scene.y < -0.2;
    for (let row = last; row >= first; row--) {
      const fade = Math.min(1, (shipRow + VIEW_ROWS - scene.z + (scene.z % 1) - (row - shipRow)) / 9);
      ctx.globalAlpha = Math.max(0, fade);
      this.drawRow(route, row, scene.time);
      ctx.globalAlpha = 1;
      if (falling && row === shipRow) this.drawShipOrWreck(route, scene);
    }
    if (!falling || shipRow > last) this.drawShipOrWreck(route, scene);
    this.drawDash(route, scene);
    if (scene.banner) this.drawBanner(scene.banner);
  }

  private project([x, y, z]: P3): [number, number] {
    const depth = Math.max(NEAR, z - this.camZ);
    const k = FOCAL / depth;
    return [VIEW_W / 2 + (x - this.camX) * k, HORIZON + (this.camY - y) * k];
  }

  private poly(points: P3[], fill: string, stroke = fill): void {
    const { ctx } = this;
    ctx.beginPath();
    points.forEach((p, i) => {
      const [sx, sy] = this.project(p);
      if (i === 0) ctx.moveTo(sx, sy);
      else ctx.lineTo(sx, sy);
    });
    ctx.closePath();
    ctx.fillStyle = fill;
    ctx.fill();
    ctx.strokeStyle = stroke;
    ctx.lineWidth = 1;
    ctx.stroke();
  }

  private drawRow(route: RouteSpec, row: number, time: number): void {
    const cells = route.rows[row];
    const nearer = route.rows[row - 1];
    // Outside lanes first, so side walls facing the camera end up in front.
    const order = [...cells.keys()].sort(
      (a, b) => Math.abs(b - 3 - this.camX) - Math.abs(a - 3 - this.camX),
    );
    for (const lane of order) {
      const cell = cells[lane];
      if (cell) this.drawCell(route, row, lane, cell, nearer?.[lane] ?? null, cells, time);
    }
  }

  private drawCell(
    route: RouteSpec,
    row: number,
    lane: number,
    cell: Cell,
    nearer: Cell | null,
    rowCells: (Cell | null)[],
    time: number,
  ): void {
    const { theme } = route;
    const x0 = lane - LANES / 2;
    const x1 = x0 + 1;
    const z0 = row * ROW_LEN;
    const z1 = z0 + ROW_LEN;
    if (z1 - this.camZ <= NEAR) return;
    const y = cell.top;
    const even = (Math.floor(row / 2) + lane) % 2 === 0;

    let color = even ? theme.roadA : theme.roadB;
    if (y > 0) color = shade(theme.block, even ? 1 : 0.93);
    if (cell.surface !== 'road') color = SURFACE_COLOR[cell.surface];
    if (cell.surface === 'burn') color = shade(color, 0.85 + 0.2 * Math.sin(time * 5 + row + lane * 2));

    const floorOf = (c: Cell | null) => (c ? c.top : -SLAB);
    const bottom = (c: Cell | null) => Math.max(-SLAB, Math.min(y, floorOf(c)));

    // Side walls, only the ones the camera can see.
    const left = lane > 0 ? rowCells[lane - 1] : null;
    const right = lane < LANES - 1 ? rowCells[lane + 1] : null;
    if (x0 > this.camX && bottom(left) < y) {
      const b = bottom(left);
      this.poly([[x0, y, z0], [x0, y, z1], [x0, b, z1], [x0, b, z0]], shade(y > 0 ? theme.block : theme.roadB, 0.5));
    }
    if (x1 < this.camX && bottom(right) < y) {
      const b = bottom(right);
      this.poly([[x1, y, z0], [x1, y, z1], [x1, b, z1], [x1, b, z0]], shade(y > 0 ? theme.block : theme.roadB, 0.5));
    }

    this.poly([[x0, y, z0], [x1, y, z0], [x1, y, z1], [x0, y, z1]], color, shade(theme.roadB, 0.72));
    if (cell.surface !== 'road') this.drawMark(cell.surface, x0, y, z0, row, time);

    if (bottom(nearer) < y && z0 - this.camZ > NEAR) {
      const b = bottom(nearer);
      const face = y > 0 ? shade(theme.block, y > 1 ? 0.62 : 0.74) : shade(theme.roadB, 0.6);
      this.poly([[x0, y, z0], [x1, y, z0], [x1, b, z0], [x0, b, z0]], face);
      if (y > 1) {
        // Tall blocks carry a warning stripe: they can't be jumped from the road.
        this.poly([[x0, 1.62, z0], [x1, 1.62, z0], [x1, 1.42, z0], [x0, 1.42, z0]], '#facc15');
      }
    }
  }

  /** Each surface has its own symbol, so colour is never the only clue. */
  private drawMark(surface: Surface, x: number, y: number, z: number, row: number, time: number): void {
    const at = (u: number, v: number): P3 => [x + u, y, z + v * ROW_LEN];
    if (surface === 'boost') {
      const glow = 0.5 + 0.5 * Math.sin(time * 12 - row * 1.6);
      this.poly([at(0.2, 0.15), at(0.5, 0.6), at(0.8, 0.15), at(0.8, 0.45), at(0.5, 0.9), at(0.2, 0.45)], shade('#d9ffe5', 0.6 + 0.4 * glow));
    } else if (surface === 'sticky') {
      const flip = row % 2 ? 0.25 : 0;
      this.poly([at(0.15 + flip, 0.2), at(0.45 + flip, 0.15), at(0.5 + flip, 0.6), at(0.2 + flip, 0.7)], '#2c1c08');
      this.poly([at(0.7 - flip, 0.5), at(0.85 - flip, 0.6), at(0.8 - flip, 0.9), at(0.6 - flip, 0.85)], '#3f2a0e');
    } else if (surface === 'ice') {
      this.poly([at(0.15, 0), at(0.3, 0), at(0.6, 1), at(0.45, 1)], '#ffffff');
      this.poly([at(0.6, 0.2), at(0.67, 0.2), at(0.85, 0.8), at(0.78, 0.8)], '#ffffff');
    } else if (surface === 'burn') {
      this.poly([at(0.12, 0.1), at(0.3, 0.1), at(0.88, 0.9), at(0.7, 0.9)], '#ffd84d');
      this.poly([at(0.7, 0.1), at(0.88, 0.1), at(0.3, 0.9), at(0.12, 0.9)], '#ffd84d');
    } else if (surface === 'refill') {
      const c = shade('#ffffff', 0.8 + 0.2 * Math.sin(time * 8));
      this.poly([at(0.4, 0.1), at(0.6, 0.1), at(0.6, 0.9), at(0.4, 0.9)], c);
      this.poly([at(0.12, 0.38), at(0.88, 0.38), at(0.88, 0.62), at(0.12, 0.62)], c);
    }
  }

  private drawGate(route: RouteSpec, time: number): void {
    const z = route.rows.length * ROW_LEN;
    if (z - this.camZ < NEAR) return;
    const glow = shade('#7dffb0', 0.75 + 0.25 * Math.sin(time * 6));
    const outer = LANES / 2 + 0.3;
    const post = (x: number) => this.poly([[x, 4, z], [x + 0.35, 4, z], [x + 0.35, -0.3, z], [x, -0.3, z]], glow);
    post(-outer);
    post(outer - 0.35);
    this.poly([[-outer, 4.4, z], [outer, 4.4, z], [outer, 3.8, z], [-outer, 3.8, z]], glow);
  }

  private drawShipOrWreck(route: RouteSpec, scene: Scene): void {
    if (scene.wreck >= 0) {
      this.drawWreck(scene);
      return;
    }
    const { ctx } = this;
    const { x, z } = scene;
    const zc = z * ROW_LEN;
    const y = scene.y + 0.14 + Math.sin(scene.time * 6) * 0.015;

    const ground = supportAt(route, x, scene.y, Math.min(z, route.rows.length - 0.01));
    if (ground !== null && scene.y > -0.2) {
      const size = 0.42 / (1 + (scene.y - ground) * 0.35);
      ctx.globalAlpha = 0.45;
      this.poly(
        [[x - size, ground + 0.01, zc - 0.5], [x + size, ground + 0.01, zc - 0.5], [x, ground + 0.01, zc + 0.5]],
        '#000000',
      );
      ctx.globalAlpha = 1;
    }

    // Local ship coordinates: right, up, forward; rolled into turns, nose up in climbs.
    const roll = -this.bank * 0.4;
    const pitch = Math.max(-0.3, Math.min(0.3, scene.flight.vy * 0.035));
    const cos = Math.cos(roll);
    const sin = Math.sin(roll);
    const at = (r: number, u: number, f: number): P3 => [
      x + r * cos - u * sin,
      y + r * sin + u * cos + f * pitch,
      zc + f,
    ];
    const nose = at(0, 0.02, 0.75);
    const tailL = at(-0.16, 0.06, -0.55);
    const tailR = at(0.16, 0.06, -0.55);
    const spine = at(0, 0.3, -0.42);
    const wingL = at(-0.5, -0.03, -0.62);
    const wingR = at(0.5, -0.03, -0.62);

    this.poly([nose, wingL, tailL], '#c2410c');
    this.poly([nose, wingR, tailR], '#ea580c');
    this.poly([nose, tailL, spine], '#e7e5e4');
    this.poly([nose, tailR, spine], '#fafaf9');
    this.poly([at(0, 0.13, 0.32), at(-0.07, 0.21, 0), at(0, 0.27, -0.12), at(0.07, 0.21, 0)], '#0ea5e9');
    this.poly([tailL, tailR, spine], '#44403c');
    this.poly([wingL, at(-0.5, 0.2, -0.68), at(-0.42, -0.01, -0.35)], '#fdba74');
    this.poly([wingR, at(0.5, 0.2, -0.68), at(0.42, -0.01, -0.35)], '#fdba74');

    const speed = scene.flight.speed;
    if (speed > 0.2 || scene.thrust) {
      const flicker = 0.85 + 0.3 * Math.abs(Math.sin(scene.time * 47));
      const length = (0.18 + speed * 0.045) * flicker * (scene.thrust ? 1.25 : 1);
      this.poly([at(-0.12, 0.08, -0.56), at(0.12, 0.08, -0.56), at(0, 0.13, -0.56 - length)], speed > 12.2 ? '#4ade80' : '#38bdf8');
      this.poly([at(-0.06, 0.1, -0.57), at(0.06, 0.1, -0.57), at(0, 0.13, -0.57 - length * 0.55)], '#f0f9ff');
    }
  }

  private drawWreck(scene: Scene): void {
    const { ctx } = this;
    const [sx, sy] = this.project([scene.x, scene.y + 0.3, scene.z * ROW_LEN]);
    const t = scene.wreck;
    if (t > 1.4) return;
    ctx.save();
    ctx.globalAlpha = Math.max(0, 1 - t / 1.4);
    for (let i = 0; i < 44; i++) {
      // Fixed pseudo-random directions: the same spray on every frame.
      const a = i * 2.399;
      const reach = (40 + ((i * 53) % 130)) * (1 - Math.exp(-t * 3.5));
      const size = (3 + ((i * 7) % 9)) * (1 - t / 1.6);
      ctx.fillStyle = ['#fff7cc', '#fbbf24', '#f97316', '#ef4444', '#a8a29e'][i % 5];
      ctx.fillRect(sx + Math.cos(a) * reach - size / 2, sy + Math.sin(a) * reach * 0.8 + t * t * 60 - size / 2, size, size);
    }
    if (t < 0.18) {
      ctx.fillStyle = '#ffffff';
      ctx.beginPath();
      ctx.arc(sx, sy, 30 + t * 350, 0, Math.PI * 2);
      ctx.fill();
    }
    ctx.restore();
  }

  private drawSky(theme: RouteTheme): void {
    if (this.skyFor !== theme) this.paintSky(theme);
    this.ctx.drawImage(this.sky, -60 - this.camX * 12, 0);
  }

  private paintSky(theme: RouteTheme): void {
    this.skyFor = theme;
    const g = this.sky.getContext('2d')!;
    const w = this.sky.width;
    let seed = Math.round(theme.root * 1000);
    const rand = () => (seed = (seed * 16807) % 2147483647) / 2147483647;

    const back = g.createLinearGradient(0, 0, 0, VIEW_H);
    back.addColorStop(0, theme.skyTop);
    back.addColorStop(0.45, theme.skyBottom);
    back.addColorStop(1, theme.skyTop);
    g.fillStyle = back;
    g.fillRect(0, 0, w, VIEW_H);

    for (let i = 0; i < 7; i++) {
      const x = rand() * w;
      const y = rand() * 330;
      const r = 90 + rand() * 190;
      const cloud = g.createRadialGradient(x, y, 0, x, y, r);
      cloud.addColorStop(0, `${theme.nebula}30`);
      cloud.addColorStop(1, `${theme.nebula}00`);
      g.fillStyle = cloud;
      g.fillRect(x - r, y - r, r * 2, r * 2);
    }
    for (let i = 0; i < 260; i++) {
      g.globalAlpha = 0.25 + rand() * 0.75;
      g.fillStyle = '#ffffff';
      const s = rand() < 0.1 ? 2.5 : 1.3;
      g.fillRect(rand() * w, rand() * VIEW_H, s, s);
    }
    g.globalAlpha = 1;

    const r = 34 + rand() * 42;
    const x = rand() < 0.5 ? 130 + rand() * 170 : w - 130 - rand() * 170;
    const y = 95 + rand() * 30;
    const ball = g.createRadialGradient(x - r * 0.4, y - r * 0.4, r * 0.1, x, y, r);
    ball.addColorStop(0, theme.planet);
    ball.addColorStop(1, shade(theme.planet, 0.18));
    g.fillStyle = ball;
    g.beginPath();
    g.arc(x, y, r, 0, Math.PI * 2);
    g.fill();
  }

  private drawDash(route: RouteSpec, scene: Scene): void {
    const { ctx } = this;
    const top = VIEW_H - DASH_H;
    const f = scene.flight;
    ctx.fillStyle = '#0b1120';
    ctx.fillRect(0, top, VIEW_W, DASH_H);
    ctx.fillStyle = route.theme.block;
    ctx.fillRect(0, top, VIEW_W, 3);

    this.gauge(24, top, 200, 'SPEED', f.speed / 17, f.speed > 12.2 ? '#4ade80' : '#38bdf8', false, scene.time);
    this.gauge(248, top, 200, 'OXYGEN', f.oxygen / route.oxygen, '#7dd3fc', true, scene.time);
    this.gauge(472, top, 200, 'FUEL', f.fuel / route.fuel, '#fbbf24', true, scene.time);
    this.gauge(696, top, 240, 'ROUTE', scene.z / route.rows.length, '#c4b5fd', false, scene.time);
  }

  private gauge(x: number, top: number, w: number, label: string, value: number, color: string, warn: boolean, time: number): void {
    const { ctx } = this;
    const v = Math.max(0, Math.min(1, value));
    const low = warn && v < 0.25;
    ctx.fillStyle = low ? '#f87171' : '#cbd5e1';
    ctx.font = '600 15px system-ui, sans-serif';
    ctx.textAlign = 'left';
    ctx.textBaseline = 'alphabetic';
    ctx.fillText(low ? `${label} LOW` : label, x, top + 28);
    const cells = Math.round(w / 10);
    for (let i = 0; i < cells; i++) {
      const on = i < Math.ceil(v * cells - 0.001);
      const lit = low ? (Math.sin(time * 10) > -0.3 ? '#ef4444' : '#7f1d1d') : color;
      ctx.fillStyle = on ? lit : '#1e293b';
      ctx.fillRect(x + i * 10, top + 38, 8, 20);
    }
  }

  private drawBanner(text: string): void {
    const { ctx } = this;
    ctx.font = '700 26px system-ui, sans-serif';
    ctx.textAlign = 'center';
    ctx.textBaseline = 'middle';
    const w = ctx.measureText(text).width + 44;
    ctx.fillStyle = 'rgba(3, 6, 16, 0.72)';
    ctx.fillRect(VIEW_W / 2 - w / 2, 28, w, 48);
    ctx.fillStyle = '#ffffff';
    ctx.fillText(text, VIEW_W / 2, 53);
  }
}
