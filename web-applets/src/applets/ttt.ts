import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

type Cell = 0 | 1 | 2; // 0=empty, 1=X, 2=O

interface WinResult {
  winner: Cell;
  line: [number, number, number] | null;
}

const WIN_LINES: [number, number, number][] = [
  [0, 1, 2],
  [3, 4, 5],
  [6, 7, 8],
  [0, 3, 6],
  [1, 4, 7],
  [2, 5, 8],
  [0, 4, 8],
  [2, 4, 6],
];

function checkWinner(board: Cell[]): WinResult {
  for (const line of WIN_LINES) {
    const [a, b, c] = line;
    if (board[a] !== 0 && board[a] === board[b] && board[a] === board[c]) {
      return { winner: board[a], line };
    }
  }
  return { winner: 0, line: null };
}

function minimax(board: Cell[], depth: number, turn: 1 | 2, aiMark: 1 | 2): number {
  const { winner } = checkWinner(board);
  if (winner === aiMark) return 10 - depth;
  if (winner !== 0) return depth - 10;
  if (board.every((c) => c !== 0)) return 0;

  const isMax = turn === aiMark;
  let best = isMax ? -Infinity : Infinity;
  const nextTurn = (turn === 1 ? 2 : 1) as 1 | 2;

  for (let i = 0; i < 9; i++) {
    if (board[i] !== 0) continue;
    board[i] = turn;
    const val = minimax(board, depth + 1, nextTurn, aiMark);
    board[i] = 0;
    best = isMax ? Math.max(best, val) : Math.min(best, val);
  }
  return best;
}

function pickBestMove(board: Cell[], aiMark: 1 | 2): number {
  let bestVal = -Infinity;
  let bestMoves: number[] = [];
  const nextTurn = (aiMark === 1 ? 2 : 1) as 1 | 2;

  for (let i = 0; i < 9; i++) {
    if (board[i] !== 0) continue;
    board[i] = aiMark;
    const val = minimax(board, 0, nextTurn, aiMark);
    board[i] = 0;
    if (val > bestVal) {
      bestVal = val;
      bestMoves = [i];
    } else if (val === bestVal) {
      bestMoves.push(i);
    }
  }
  return bestMoves[Math.floor(Math.random() * bestMoves.length)] ?? -1;
}

export const tttApplet: AppletDefinition = {
  meta: {
    id: 'ttt',
    title: 'Tic-Tac-Toe (TTT)',
    subtitle: 'Minimax AI & 2-Player Classic',
    year: '2000',
    javaSourcePath: 'java/applets/tic-tac-toe/TTT/TTT.java',
    badge: 'Classic Game',
    description:
      'Port of TTT.java featuring optimal minimax game-tree lookahead AI, configurable starting mark (X or O), 2-player local mode, animated winning-line highlights, and retro audio cues.',
    controls: [
      'Click any empty cell on the 3×3 grid to place X or O',
      'Switch between 1P vs CPU and 2P Local mode',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'Minimax AI', 'Strategy'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/ttt/sound', ['move', 'gameover', 'endgame']);

    container.innerHTML = `
      <div class="applet-shell">
        <div class="applet-toolbar">
          <div class="toolbar-group">
            <label>Mode
              <select data-el="mode">
                <option value="1" selected>1 Player (X) vs CPU (O)</option>
                <option value="2">2 Players (Local)</option>
              </select>
            </label>
            <label>Starter
              <select data-el="starter">
                <option value="1" selected>X Begins</option>
                <option value="2">O Begins</option>
              </select>
            </label>
            <button class="btn primary" data-el="newBtn">New Game</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="score">X: 0 • O: 0 • Draws: 0</span>
            <span class="pill" data-el="status">X's Turn</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="330" height="330" data-el="canvas"></canvas>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const modeSel = container.querySelector<HTMLSelectElement>('[data-el="mode"]')!;
    const starterSel = container.querySelector<HTMLSelectElement>('[data-el="starter"]')!;
    const newBtn = container.querySelector<HTMLButtonElement>('[data-el="newBtn"]')!;
    const scoreEl = container.querySelector<HTMLElement>('[data-el="score"]')!;
    const statusEl = container.querySelector<HTMLElement>('[data-el="status"]')!;

    const CELL = 110;
    let board: Cell[] = Array<Cell>(9).fill(0);
    let turn: 1 | 2 = 1;
    let gameOver = false;
    let winLine: [number, number, number] | null = null;
    let scores = { x: 0, o: 0, draws: 0 };
    let aiTimer: number | null = null;

    const draw = () => {
      ctx.fillStyle = '#0f172a';
      ctx.fillRect(0, 0, 330, 330);

      // Grid lines
      ctx.strokeStyle = '#334155';
      ctx.lineWidth = 4;
      for (let i = 1; i <= 2; i++) {
        ctx.beginPath();
        ctx.moveTo(i * CELL, 14);
        ctx.lineTo(i * CELL, 316);
        ctx.stroke();

        ctx.beginPath();
        ctx.moveTo(14, i * CELL);
        ctx.lineTo(316, i * CELL);
        ctx.stroke();
      }

      // Marks
      for (let i = 0; i < 9; i++) {
        const col = i % 3;
        const row = Math.floor(i / 3);
        const cx = col * CELL + CELL / 2;
        const cy = row * CELL + CELL / 2;
        if (board[i] === 1) {
          ctx.strokeStyle = '#38bdf8';
          ctx.lineWidth = 8;
          ctx.lineCap = 'round';
          ctx.beginPath();
          ctx.moveTo(cx - 28, cy - 28);
          ctx.lineTo(cx + 28, cy + 28);
          ctx.moveTo(cx + 28, cy - 28);
          ctx.lineTo(cx - 28, cy + 28);
          ctx.stroke();
        } else if (board[i] === 2) {
          ctx.strokeStyle = '#f472b6';
          ctx.lineWidth = 8;
          ctx.beginPath();
          ctx.arc(cx, cy, 30, 0, Math.PI * 2);
          ctx.stroke();
        }
      }

      if (winLine) {
        const [a, , c] = winLine;
        const ax = (a % 3) * CELL + CELL / 2;
        const ay = Math.floor(a / 3) * CELL + CELL / 2;
        const cx = (c % 3) * CELL + CELL / 2;
        const cy = Math.floor(c / 3) * CELL + CELL / 2;
        ctx.strokeStyle = '#facc15';
        ctx.lineWidth = 6;
        ctx.lineCap = 'round';
        ctx.beginPath();
        ctx.moveTo(ax, ay);
        ctx.lineTo(cx, cy);
        ctx.stroke();
      }

      scoreEl.textContent = `X: ${scores.x} • O: ${scores.o} • Draws: ${scores.draws}`;
    };

    const place = (idx: number) => {
      if (gameOver || board[idx] !== 0) return;
      board[idx] = turn;
      audio.play('assets/ttt/sound/move');

      const res = checkWinner(board);
      if (res.winner !== 0) {
        gameOver = true;
        winLine = res.line;
        if (res.winner === 1) scores.x++;
        else scores.o++;
        statusEl.textContent = `${res.winner === 1 ? 'X' : 'O'} Wins!`;
        statusEl.className = 'pill ok';
        audio.play('assets/ttt/sound/gameover');
        draw();
        return;
      }

      if (board.every((c) => c !== 0)) {
        gameOver = true;
        scores.draws++;
        statusEl.textContent = 'Draw!';
        statusEl.className = 'pill warn';
        audio.play('assets/ttt/sound/endgame');
        draw();
        return;
      }

      turn = turn === 1 ? 2 : 1;
      statusEl.textContent = `${turn === 1 ? 'X' : 'O'}'s Turn${modeSel.value === '1' && turn === 2 ? ' (CPU)' : ''}`;
      statusEl.className = 'pill';
      draw();

      if (modeSel.value === '1' && turn === 2) {
        aiTimer = window.setTimeout(() => {
          const mv = pickBestMove(board, 2);
          if (mv >= 0) place(mv);
        }, 240);
      }
    };

    const newGame = () => {
      if (aiTimer !== null) clearTimeout(aiTimer);
      board = Array<Cell>(9).fill(0);
      turn = Number(starterSel.value) as 1 | 2;
      gameOver = false;
      winLine = null;
      statusEl.textContent = `${turn === 1 ? 'X' : 'O'}'s Turn${modeSel.value === '1' && turn === 2 ? ' (CPU)' : ''}`;
      statusEl.className = 'pill';
      draw();
      if (modeSel.value === '1' && turn === 2) {
        aiTimer = window.setTimeout(() => {
          const mv = pickBestMove(board, 2);
          if (mv >= 0) place(mv);
        }, 240);
      }
    };

    const onClick = (e: MouseEvent) => {
      if (gameOver) return;
      if (modeSel.value === '1' && turn === 2) return;
      const rect = canvas.getBoundingClientRect();
      const x = Math.floor(((e.clientX - rect.left) * canvas.width) / rect.width / CELL);
      const y = Math.floor(((e.clientY - rect.top) * canvas.height) / rect.height / CELL);
      if (x >= 0 && x < 3 && y >= 0 && y < 3) {
        place(y * 3 + x);
      }
    };

    canvas.addEventListener('click', onClick);
    newBtn.addEventListener('click', newGame);
    modeSel.addEventListener('change', newGame);
    starterSel.addEventListener('change', newGame);

    newGame();

    return {
      destroy() {
        if (aiTimer !== null) clearTimeout(aiTimer);
        canvas.removeEventListener('click', onClick);
        newBtn.removeEventListener('click', newGame);
        modeSel.removeEventListener('change', newGame);
        starterSel.removeEventListener('change', newGame);
      },
    };
  },
};
