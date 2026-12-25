import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

interface Point3D {
  x: number;
  y: number;
  z: number;
}

interface Face3D {
  indices: number[];
  color: string;
}

interface Model3D {
  name: string;
  points: Point3D[];
  faces: Face3D[];
}

const PALETTE_COLORS = [
  '#38bdf8',
  '#f472b6',
  '#4ade80',
  '#facc15',
  '#a78bfa',
  '#fb923c',
];

/**
 * Parses Yaniv's custom `.3d1` 3D object text format (see Mycube.3d1, MYCYL.3D1, MYTRI.3D1).
 */
function parse3d1(name: string, text: string): Model3D {
  const tokens = text
    .split(/\r?\n/)
    .slice(1)
    .join(' ')
    .trim()
    .split(/\s+/)
    .map(Number)
    .filter((n) => !Number.isNaN(n));

  let cursor = 0;
  const numPoints = tokens[cursor++] ?? 0;
  const points: Point3D[] = [];
  for (let i = 0; i < numPoints; i++) {
    points.push({
      x: tokens[cursor++] ?? 0,
      y: tokens[cursor++] ?? 0,
      z: tokens[cursor++] ?? 0,
    });
  }

  const numFaces = tokens[cursor++] ?? 0;
  const faces: Face3D[] = [];
  for (let i = 0; i < numFaces; i++) {
    const a = tokens[cursor++] ?? 0;
    const b = tokens[cursor++] ?? 0;
    const c = tokens[cursor++] ?? 0;
    const d = tokens[cursor++] ?? 0;
    cursor++; // skip face type
    const rawColor = tokens[cursor++] ?? 0;
    // Map legacy integer color values cleanly to vivid RGB colors
    const r = ((rawColor >> 16) & 0xff) || ((rawColor * 37) % 200) + 55;
    const g = ((rawColor >> 8) & 0xff) || ((rawColor * 73) % 200) + 55;
    const bl = (rawColor & 0xff) || ((rawColor * 113) % 200) + 55;
    const color =
      rawColor > 0xffff
        ? `rgb(${r}, ${g}, ${bl})`
        : PALETTE_COLORS[i % PALETTE_COLORS.length];

    const indices = [a, b, c, d].filter((idx, pos, arr) => idx >= 0 && idx < numPoints && (pos < 3 || idx !== arr[0]));
    if (indices.length >= 3) {
      faces.push({ indices, color });
    }
  }

  return { name, points, faces };
}

function buildBuiltinOctahedron(): Model3D {
  const s = 68;
  return {
    name: 'Octahedron',
    points: [
      { x: 0, y: -s, z: 0 },
      { x: s, y: 0, z: 0 },
      { x: 0, y: 0, z: s },
      { x: -s, y: 0, z: 0 },
      { x: 0, y: 0, z: -s },
      { x: 0, y: s, z: 0 },
    ],
    faces: [
      { indices: [0, 1, 2], color: '#38bdf8' },
      { indices: [0, 2, 3], color: '#f472b6' },
      { indices: [0, 3, 4], color: '#4ade80' },
      { indices: [0, 4, 1], color: '#facc15' },
      { indices: [5, 2, 1], color: '#a78bfa' },
      { indices: [5, 3, 2], color: '#fb923c' },
      { indices: [5, 4, 3], color: '#22d3ee' },
      { indices: [5, 1, 4], color: '#f87171' },
    ],
  };
}

export const world3dApplet: AppletDefinition = {
  meta: {
    id: 'world-3d',
    title: 'World 3D Renderer',
    subtitle: 'Painter’s Algorithm Polygon Engine',
    year: '2000',
    javaSourcePath: 'java/applets/world-3d/World3D.java',
    badge: '3D Graphics',
    description:
      'Custom 3D software polygon renderer ported from World3D.java and Yaniv’s .3d1 geometry loader. Supports 3D rotation matrices, painter’s algorithm Z-sorting, perspective projection, and original .3d1 models.',
    controls: [
      'Drag mouse: Orbit 3D object',
      'Scroll wheel / +/-: Zoom distance',
      'Arrow keys: Rotate X / Y',
      'WASD: Pan camera offset',
    ],
    tags: ['TypeScript', '3D Projection', 'Painter’s Algorithm', '.3d1 Loader'],
  },

  mount(container: HTMLElement, _audio: SoundBank): AppletInstance {
    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>3D Model
              <select data-el="model">
                <option value="Mycube.3d1" selected>Mycube.3d1 (Original)</option>
                <option value="MYCYL.3D1">MYCYL.3D1 (Cylinder)</option>
                <option value="MYTRI.3D1">MYTRI.3D1 (Prism)</option>
                <option value="octa">Octahedron (Preset)</option>
              </select>
            </label>
            <label class="checkbox-pill">
              <input type="checkbox" checked data-el="auto" /> Auto-Rotate
            </label>
            <label class="checkbox-pill">
              <input type="checkbox" data-el="wire" /> Wireframe
            </label>
            <button class="btn" data-el="resetBtn">Reset View</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="info">Vertices: 0 • Faces: 0</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="600" height="400" tabindex="0" data-el="canvas"></canvas>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const modelSel = container.querySelector<HTMLSelectElement>('[data-el="model"]')!;
    const autoChk = container.querySelector<HTMLInputElement>('[data-el="auto"]')!;
    const wireChk = container.querySelector<HTMLInputElement>('[data-el="wire"]')!;
    const resetBtn = container.querySelector<HTMLButtonElement>('[data-el="resetBtn"]')!;
    const infoEl = container.querySelector<HTMLElement>('[data-el="info"]')!;

    let model: Model3D = buildBuiltinOctahedron();
    let rotX = 0.45;
    let rotY = 0.65;
    let rotZ = 0;
    let camZ = 220;
    let panX = 0;
    let panY = 0;
    let dragging = false;
    let lastX = 0;
    let lastY = 0;
    let destroyed = false;
    let rafId = 0;
    let lastTime = performance.now();

    const loadSelectedModel = async () => {
      const val = modelSel.value;
      if (val === 'octa') {
        model = buildBuiltinOctahedron();
      } else {
        try {
          const res = await fetch(`${import.meta.env.BASE_URL}assets/world3d/${val}`);
          const text = await res.text();
          model = parse3d1(val, text);
        } catch {
          model = buildBuiltinOctahedron();
        }
      }
      infoEl.textContent = `Vertices: ${model.points.length} • Faces: ${model.faces.length}`;
    };

    const projectAndDraw = () => {
      const w = canvas.width;
      const h = canvas.height;
      ctx.fillStyle = '#070b14';
      ctx.fillRect(0, 0, w, h);

      // Subtle horizon grid
      ctx.strokeStyle = 'rgba(56, 189, 248, 0.08)';
      ctx.lineWidth = 1;
      for (let gx = 0; gx <= w; gx += 40) {
        ctx.beginPath();
        ctx.moveTo(gx, 0);
        ctx.lineTo(gx, h);
        ctx.stroke();
      }
      for (let gy = 0; gy <= h; gy += 40) {
        ctx.beginPath();
        ctx.moveTo(0, gy);
        ctx.lineTo(w, gy);
        ctx.stroke();
      }

      const cx = Math.cos(rotX);
      const sx = Math.sin(rotX);
      const cy = Math.cos(rotY);
      const sy = Math.sin(rotY);
      const cz = Math.cos(rotZ);
      const sz = Math.sin(rotZ);

      const transformed = model.points.map((p) => {
        // Rotate X -> Y -> Z matching World3D.rotate_points3d
        const y1 = p.y * cx - p.z * sx;
        const z1 = p.y * sx + p.z * cx;
        const x2 = p.x * cy - z1 * sy;
        const z2 = p.x * sy + z1 * cy;
        const x3 = x2 * cz - y1 * sz;
        const y3 = x2 * sz + y1 * cz;

        const depth = Math.max(25, z2 + camZ);
        const scale = 320 / depth;
        return {
          sx: w / 2 + panX + x3 * scale,
          sy: h / 2 + panY + y3 * scale,
          z: depth,
        };
      });

      // Calculate face depth and sort back-to-front (Painter's Algorithm)
      const sortedFaces = model.faces
        .map((f) => {
          const avgZ = f.indices.reduce((acc, idx) => acc + transformed[idx].z, 0) / f.indices.length;
          return { face: f, avgZ };
        })
        .sort((a, b) => b.avgZ - a.avgZ);

      for (const { face } of sortedFaces) {
        ctx.beginPath();
        face.indices.forEach((idx, i) => {
          const pt = transformed[idx];
          if (i === 0) ctx.moveTo(pt.sx, pt.sy);
          else ctx.lineTo(pt.sx, pt.sy);
        });
        ctx.closePath();

        if (!wireChk.checked) {
          ctx.fillStyle = face.color;
          ctx.globalAlpha = 0.86;
          ctx.fill();
          ctx.globalAlpha = 1;
        }
        ctx.strokeStyle = wireChk.checked ? face.color : 'rgba(255,255,255,0.45)';
        ctx.lineWidth = wireChk.checked ? 2 : 1;
        ctx.stroke();
      }
    };

    const loop = (now: number) => {
      if (destroyed) return;
      const dt = Math.min(0.05, (now - lastTime) / 1000);
      lastTime = now;
      if (autoChk.checked && !dragging) {
        rotY += dt * 0.9;
        rotX += dt * 0.45;
      }
      projectAndDraw();
      rafId = requestAnimationFrame(loop);
    };

    const onDown = (e: PointerEvent) => {
      dragging = true;
      lastX = e.clientX;
      lastY = e.clientY;
      canvas.setPointerCapture(e.pointerId);
    };
    const onMove = (e: PointerEvent) => {
      if (!dragging) return;
      rotY += (e.clientX - lastX) * 0.01;
      rotX += (e.clientY - lastY) * 0.01;
      lastX = e.clientX;
      lastY = e.clientY;
    };
    const onUp = () => {
      dragging = false;
    };
    const onWheel = (e: WheelEvent) => {
      e.preventDefault();
      camZ = Math.max(90, Math.min(500, camZ + e.deltaY * 0.2));
    };
    const onKeyDown = (e: KeyboardEvent) => {
      if (['ArrowUp', 'ArrowDown', 'ArrowLeft', 'ArrowRight'].includes(e.code)) e.preventDefault();
      if (e.code === 'ArrowLeft') rotY -= 0.1;
      if (e.code === 'ArrowRight') rotY += 0.1;
      if (e.code === 'ArrowUp') rotX -= 0.1;
      if (e.code === 'ArrowDown') rotX += 0.1;
      if (e.code === 'KeyA') panX -= 10;
      if (e.code === 'KeyD') panX += 10;
      if (e.code === 'KeyW') panY -= 10;
      if (e.code === 'KeyS') panY += 10;
      if (e.key === '+' || e.key === '=') camZ = Math.max(90, camZ - 12);
      if (e.key === '-') camZ = Math.min(500, camZ + 12);
    };
    const onReset = () => {
      rotX = 0.45;
      rotY = 0.65;
      rotZ = 0;
      camZ = 220;
      panX = 0;
      panY = 0;
    };

    canvas.addEventListener('pointerdown', onDown);
    canvas.addEventListener('pointermove', onMove);
    canvas.addEventListener('pointerup', onUp);
    canvas.addEventListener('wheel', onWheel, { passive: false });
    window.addEventListener('keydown', onKeyDown);
    modelSel.addEventListener('change', loadSelectedModel);
    resetBtn.addEventListener('click', onReset);

    loadSelectedModel();
    rafId = requestAnimationFrame(loop);

    return {
      destroy() {
        destroyed = true;
        cancelAnimationFrame(rafId);
        canvas.removeEventListener('pointerdown', onDown);
        canvas.removeEventListener('pointermove', onMove);
        canvas.removeEventListener('pointerup', onUp);
        canvas.removeEventListener('wheel', onWheel);
        window.removeEventListener('keydown', onKeyDown);
        modelSel.removeEventListener('change', loadSelectedModel);
        resetBtn.removeEventListener('click', onReset);
      },
    };
  },
};
