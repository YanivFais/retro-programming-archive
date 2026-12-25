export interface GeneratedMaze {
  width: number;
  height: number;
  map: Int32Array;
  floorMap: Int32Array;
  ceilingMap: Int32Array;
  startX: number;
  startY: number;
  exitX: number;
  exitY: number;
}

/**
 * Port of Yaniv's Java mazeGenerator.java:
 * Recursive maze carver generating textured walls, floor, ceiling, start & exit tiles.
 */
export function generateMaze(
  requestedW: number,
  requestedH: number,
  numWallTextures = 11,
  numFloorTextures = 9,
): GeneratedMaze {
  // Ensure odd dimensions >= 7 so 2-cell carving cleanly reaches all corridors
  const width = Math.max(7, requestedW % 2 === 0 ? requestedW + 1 : requestedW);
  const height = Math.max(7, requestedH % 2 === 0 ? requestedH + 1 : requestedH);
  const size = width * height;

  const map = new Int32Array(size);
  const floorMap = new Int32Array(size);
  const ceilingMap = new Int32Array(size);

  const defaultWall = Math.max(2, numWallTextures - 1);
  map.fill(defaultWall);

  const floorTex = numWallTextures + Math.floor(Math.random() * numFloorTextures);
  let ceilingTex = numWallTextures + Math.floor(Math.random() * numFloorTextures);
  if (ceilingTex === floorTex && numFloorTextures > 1) {
    ceilingTex = numWallTextures + ((floorTex - numWallTextures + 1) % numFloorTextures);
  }
  floorMap.fill(floorTex);
  ceilingMap.fill(ceilingTex);

  const idx = (x: number, y: number) => y * width + x;

  const startCellX = 1 + 2 * Math.floor(Math.random() * Math.floor((width - 1) / 2));
  const startCellY = 1 + 2 * Math.floor(Math.random() * Math.floor((height - 1) / 2));
  map[idx(startCellX, startCellY)] = -1;

  const dirs = [
    { dx: 0, dy: -1 },
    { dx: 0, dy: 1 },
    { dx: -1, dy: 0 },
    { dx: 1, dy: 0 },
  ];

  const carve = (x: number, y: number, prevDir: number, rWall: number, lWall: number) => {
    const order = [0, 1, 2, 3].sort(() => Math.random() - 0.5);
    for (const d of order) {
      const { dx, dy } = dirs[d];
      const nx = x + dx * 2;
      const ny = y + dy * 2;
      if (nx <= 0 || nx >= width - 1 || ny <= 0 || ny >= height - 1) continue;
      if (map[idx(nx, ny)] < 0) continue;

      const sameDir = d === prevDir;
      const nextR = sameDir ? rWall : 2 + Math.floor(Math.random() * Math.max(1, numWallTextures - 2));
      const nextL = sameDir ? lWall : 2 + Math.floor(Math.random() * Math.max(1, numWallTextures - 2));

      // Paint corridor walls to match Java BuildPath look
      const px = -dy;
      const py = dx;
      for (const step of [1, 2]) {
        const cx = x + dx * step;
        const cy = y + dy * step;
        map[idx(cx, cy)] = -1;
        if (map[idx(cx + px, cy + py)] >= 0) map[idx(cx + px, cy + py)] = nextR;
        if (map[idx(cx - px, cy - py)] >= 0) map[idx(cx - px, cy - py)] = nextL;
      }

      carve(nx, ny, d, nextR, nextL);
    }
  };

  carve(
    startCellX,
    startCellY,
    -1,
    2 + Math.floor(Math.random() * Math.max(1, numWallTextures - 2)),
    2 + Math.floor(Math.random() * Math.max(1, numWallTextures - 2)),
  );

  // Choose start on top row (y = 1) and exit on bottom row (y = height - 2)
  const topCandidates: number[] = [];
  for (let x = 1; x < width - 1; x++) {
    if (map[idx(x, 1)] < 0) topCandidates.push(x);
  }
  const startX = topCandidates[Math.floor(Math.random() * topCandidates.length)] ?? 1;
  const startY = 1;
  map[idx(startX, 0)] = 1; // Begin wall texture (wall1.jpg)

  const bottomCandidates: number[] = [];
  for (let x = 1; x < width - 1; x++) {
    if (map[idx(x, height - 2)] < 0) bottomCandidates.push(x);
  }
  const exitX = bottomCandidates[Math.floor(Math.random() * bottomCandidates.length)] ?? width - 2;
  const exitY = height - 1;
  map[idx(exitX, exitY)] = 0; // Exit portal wall texture (wall0.jpg)

  return {
    width,
    height,
    map,
    floorMap,
    ceilingMap,
    startX,
    startY,
    exitX,
    exitY,
  };
}
