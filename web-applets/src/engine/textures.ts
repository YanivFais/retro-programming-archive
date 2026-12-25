/**
 * Loads 64x64 texture images into Uint32Array ABGR buffers suitable for fast
 * ImageData pixel blitting, replicating the Java PixelGrabber + chroma-key pipeline.
 */
export interface TextureSet {
  walls: Uint32Array[];   // walls[0..wallCount-1] + floors[wallCount..]
  objects: Uint32Array[]; // 0x00000000 marks chroma-keyed transparent pixels
  wallCount: number;
  floorCount: number;
}

const TEX_SIZE = 64;

function loadImage(url: string): Promise<HTMLImageElement> {
  return new Promise((resolve, reject) => {
    const img = new Image();
    img.crossOrigin = 'anonymous';
    img.onload = () => resolve(img);
    img.onerror = () => reject(new Error(`Failed to load texture: ${url}`));
    img.src = url;
  });
}

function extractPixels(
  img: HTMLImageElement,
  chromaKeyGreen: boolean,
  rotate90CW: boolean,
): Uint32Array {
  const canvas = document.createElement('canvas');
  canvas.width = TEX_SIZE;
  canvas.height = TEX_SIZE;
  const ctx = canvas.getContext('2d');
  if (!ctx) return new Uint32Array(TEX_SIZE * TEX_SIZE);

  if (rotate90CW) {
    ctx.save();
    ctx.translate(TEX_SIZE, 0);
    ctx.rotate(Math.PI / 2);
    ctx.drawImage(img, 0, 0, TEX_SIZE, TEX_SIZE);
    ctx.restore();
  } else {
    ctx.drawImage(img, 0, 0, TEX_SIZE, TEX_SIZE);
  }

  const { data } = ctx.getImageData(0, 0, TEX_SIZE, TEX_SIZE);
  const out = new Uint32Array(TEX_SIZE * TEX_SIZE);

  for (let y = 0; y < TEX_SIZE; y++) {
    for (let x = 0; x < TEX_SIZE; x++) {
      const idx = (y * TEX_SIZE + x) * 4;
      const r = data[idx];
      const g = data[idx + 1];
      const b = data[idx + 2];

      // Java pacman.java chroma key: (r&248)==0 && (b&248)==0 && ((g&248)==64 || (g&248)==56)
      // Also catch JPEG compression artifacts around dark green (r < 24 && b < 24 && g >= 44 && g <= 84)
      if (chromaKeyGreen && r < 26 && b < 26 && g >= 42 && g <= 86) {
        out[y * TEX_SIZE + x] = 0;
      } else {
        // Little-endian ABGR for Uint32Array view on ImageData
        out[y * TEX_SIZE + x] = (255 << 24) | (b << 16) | (g << 8) | r;
      }
    }
  }
  return out;
}

let cachedTextures: Promise<TextureSet> | null = null;

// Legacy Java raycaster indexed walls/sprites transposed, so these JPGs are stored rotated 90° CCW.
const ROTATE_WALLS = new Set([0, 2, 3, 4, 5, 6, 7, 8, 10, 11]);
const ROTATE_OBJECTS = new Set([2, 3, 4, 5]);

export function loadRaycasterTextures(
  wallCount = 12,
  floorCount = 10,
  objectCount = 6,
): Promise<TextureSet> {
  if (cachedTextures) return cachedTextures;
  const base = `${import.meta.env.BASE_URL}assets/pacman/graphics`;

  cachedTextures = (async () => {
    const loadGroup = async (
      prefix: string,
      count: number,
      chromaKey: boolean,
      rotateSet?: Set<number>,
    ) => {
      const jobs: Promise<Uint32Array>[] = [];
      for (let i = 0; i < count; i++) {
        const rotate = rotateSet?.has(i) ?? false;
        jobs.push(
          loadImage(`${base}/${prefix}${i}.jpg`)
            .then((img) => extractPixels(img, chromaKey, rotate))
            .catch(() => new Uint32Array(TEX_SIZE * TEX_SIZE).fill(0xff444444)),
        );
      }
      return Promise.all(jobs);
    };

    const [objects, wallImgs, floorImgs] = await Promise.all([
      loadGroup('object', objectCount, true, ROTATE_OBJECTS),
      loadGroup('wall', wallCount, false, ROTATE_WALLS),
      loadGroup('floor', floorCount, false),
    ]);

    return {
      walls: [...wallImgs, ...floorImgs],
      objects,
      wallCount,
      floorCount,
    };
  })();

  return cachedTextures;
}
