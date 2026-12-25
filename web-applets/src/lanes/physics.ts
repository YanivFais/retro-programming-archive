/**
 * Astro Lanes flight model.
 *
 * Pure and deterministic: no DOM, no clock, no randomness and only basic
 * arithmetic. The browser game, the recorded demos and scripts/check-routes.mjs
 * all run exactly this code, which is how each route is proven finishable.
 */

export const LANES = 7;
export const STEP_DT = 1 / 60;
export const CRUISE_SPEED = 12;
export const BOOST_SPEED = 17;

const HALF_WIDTH = 0.3;
const HALF_NOSE = 0.2;
const STEP_UP = 0.2;
const JUMP_SPEED = 8;
const STEER_SPEED = 5;
const CRASH_SPEED = 4;
const COYOTE_TICKS = 4;

export type Surface = 'road' | 'boost' | 'sticky' | 'ice' | 'burn' | 'refill';

export interface Cell {
  /** Height of the top face: 0 for road, 1 for a low block, 2 for a tall block. */
  top: number;
  surface: Surface;
}

export interface RouteSpec {
  name: string;
  tagline: string;
  difficulty: number;
  gravity: number;
  /** Seconds of oxygen in a full tank. */
  oxygen: number;
  /** Rows of flight in a full tank. */
  fuel: number;
  rows: (Cell | null)[][];
  theme: RouteTheme;
}

export interface RouteTheme {
  skyTop: string;
  skyBottom: string;
  nebula: string;
  planet: string;
  roadA: string;
  roadB: string;
  block: string;
  /** Root note of the background tune, in Hz. */
  root: number;
}

export interface Controls {
  steer: number;
  throttle: number;
  jump: boolean;
}

export type FlightStatus = 'flying' | 'won' | 'crashed' | 'fell' | 'no-oxygen' | 'no-fuel';
export type FlightEvent = 'jump' | 'land' | 'boost' | 'sticky' | 'refill' | 'bump';

export interface Flight {
  x: number;
  y: number;
  z: number;
  vx: number;
  vy: number;
  speed: number;
  grounded: boolean;
  airTicks: number;
  surface: Surface | null;
  oxygen: number;
  fuel: number;
  ticks: number;
  status: FlightStatus;
}

export function newFlight(route: RouteSpec): Flight {
  return {
    x: 0,
    y: 0,
    z: 1.5,
    vx: 0,
    vy: 0,
    speed: 0,
    grounded: true,
    airTicks: 0,
    surface: 'road',
    oxygen: route.oxygen,
    fuel: route.fuel,
    ticks: 0,
    status: 'flying',
  };
}

function laneOf(x: number): number {
  return Math.floor(x + LANES / 2);
}

function cellAt(route: RouteSpec, lane: number, z: number): Cell | null {
  const row = route.rows[Math.floor(z)];
  return row ? (row[lane] ?? null) : null;
}

/** Is there a block in front of (or beside) a ship at this position? */
function blocked(route: RouteSpec, x: number, y: number, z: number, half: number): boolean {
  if (y < -0.6) return false;
  for (let lane = laneOf(x - half); lane <= laneOf(x + half); lane++) {
    const cell = cellAt(route, lane, z);
    if (cell && cell.top > 0 && cell.top > y + STEP_UP) return true;
  }
  return false;
}

/** Highest surface that can hold the ship here, or null over open space. */
export function supportAt(route: RouteSpec, x: number, y: number, z: number): number | null {
  let best: number | null = null;
  for (let lane = laneOf(x - HALF_WIDTH); lane <= laneOf(x + HALF_WIDTH); lane++) {
    const cell = cellAt(route, lane, z);
    if (cell && cell.top <= y + STEP_UP && (best === null || cell.top > best)) best = cell.top;
  }
  return best;
}

function surfaceUnder(route: RouteSpec, f: Flight): Surface | null {
  const tries = [f.x, f.x - HALF_WIDTH, f.x + HALF_WIDTH];
  for (const x of tries) {
    const cell = cellAt(route, laneOf(x), f.z);
    if (cell && Math.abs(cell.top - f.y) < 0.05) return cell.surface;
  }
  return null;
}

function approach(value: number, target: number, amount: number): number {
  if (value < target) return Math.min(target, value + amount);
  return Math.max(target, value - amount);
}

/** Advance one 1/60 s tick in place. Things worth a sound are pushed to `events`. */
export function stepFlight(route: RouteSpec, f: Flight, input: Controls, events?: FlightEvent[]): void {
  if (f.status !== 'flying') return;
  const dt = STEP_DT;
  f.ticks++;

  // Speed: it holds by itself, like the classic, until you or the road change it.
  const hasFuel = f.fuel > 0;
  if (input.throttle > 0 && hasFuel) {
    if (f.speed < CRUISE_SPEED) f.speed = Math.min(CRUISE_SPEED, f.speed + 9 * dt);
  } else if (input.throttle < 0) {
    f.speed = Math.max(0, f.speed - 13 * dt);
  }
  if (!hasFuel) f.speed = Math.max(0, f.speed - 3 * dt);

  if (f.grounded) {
    if (f.surface === 'boost') f.speed = Math.min(BOOST_SPEED, f.speed + 30 * dt);
    else if (f.surface === 'sticky') f.speed = f.speed > 3.5 ? Math.max(3.5, f.speed - 22 * dt) : f.speed;
    else if (f.speed > CRUISE_SPEED) f.speed = Math.max(CRUISE_SPEED, f.speed - 3 * dt);
  }

  // Steering: firm on road, softer in the air, almost none on ice.
  const grip = !f.grounded ? 22 : f.surface === 'ice' ? 2.5 : 60;
  const authority = Math.min(1, 0.35 + f.speed / 8);
  f.vx = approach(f.vx, input.steer * STEER_SPEED * authority, grip * dt);

  if (input.jump && (f.grounded || f.airTicks <= COYOTE_TICKS) && f.vy <= 0) {
    f.vy = JUMP_SPEED;
    f.grounded = false;
    f.airTicks = COYOTE_TICKS + 1;
    events?.push('jump');
  }

  // Sideways, stopping against blocks.
  const nx = f.x + f.vx * dt;
  if (blocked(route, nx, f.y, f.z, HALF_WIDTH)) f.vx = 0;
  else f.x = nx;

  // Forward, crashing into blocks. A wing tip that only grazes is nudged clear.
  const nz = f.z + f.speed * dt;
  if (blocked(route, f.x, f.y, nz, HALF_WIDTH)) {
    const left = Math.floor(f.x + LANES / 2) - LANES / 2 + HALF_WIDTH + 0.001;
    const right = left + 1 - 2 * HALF_WIDTH - 0.002;
    const nudged = Math.min(right, Math.max(left, f.x));
    if (!blocked(route, f.x, f.y, nz, HALF_NOSE) && !blocked(route, nudged, f.y, nz, HALF_WIDTH)) {
      f.x = nudged;
      f.z = nz;
    } else if (f.speed >= CRASH_SPEED) {
      f.status = 'crashed';
      return;
    } else {
      if (f.speed > 0.5) events?.push('bump');
      f.speed = 0;
    }
  } else {
    f.z = nz;
  }

  // Vertical.
  const wasGrounded = f.grounded;
  const fallSpeed = f.vy;
  const support = supportAt(route, f.x, f.y, f.z);
  f.vy -= route.gravity * dt;
  f.y += f.vy * dt;
  if (support !== null && f.vy <= 0 && f.y <= support) {
    f.y = support;
    f.vy = 0;
    f.grounded = true;
    f.airTicks = 0;
    if (!wasGrounded && fallSpeed < -2) events?.push('land');
  } else {
    f.grounded = false;
    f.airTicks++;
  }

  const before = f.surface;
  f.surface = f.grounded ? surfaceUnder(route, f) : null;
  if (f.surface === 'burn') {
    f.status = 'crashed';
    return;
  }
  if (f.surface === 'refill') {
    f.oxygen = route.oxygen;
    f.fuel = route.fuel;
  }
  if (f.surface !== before && (f.surface === 'boost' || f.surface === 'sticky' || f.surface === 'refill')) {
    events?.push(f.surface);
  }

  f.oxygen = Math.max(0, f.oxygen - dt);
  f.fuel = Math.max(0, f.fuel - f.speed * dt);

  if (f.z >= route.rows.length && f.y > -STEP_UP) f.status = 'won';
  else if (f.y < -7) f.status = 'fell';
  else if (f.oxygen <= 0) f.status = 'no-oxygen';
  else if (f.fuel <= 0 && f.speed <= 0) f.status = 'no-fuel';
}

/** Demo recordings hold one letter per 12 ticks, covering the 18 key combinations. */
export const DEMO_TICKS = 12;

export function decodeDemo(demo: string, tick: number): Controls {
  const code = demo.charCodeAt(Math.min(demo.length - 1, Math.floor(tick / DEMO_TICKS))) - 97;
  return { steer: (code % 3) - 1, throttle: (Math.floor(code / 3) % 3) - 1, jump: code >= 9 };
}
