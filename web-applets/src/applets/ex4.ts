import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

export const ex4Applet: AppletDefinition = {
  meta: {
    id: 'ex4',
    title: 'Interactive Applet Lab (Ex4)',
    subtitle: 'HTML PARAM & Mouse Event Demo',
    year: '2001',
    javaSourcePath: 'java/applets/ex4-interactive/ex4.java',
    badge: 'Lab Applet',
    description:
      'Faithful recreation of university Java Applet assignment ex4.java. Reads customizable label/color parameters, cycles through 3 click states, displays sky.jpg, and triggers yea.wav when hovering over the image.',
    controls: [
      'Click inside canvas to cycle through the 3 applet states',
      'In state 3, hover mouse over the sky image to trigger audio',
      'Customize the <PARAM> label and colors above the canvas',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'Mouse Events', 'Web Audio'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/ex4', ['yea', 'applause']);

    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>PARAM label
              <input type="text" value="long live the queen!" data-el="label" />
            </label>
            <label>Background
              <input type="color" value="#c0c0c0" data-el="bg" />
            </label>
            <label>Foreground
              <input type="color" value="#000000" data-el="fg" />
            </label>
            <button class="btn" data-el="resetBtn">Reset State</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="state">Click State: 0 / 2</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="500" height="350" data-el="canvas"></canvas>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const labelInput = container.querySelector<HTMLInputElement>('[data-el="label"]')!;
    const bgInput = container.querySelector<HTMLInputElement>('[data-el="bg"]')!;
    const fgInput = container.querySelector<HTMLInputElement>('[data-el="fg"]')!;
    const resetBtn = container.querySelector<HTMLButtonElement>('[data-el="resetBtn"]')!;
    const stateEl = container.querySelector<HTMLElement>('[data-el="state"]')!;

    let clicksCount = 0;
    let playing = false;
    const imgRect = { x: 100, y: 120, w: 100, h: 100 };

    const skyImg = new Image();
    skyImg.onload = () => draw();
    skyImg.src = `${import.meta.env.BASE_URL}assets/ex4/sky.jpg`;

    const draw = () => {
      ctx.fillStyle = bgInput.value;
      ctx.fillRect(0, 0, canvas.width, canvas.height);
      ctx.fillStyle = fgInput.value;
      ctx.font = 'italic 30px Georgia, "Times New Roman", serif';
      ctx.textBaseline = 'alphabetic';

      ctx.fillText('click mouse for some action!', 10, 50);
      if (clicksCount === 1) {
        ctx.fillText(labelInput.value, 10, 100);
      } else if (clicksCount === 2) {
        ctx.fillText('move mouse over image!', 10, 90);
        if (skyImg.complete) {
          ctx.drawImage(skyImg, imgRect.x, imgRect.y, imgRect.w, imgRect.h);
        }
        ctx.strokeStyle = playing ? '#22c55e' : '#334155';
        ctx.lineWidth = playing ? 3 : 1;
        ctx.strokeRect(imgRect.x, imgRect.y, imgRect.w, imgRect.h);
      }
      stateEl.textContent = `Click State: ${clicksCount} / 2${playing ? ' (Playing Audio)' : ''}`;
    };

    const onClick = () => {
      clicksCount = (clicksCount + 1) % 3;
      if (clicksCount !== 2 && playing) {
        audio.stop('assets/ex4/yea');
        playing = false;
      }
      draw();
    };

    const onMove = (e: MouseEvent) => {
      if (clicksCount !== 2) return;
      const rect = canvas.getBoundingClientRect();
      const x = ((e.clientX - rect.left) * canvas.width) / rect.width;
      const y = ((e.clientY - rect.top) * canvas.height) / rect.height;
      const inside = x > imgRect.x && x < imgRect.x + imgRect.w && y > imgRect.y && y < imgRect.y + imgRect.h;

      if (inside && !playing) {
        playing = true;
        audio.play('assets/ex4/yea');
        draw();
      } else if (!inside && playing) {
        playing = false;
        audio.stop('assets/ex4/yea');
        draw();
      }
    };

    const onReset = () => {
      clicksCount = 0;
      playing = false;
      audio.stop('assets/ex4/yea');
      draw();
    };

    canvas.addEventListener('click', onClick);
    canvas.addEventListener('mousemove', onMove);
    labelInput.addEventListener('input', draw);
    bgInput.addEventListener('input', draw);
    fgInput.addEventListener('input', draw);
    resetBtn.addEventListener('click', onReset);

    draw();

    return {
      destroy() {
        audio.stop('assets/ex4/yea');
        canvas.removeEventListener('click', onClick);
        canvas.removeEventListener('mousemove', onMove);
        labelInput.removeEventListener('input', draw);
        bgInput.removeEventListener('input', draw);
        fgInput.removeEventListener('input', draw);
        resetBtn.removeEventListener('click', onReset);
      },
    };
  },
};
