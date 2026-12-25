import type { TextureSet } from './textures';

export interface SpriteEntity {
  x: number;
  y: number;
  textureIndex: number;
  scale?: number;
}

export interface RaycastScene {
  width: number;
  height: number;
  mapWidth: number;
  mapHeight: number;
  /** -1 = empty path, >= 0 = wall texture index */
  map: Int32Array;
  floorMap: Int32Array;
  ceilingMap: Int32Array;
  playerX: number;
  playerY: number;
  /** Direction in radians (0 = +X, PI/2 = +Y) */
  playerAngle: number;
  sprites: SpriteEntity[];
  fogEnabled?: boolean;
  fogDistance?: number;
}

const TEX_SIZE = 64;
const FOV_SCALE = 0.66; // ~66 deg horizontal FOV

/**
 * High-speed software DDA raycaster rendering textured walls, floor, ceiling,
 * and z-buffered billboard sprites directly into a 32-bit pixel buffer.
 */
export class SoftwareRaycaster {
  public readonly width: number;
  public readonly height: number;
  public readonly imageData: ImageData;
  private readonly pixels: Uint32Array;
  private readonly zBuffer: Float32Array;
  private readonly spriteOrder: Int32Array;
  private readonly spriteDist: Float32Array;

  constructor(width: number, height: number) {
    this.width = width;
    this.height = height;
    this.imageData = new ImageData(width, height);
    this.pixels = new Uint32Array(this.imageData.data.buffer);
    this.zBuffer = new Float32Array(width);
    this.spriteOrder = new Int32Array(2048);
    this.spriteDist = new Float32Array(2048);
  }

  public render(ctx: CanvasRenderingContext2D, scene: RaycastScene, textures: TextureSet): void {
    const { width, height } = this;
    const halfH = height >> 1;
    const dirX = Math.cos(scene.playerAngle);
    const dirY = Math.sin(scene.playerAngle);
    // Camera plane perpendicular to direction vector
    const planeX = -dirY * FOV_SCALE;
    const planeY = dirX * FOV_SCALE;

    const posX = scene.playerX;
    const posY = scene.playerY;
    const mapW = scene.mapWidth;
    const mapH = scene.mapHeight;
    const fogEnabled = scene.fogEnabled ?? true;
    const fogMax = scene.fogDistance ?? 11;

    // 1. Floor & Ceiling casting (horizontal scanlines)
    const rayDirX0 = dirX - planeX;
    const rayDirY0 = dirY - planeY;
    const rayDirX1 = dirX + planeX;
    const rayDirY1 = dirY + planeY;
    const stepBaseX = rayDirX1 - rayDirX0;
    const stepBaseY = rayDirY1 - rayDirY0;
    const posZ = 0.5 * height;

    for (let y = halfH + 1; y < height; y++) {
      const p = y - halfH;
      const rowDistance = posZ / p;
      const floorStepX = (rowDistance * stepBaseX) / width;
      const floorStepY = (rowDistance * stepBaseY) / width;

      let floorX = posX + rowDistance * rayDirX0;
      let floorY = posY + rowDistance * rayDirY0;

      const shade = fogEnabled ? Math.max(0.18, 1 - rowDistance / fogMax) : 1;
      const shade256 = (shade * 256) | 0;

      const floorRowOffset = y * width;
      const ceilRowOffset = (height - y - 1) * width;

      for (let x = 0; x < width; x++) {
        const cellX = floorX | 0;
        const cellY = floorY | 0;

        const tx = ((floorX - cellX) * TEX_SIZE) & (TEX_SIZE - 1);
        const ty = ((floorY - cellY) * TEX_SIZE) & (TEX_SIZE - 1);
        const texIdx = (ty << 6) + tx;

        let fCol = 0xff222222;
        let cCol = 0xff111111;
        if (cellX >= 0 && cellX < mapW && cellY >= 0 && cellY < mapH) {
          const mapIdx = cellY * mapW + cellX;
          const fTex = textures.walls[scene.floorMap[mapIdx]] ?? textures.walls[0];
          const cTex = textures.walls[scene.ceilingMap[mapIdx]] ?? textures.walls[0];
          fCol = fTex[texIdx];
          cCol = cTex[texIdx];
        }

        this.pixels[floorRowOffset + x] = shadeColor(fCol, shade256);
        this.pixels[ceilRowOffset + x] = shadeColor(cCol, shade256);

        floorX += floorStepX;
        floorY += floorStepY;
      }
    }

    // Horizon line fallback
    const horizonOffset = halfH * width;
    for (let x = 0; x < width; x++) {
      this.pixels[horizonOffset + x] = 0xff101018;
    }

    // 2. Wall DDA raycasting (vertical columns)
    for (let x = 0; x < width; x++) {
      const cameraX = (2 * x) / width - 1;
      const rayDirX = dirX + planeX * cameraX;
      const rayDirY = dirY + planeY * cameraX;

      let mapX = posX | 0;
      let mapY = posY | 0;

      const deltaDistX = rayDirX === 0 ? 1e30 : Math.abs(1 / rayDirX);
      const deltaDistY = rayDirY === 0 ? 1e30 : Math.abs(1 / rayDirY);

      let stepX: number;
      let stepY: number;
      let sideDistX: number;
      let sideDistY: number;

      if (rayDirX < 0) {
        stepX = -1;
        sideDistX = (posX - mapX) * deltaDistX;
      } else {
        stepX = 1;
        sideDistX = (mapX + 1.0 - posX) * deltaDistX;
      }

      if (rayDirY < 0) {
        stepY = -1;
        sideDistY = (posY - mapY) * deltaDistY;
      } else {
        stepY = 1;
        sideDistY = (mapY + 1.0 - posY) * deltaDistY;
      }

      let hit = 0;
      let side = 0;
      let texId = 0;
      let steps = 0;

      while (hit === 0 && steps < 96) {
        steps++;
        if (sideDistX < sideDistY) {
          sideDistX += deltaDistX;
          mapX += stepX;
          side = 0;
        } else {
          sideDistY += deltaDistY;
          mapY += stepY;
          side = 1;
        }

        if (mapX < 0 || mapX >= mapW || mapY < 0 || mapY >= mapH) {
          hit = 1;
          texId = 0;
        } else {
          const val = scene.map[mapY * mapW + mapX];
          if (val >= 0) {
            hit = 1;
            texId = val % textures.wallCount;
          }
        }
      }

      const perpWallDist = Math.max(
        0.05,
        side === 0 ? sideDistX - deltaDistX : sideDistY - deltaDistY,
      );
      this.zBuffer[x] = perpWallDist;

      const lineHeight = (height / perpWallDist) | 0;
      let drawStart = (-lineHeight >> 1) + halfH;
      if (drawStart < 0) drawStart = 0;
      let drawEnd = (lineHeight >> 1) + halfH;
      if (drawEnd >= height) drawEnd = height - 1;

      let wallX = side === 0 ? posY + perpWallDist * rayDirY : posX + perpWallDist * rayDirX;
      wallX -= Math.floor(wallX);

      let texX = (wallX * TEX_SIZE) | 0;
      if (side === 0 && rayDirX < 0) texX = TEX_SIZE - texX - 1;
      if (side === 1 && rayDirY > 0) texX = TEX_SIZE - texX - 1;
      texX &= TEX_SIZE - 1;

      const step = TEX_SIZE / Math.max(1, lineHeight);
      let texPos = (drawStart - halfH + lineHeight / 2) * step;

      const wallTex = textures.walls[texId] ?? textures.walls[0];
      const sideFactor = side === 1 ? 0.78 : 1.0;
      const fogFactor = fogEnabled ? Math.max(0.18, 1 - perpWallDist / fogMax) : 1.0;
      const shade256 = (sideFactor * fogFactor * 256) | 0;

      for (let y = drawStart; y <= drawEnd; y++) {
        const texY = (texPos | 0) & (TEX_SIZE - 1);
        texPos += step;
        const col = wallTex[(texY << 6) + texX];
        this.pixels[y * width + x] = shadeColor(col, shade256);
      }
    }

    // 3. Billboarded sprites sorted back-to-front
    const spriteCount = Math.min(scene.sprites.length, this.spriteOrder.length);
    for (let i = 0; i < spriteCount; i++) {
      const s = scene.sprites[i];
      const dx = posX - s.x;
      const dy = posY - s.y;
      this.spriteOrder[i] = i;
      this.spriteDist[i] = dx * dx + dy * dy;
    }

    // Simple insertion/selection sort (fast for typical < 400 sprites)
    for (let i = 1; i < spriteCount; i++) {
      const ord = this.spriteOrder[i];
      const d = this.spriteDist[ord];
      let j = i - 1;
      while (j >= 0 && this.spriteDist[this.spriteOrder[j]] < d) {
        this.spriteOrder[j + 1] = this.spriteOrder[j];
        j--;
      }
      this.spriteOrder[j + 1] = ord;
    }

    const invDet = 1.0 / (planeX * dirY - dirX * planeY);

    for (let i = 0; i < spriteCount; i++) {
      const sp = scene.sprites[this.spriteOrder[i]];
      const spriteX = sp.x - posX;
      const spriteY = sp.y - posY;

      const transformX = invDet * (dirY * spriteX - dirX * spriteY);
      const transformY = invDet * (-planeY * spriteX + planeX * spriteY);
      if (transformY <= 0.15) continue;

      const spriteScreenX = ((width / 2) * (1 + transformX / transformY)) | 0;
      const scale = sp.scale ?? 0.72;
      const spriteHeight = Math.abs((height / transformY) * scale) | 0;
      const spriteWidth = spriteHeight;

      if (spriteWidth <= 0 || spriteHeight <= 0) continue;

      const vOffset = ((height / transformY) * (1 - scale) * 0.35) | 0;
      let drawStartY = ((-spriteHeight >> 1) + halfH + vOffset) | 0;
      if (drawStartY < 0) drawStartY = 0;
      let drawEndY = ((spriteHeight >> 1) + halfH + vOffset) | 0;
      if (drawEndY >= height) drawEndY = height - 1;

      let drawStartX = (-spriteWidth >> 1) + spriteScreenX;
      if (drawStartX < 0) drawStartX = 0;
      let drawEndX = (spriteWidth >> 1) + spriteScreenX;
      if (drawEndX >= width) drawEndX = width - 1;

      const tex = textures.objects[sp.textureIndex] ?? textures.objects[0];
      const fogFactor = fogEnabled ? Math.max(0.25, 1 - transformY / fogMax) : 1.0;
      const shade256 = (fogFactor * 256) | 0;

      for (let stripe = drawStartX; stripe <= drawEndX; stripe++) {
        if (transformY >= this.zBuffer[stripe]) continue;
        const texX =
          ((((stripe - (-spriteWidth / 2 + spriteScreenX)) * TEX_SIZE) / spriteWidth) | 0) &
          (TEX_SIZE - 1);

        for (let y = drawStartY; y <= drawEndY; y++) {
          const d = (y - vOffset) * 256 - height * 128 + spriteHeight * 128;
          const texY = (((d * TEX_SIZE) / spriteHeight / 256) | 0) & (TEX_SIZE - 1);
          const col = tex[(texY << 6) + texX];
          if (col !== 0) {
            this.pixels[y * width + stripe] = shadeColor(col, shade256);
          }
        }
      }
    }

    ctx.putImageData(this.imageData, 0, 0);
  }
}

function shadeColor(abgr: number, shade256: number): number {
  if (shade256 >= 255) return abgr;
  const r = (((abgr & 0xff) * shade256) >> 8) & 0xff;
  const g = ((((abgr >> 8) & 0xff) * shade256) >> 8) & 0xff;
  const b = ((((abgr >> 16) & 0xff) * shade256) >> 8) & 0xff;
  return 0xff000000 | (b << 16) | (g << 8) | r;
}
