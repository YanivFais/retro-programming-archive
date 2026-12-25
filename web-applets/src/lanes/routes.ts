import { LANES, type Cell, type RouteSpec, type RouteTheme } from './physics.ts';

/**
 * Route maps. Each line is seven lanes, left to right, then how many rows to
 * repeat it for. The ship flies from the first line to the last.
 *
 *   .  open space      =  road            n  low block (jump over or onto it)
 *   >  boost           ~  sticky          N  tall block
 *   *  ice             x  burning         +  oxygen and fuel refill
 *
 * After changing a map run `npm run check:routes -- --write`, which proves it
 * can be finished and records its demo flight.
 */
const CELLS: Record<string, Cell | null> = {
  '.': null,
  '=': { top: 0, surface: 'road' },
  '>': { top: 0, surface: 'boost' },
  '~': { top: 0, surface: 'sticky' },
  '*': { top: 0, surface: 'ice' },
  x: { top: 0, surface: 'burn' },
  '+': { top: 0, surface: 'refill' },
  n: { top: 1, surface: 'road' },
  N: { top: 2, surface: 'road' },
};

function parse(map: string): (Cell | null)[][] {
  const rows: (Cell | null)[][] = [];
  for (const line of map.trim().split('\n')) {
    const [pattern, count] = line.trim().split(/\s+/);
    if (pattern.length !== LANES) throw new Error(`Bad route line: ${line}`);
    const row = [...pattern].map((ch) => {
      if (!(ch in CELLS)) throw new Error(`Unknown tile "${ch}" in: ${line}`);
      return CELLS[ch];
    });
    for (let i = 0; i < Number(count ?? 1); i++) rows.push(row);
  }
  return rows;
}

function route(
  name: string,
  tagline: string,
  numbers: { difficulty: number; gravity: number; oxygen: number; fuel: number },
  theme: RouteTheme,
  map: string,
): RouteSpec {
  return { name, tagline, ...numbers, theme, rows: parse(map) };
}

export const ROUTES: RouteSpec[] = [
  route(
    'First Light',
    'Wide road, short gaps. Learn the ship.',
    { difficulty: 1, gravity: 20, oxygen: 75, fuel: 420 },
    { skyTop: '#050a24', skyBottom: '#1c3a6e', nebula: '#3b82f6', planet: '#f4b860', roadA: '#5b7bb5', roadB: '#4a689e', block: '#8aa5d6', root: 110 },
    `
    ======= 18
    ....... 3
    ======= 14
    ....... 4
    .=====. 14
    .==n==. 1
    .=====. 14
    .nn===. 2
    .=====. 12
    ....... 4
    ==>>>== 6
    ======= 8
    ....... 6
    ======= 14
    ===.=== 12
    ==...== 12
    ======= 8
    =nnnnn= 2
    ======= 14
    ....... 4
    ===.... 14
    =====.. 6
    ..===== 6
    ....=== 14
    ....... 3
    ..===== 8
    .=====. 8
    .nnnnn. 1
    .=====. 14
    ....... 5
    ..===.. 16
    ..>>>.. 5
    ..===.. 4
    ....... 7
    ======= 20
    `,
  ),
  route(
    'Stepping Stones',
    'Islands adrift. Line up before you leap.',
    { difficulty: 2, gravity: 19, oxygen: 75, fuel: 440 },
    { skyTop: '#07130f', skyBottom: '#155e4b', nebula: '#34d399', planet: '#a7f3d0', roadA: '#3f9277', roadB: '#317a62', block: '#74c9ab', root: 98 },
    `
    ..===.. 16
    ....... 4
    ..===.. 9
    ....... 4
    .===... 10
    ....... 4
    ===.... 11
    ....... 3
    =====.. 7
    ....... 4
    ..===.. 10
    ....... 4
    ...===. 10
    ....... 4
    ....=== 12
    ..===== 4
    ===.... 14
    ....... 5
    ==...== 12
    ....... 5
    .==.==. 12
    ....... 5
    ..===.. 8
    ..=n=.. 1
    ..===.. 10
    ....... 5
    ===.=== 10
    ....... 5
    ..==... 12
    ....... 4
    ...==.. 12
    ....... 4
    ....==. 12
    ....... 4
    ..===.. 10
    ..>>>.. 5
    ....... 9
    ======= 10
    ....... 4
    ..===.. 6
    ....... 4
    ..===.. 6
    ....... 4
    ..===.. 14
    `,
  ),
  route(
    'Tar Flats',
    'Sticky tar kills your speed right before the gaps.',
    { difficulty: 2, gravity: 20, oxygen: 80, fuel: 440 },
    { skyTop: '#140c06', skyBottom: '#6b3f17', nebula: '#f59e0b', planet: '#fcd34d', roadA: '#a37a48', roadB: '#8b663a', block: '#d3ab74', root: 82.4 },
    `
    ======= 16
    ==~~~== 6
    ======= 10
    ~~~~=== 5
    ....... 6
    ======= 12
    ===~~~~ 5
    ....... 6
    ======= 12
    ~~===~~ 10
    ~~~=~~~ 8
    ....... 6
    .=====. 12
    .=~~~=. 5
    .=~n~=. 1
    .=~~~=. 5
    .=====. 10
    ....... 5
    ~~~~~~~ 3
    ======= 16
    ....... 6
    ===.~~~ 14
    ===.=== 6
    ~~~.=== 14
    ....... 6
    ======= 8
    =nn~nn= 2
    ======= 14
    ~~>>>~~ 6
    ....... 9
    ~=====~ 14
    ~~===~~ 6
    ~~~~~~~ 2
    ..===.. 15
    ....... 6
    ==~~~== 8
    ==~.~== 8
    =~...~= 10
    ....... 5
    ~~===~~ 16
    `,
  ),
  route(
    'Glass River',
    'Ice ignores your steering. Aim first.',
    { difficulty: 3, gravity: 18, oxygen: 75, fuel: 460 },
    { skyTop: '#06101f', skyBottom: '#2b6f94', nebula: '#7dd3fc', planet: '#e0f2fe', roadA: '#55809f', roadB: '#466d8a', block: '#9cc7e2', root: 123.5 },
    `
    ======= 16
    =*****= 12
    ======= 10
    ....... 4
    .=====. 8
    .*****. 14
    .=====. 6
    ....... 5
    ==***== 14
    ===.=== 10
    =**.**= 14
    ===.=== 5
    ....... 5
    ======= 8
    ******* 6
    ***n*** 1
    ******* 8
    ======= 8
    ....... 5
    ===.... 10
    ***.... 12
    =====.. 5
    ..===== 6
    ....*** 12
    ....=== 6
    ....... 5
    ..===.. 8
    ..***.. 16
    ....... 6
    ..***.. 8
    ======= 10
    *n***n* 2
    ******* 10
    **nnn** 1
    ======= 12
    ....... 5
    =**.**= 10
    ..===.. 8
    ..>>>.. 5
    ..***.. 6
    ....... 9
    .*****. 12
    .=====. 14
    `,
  ),
  route(
    'Block City',
    'Weave between towers, or run along the rooftops.',
    { difficulty: 3, gravity: 20, oxygen: 85, fuel: 470 },
    { skyTop: '#120720', skyBottom: '#5b2a86', nebula: '#c084fc', planet: '#f0abfc', roadA: '#76589c', roadB: '#644987', block: '#b392dc', root: 92.5 },
    `
    ======= 16
    ==NNN== 2
    ======= 14
    NN===NN 2
    ======= 12
    NNNN=== 2
    ======= 14
    ===NNNN 2
    ======= 12
    nnnnnnn 14
    ======= 12
    nnnnnnn 8
    NNNnnnn 2
    nnnnnnn 14
    nnnnNNN 2
    nnnnnnn 8
    ....... 5
    nnnnnnn 10
    ======= 12
    N=N=N=N 3
    ======= 16
    =NN=NN= 6
    ======= 14
    .nnn... 8
    ....... 4
    ...nnn. 10
    ....... 4
    .nnn... 10
    .NNN... 8
    ....... 5
    ======= 14
    ==NnN== 2
    ======= 14
    nn...nn 14
    ....... 5
    .nn.nn. 12
    ....... 5
    ======= 14
    NNN=NNN 8
    ======= 14
    `,
  ),
  route(
    'Moon Hop',
    'Barely any gravity. Every jump is a long commitment.',
    { difficulty: 3, gravity: 9, oxygen: 85, fuel: 520 },
    { skyTop: '#020308', skyBottom: '#27303f', nebula: '#94a3b8', planet: '#e2e8f0', roadA: '#7b8698', roadB: '#697486', block: '#b9c3d3', root: 73.4 },
    `
    ======= 14
    ....... 12
    ======= 14
    ....... 13
    .=====. 14
    ....... 13
    ..===.. 12
    ....... 13
    ===.... 12
    ....... 12
    ...===. 12
    ....... 13
    .===... 12
    ....... 12
    ======= 10
    =NNNNN= 4
    ======= 14
    NNNNNNN 3
    ======= 16
    ....... 13
    nnn.nnn 10
    ....... 13
    .NNNNN. 9
    ....... 13
    ==...== 12
    ....... 13
    ...==.. 12
    ....... 12
    ..==... 12
    ..>>... 5
    ..==... 3
    ....... 19
    .=====. 14
    ....... 13
    ..===.. 16
    `,
  ),
  route(
    'Ember Fields',
    'Touch a burning tile and the ship is gone.',
    { difficulty: 4, gravity: 19, oxygen: 80, fuel: 460 },
    { skyTop: '#160505', skyBottom: '#7f1d1d', nebula: '#fb7185', planet: '#fdba74', roadA: '#7c6470', roadB: '#6a5460', block: '#b592a1', root: 87.3 },
    `
    ======= 16
    ==xxx== 4
    ======= 12
    xxxxxxx 3
    ======= 14
    xx===xx 12
    xxx=xxx 5
    ======= 12
    xxxx=== 5
    ======= 11
    ===xxxx 5
    ======= 11
    =x=x=x= 10
    ======= 8
    xxxxxxx 5
    .=====. 14
    ....... 5
    x=====x 8
    xx=n=xx 1
    x=====x 12
    ....... 5
    ==x.x== 12
    ==x.x== 4
    ======= 11
    xxxxxxx 2
    ==nnn== 6
    xxnnnxx 8
    xxxxxxx 4
    ======= 14
    =xxxxx= 8
    ======= 12
    x===xxx 9
    x=====x 4
    xxx===x 10
    ....... 5
    ..===.. 8
    ..xxx.. 4
    ..===.. 10
    ..>>>.. 5
    xxxxxxx 9
    ======= 18
    `,
  ),
  route(
    'Heavy World',
    'Crushing gravity. Jumps are short, so take them late.',
    { difficulty: 4, gravity: 28, oxygen: 80, fuel: 460 },
    { skyTop: '#0c0d05', skyBottom: '#4d5a17', nebula: '#a3e635', planet: '#d9f99d', roadA: '#7d8a4c', roadB: '#6a763f', block: '#b6c47e', root: 65.4 },
    `
    ======= 16
    ....... 3
    ======= 14
    ....... 4
    .=====. 12
    .nnnnn. 1
    .=====. 14
    ....... 4
    ===.... 12
    ....... 3
    .===... 10
    ....... 3
    ..===.. 10
    ....... 3
    ...===. 10
    ....... 4
    ======= 8
    ==>>>== 5
    ....... 6
    ======= 12
    =nnnnn= 12
    ....... 4
    ..nnn.. 12
    ..===.. 14
    ....... 4
    ==~=~== 10
    ======= 8
    ....... 4
    ==.x.== 12
    ....... 4
    =x===x= 10
    =xx=xx= 4
    ======= 10
    ....... 3
    ..===.. 6
    ....... 3
    ..===.. 6
    ....... 3
    ..===.. 6
    ....... 3
    ..===.. 10
    ..>>>.. 5
    ....... 7
    .=====. 14
    .NN=NN. 3
    .=====. 14
    `,
  ),
  route(
    'Long Haul',
    'Tanks too small for the trip. Find every refill.',
    { difficulty: 4, gravity: 18, oxygen: 24, fuel: 190 },
    { skyTop: '#040817', skyBottom: '#1e2f7a', nebula: '#818cf8', planet: '#fca5a5', roadA: '#5a65a8', roadB: '#4a5491', block: '#929ce0', root: 103.8 },
    `
    ======= 18
    ....... 5
    ==***== 14
    ======= 10
    ==NNN== 2
    ======= 12
    ....... 6
    ===.=== 14
    ===.xxx 6
    ===.... 12
    ....... 4
    ======= 12
    ~~~~~~+ 3
    ======= 16
    ....... 6
    =====.. 12
    ..===== 6
    ....=== 12
    ....... 5
    ..===== 12
    nnn.=== 12
    nnn.xxx 4
    nnn.... 8
    ....... 5
    ======= 14
    xxx=xxx 5
    ======= 10
    xx+xxxx 3
    ======= 14
    ....... 6
    ..>>>.. 6
    ....... 10
    ======= 14
    =NNNNN= 5
    ======= 14
    ....... 6
    .*****. 14
    .=====. 8
    ....... 6
    ==...== 14
    ....... 5
    =.....= 12
    +.....x 3
    =.....= 14
    ....... 4
    ======= 14
    n=n=n=n 3
    ======= 14
    ....... 6
    ..===.. 12
    ....... 6
    ..===.. 12
    xx===xx 10
    ======= 16
    `,
  ),
  route(
    'Event Horizon',
    'Everything at once, on a road that keeps getting thinner.',
    { difficulty: 5, gravity: 20, oxygen: 60, fuel: 580 },
    { skyTop: '#000000', skyBottom: '#3b0a45', nebula: '#e879f9', planet: '#fb923c', roadA: '#7a4b86', roadB: '#683d73', block: '#c487d2', root: 77.8 },
    `
    ..===.. 16
    ..>>>.. 5
    ....... 10
    ..===.. 14
    ....... 5
    .==.... 11
    ....... 5
    ...==.. 11
    ....... 5
    .xx==.. 8
    ....==. 10
    ....... 5
    ..***.. 12
    ..***.. 6
    ....... 6
    .=====. 12
    .NN=NN. 4
    .=====. 10
    .~~~~~. 3
    .=====. 11
    ....... 6
    nnnnnnn 8
    ....... 5
    nn...nn 12
    ....... 5
    ..nnn.. 10
    ..xxx.. 5
    ..===.. 12
    ....... 6
    ...=... 14
    ....... 5
    ...=... 12
    ..===.. 6
    ..>>>.. 5
    xxxxxxx 10
    ..===.. 12
    ..=+=.. 2
    ..===.. 8
    ....... 6
    ..==... 9
    ....... 6
    ...==.. 9
    ....... 6
    =*...*= 12
    ....... 6
    ==x=x== 12
    xxx=xxx 6
    ..===.. 10
    ..=n=.. 1
    ..===.. 11
    ....... 6
    ...=... 12
    ...>... 6
    ....... 11
    ..===.. 18
    `,
  ),
];
