import type { AppletDefinition, AppletInstance, SoundBank } from '../engine/types';

// Board encoding matching Table.java:
// 1 = Red pawn, 10 = Red queen, -1 = White pawn, -10 = White queen, 0 = empty
type Piece = 0 | 1 | 10 | -1 | -10;
type Player = 1 | -1; // 1 = Red (top -> down), -1 = White (bottom -> up)

interface MoveStep {
  fromX: number;
  fromY: number;
  toX: number;
  toY: number;
  captured?: { x: number; y: number };
}

interface MoveChain {
  fromX: number;
  fromY: number;
  steps: MoveStep[];
  captures: number;
  finalX: number;
  finalY: number;
}

function createInitialBoard(): Piece[][] {
  const b: Piece[][] = Array.from({ length: 8 }, () => Array<Piece>(8).fill(0));
  for (let y = 0; y < 3; y++) {
    for (let x = 0; x < 8; x++) {
      if ((y + x) % 2 === 0) b[y][x] = 1;
    }
  }
  for (let y = 5; y < 8; y++) {
    for (let x = 0; x < 8; x++) {
      if ((y + x) % 2 === 0) b[y][x] = -1;
    }
  }
  return b;
}

function cloneBoard(b: Piece[][]): Piece[][] {
  return b.map((row) => [...row]);
}

function isQueen(p: Piece): boolean {
  return Math.abs(p) === 10;
}

function ownerOf(p: Piece): Player | 0 {
  if (p > 0) return 1;
  if (p < 0) return -1;
  return 0;
}

function applyStep(board: Piece[][], step: MoveStep): void {
  const piece = board[step.fromY][step.fromX];
  board[step.fromY][step.fromX] = 0;
  if (step.captured) {
    board[step.captured.y][step.captured.x] = 0;
  }
  let nextPiece: Piece = piece;
  if (piece === 1 && step.toY === 7) nextPiece = 10;
  if (piece === -1 && step.toY === 0) nextPiece = -10;
  board[step.toY][step.toX] = nextPiece;
}

function findCaptureChains(
  board: Piece[][],
  x: number,
  y: number,
  piece: Piece,
  originX: number,
  originY: number,
  prefix: MoveStep[],
): MoveChain[] {
  const player = ownerOf(piece);
  if (player === 0) return [];

  const queen = isQueen(piece);
  const dirs = queen
    ? [
        { dx: -1, dy: -1 },
        { dx: 1, dy: -1 },
        { dx: -1, dy: 1 },
        { dx: 1, dy: 1 },
      ]
    : player === 1
      ? [
          { dx: -1, dy: 1 },
          { dx: 1, dy: 1 },
        ]
      : [
          { dx: -1, dy: -1 },
          { dx: 1, dy: -1 },
        ];

  const results: MoveChain[] = [];
  for (const { dx, dy } of dirs) {
    const mx = x + dx;
    const my = y + dy;
    const tx = x + dx * 2;
    const ty = y + dy * 2;
    if (tx < 0 || tx >= 8 || ty < 0 || ty >= 8) continue;
    const mid = board[my][mx];
    if (ownerOf(mid) === -player && board[ty][tx] === 0) {
      const step: MoveStep = { fromX: x, fromY: y, toX: tx, toY: ty, captured: { x: mx, y: my } };
      const nextBoard = cloneBoard(board);
      applyStep(nextBoard, step);
      const nextPiece = nextBoard[ty][tx];
      const deeper = findCaptureChains(
        nextBoard,
        tx,
        ty,
        nextPiece,
        originX,
        originY,
        [...prefix, step],
      );
      if (deeper.length > 0) {
        results.push(...deeper);
      } else {
        const steps = [...prefix, step];
        results.push({
          fromX: originX,
          fromY: originY,
          steps,
          captures: steps.length,
          finalX: tx,
          finalY: ty,
        });
      }
    }
  }
  return results;
}

function getLegalMoves(board: Piece[][], player: Player): MoveChain[] {
  const captures: MoveChain[] = [];
  const quiet: MoveChain[] = [];

  for (let y = 0; y < 8; y++) {
    for (let x = 0; x < 8; x++) {
      const p = board[y][x];
      if (ownerOf(p) !== player) continue;

      captures.push(...findCaptureChains(board, x, y, p, x, y, []));

      const queen = isQueen(p);
      const dirs = queen
        ? [
            { dx: -1, dy: -1 },
            { dx: 1, dy: -1 },
            { dx: -1, dy: 1 },
            { dx: 1, dy: 1 },
          ]
        : player === 1
          ? [
              { dx: -1, dy: 1 },
              { dx: 1, dy: 1 },
            ]
          : [
              { dx: -1, dy: -1 },
              { dx: 1, dy: -1 },
            ];

      for (const { dx, dy } of dirs) {
        const tx = x + dx;
        const ty = y + dy;
        if (tx >= 0 && tx < 8 && ty >= 0 && ty < 8 && board[ty][tx] === 0) {
          quiet.push({
            fromX: x,
            fromY: y,
            steps: [{ fromX: x, fromY: y, toX: tx, toY: ty }],
            captures: 0,
            finalX: tx,
            finalY: ty,
          });
        }
      }
    }
  }

  return captures.length > 0 ? captures : quiet;
}

function evaluateBoard(board: Piece[][], perspective: Player): number {
  let score = 0;
  for (let y = 0; y < 8; y++) {
    for (let x = 0; x < 8; x++) {
      const p = board[y][x];
      if (p === 0) continue;
      const val = isQueen(p) ? 5 : 2;
      const advance = p > 0 ? y * 0.08 : (7 - y) * 0.08;
      const signed = (val + advance) * (p > 0 ? 1 : -1);
      score += signed * perspective;
    }
  }
  return score;
}

function minimax(
  board: Piece[][],
  depth: number,
  turn: Player,
  aiPlayer: Player,
  alpha: number,
  beta: number,
): number {
  const moves = getLegalMoves(board, turn);
  if (moves.length === 0) {
    return turn === aiPlayer ? -1000 - depth : 1000 + depth;
  }
  if (depth <= 0) {
    return evaluateBoard(board, aiPlayer);
  }

  if (turn === aiPlayer) {
    let best = -Infinity;
    for (const move of moves) {
      const next = cloneBoard(board);
      move.steps.forEach((s) => applyStep(next, s));
      best = Math.max(best, minimax(next, depth - 1, (turn * -1) as Player, aiPlayer, alpha, beta));
      alpha = Math.max(alpha, best);
      if (beta <= alpha) break;
    }
    return best;
  } else {
    let best = Infinity;
    for (const move of moves) {
      const next = cloneBoard(board);
      move.steps.forEach((s) => applyStep(next, s));
      best = Math.min(best, minimax(next, depth - 1, (turn * -1) as Player, aiPlayer, alpha, beta));
      beta = Math.min(beta, best);
      if (beta <= alpha) break;
    }
    return best;
  }
}

function pickBestAiMove(board: Piece[][], aiPlayer: Player): MoveChain | null {
  const moves = getLegalMoves(board, aiPlayer);
  if (moves.length === 0) return null;
  let bestScore = -Infinity;
  let bestMoves: MoveChain[] = [];
  for (const move of moves) {
    const next = cloneBoard(board);
    move.steps.forEach((s) => applyStep(next, s));
    const score = minimax(next, 3, (aiPlayer * -1) as Player, aiPlayer, -Infinity, Infinity);
    if (score > bestScore) {
      bestScore = score;
      bestMoves = [move];
    } else if (score === bestScore) {
      bestMoves.push(move);
    }
  }
  return bestMoves[Math.floor(Math.random() * bestMoves.length)];
}

export const checkersApplet: AppletDefinition = {
  meta: {
    id: 'checkers',
    title: 'Checkers (Damka)',
    subtitle: 'Strategy Board Game with Lookahead AI',
    year: '2000',
    javaSourcePath: 'java/applets/checkers/standalone-game/GameCheckers.java',
    badge: 'Board Game',
    description:
      '8×8 Checkers (Damka) ported from GameCheckers.java, Table.java, and playComputer.java. Features forced-capture rules, multi-jump capture chains, Queen promotion, 2-player local mode, and a 4-ply minimax AI.',
    controls: [
      'Click piece to select, click highlighted target square to move',
      'Mandatory captures & multi-jumps are highlighted automatically',
      'Toggle 1P vs Computer or 2P Local mode',
    ],
    tags: ['TypeScript', 'HTML5 Canvas', 'Minimax AI', 'Board Game'],
  },

  mount(container: HTMLElement, audio: SoundBank): AppletInstance {
    audio.preload('assets/checkers/sound', ['move', 'yea', 'nqueen', 'gameover', 'applause', 'illegal']);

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
            <label>First Turn
              <select data-el="starter">
                <option value="1" selected>Red Begins</option>
                <option value="-1">White Begins</option>
              </select>
            </label>
            <button class="btn primary" data-el="newBtn">New Game</button>
          </div>
          <div class="toolbar-stats">
            <span class="pill" data-el="counts">Red: 12 • White: 12</span>
            <span class="pill" data-el="turn">Red's Turn</span>
          </div>
        </div>
        <div class="canvas-stage">
          <canvas width="400" height="400" data-el="canvas"></canvas>
        </div>
      </div>
    `;

    const canvas = container.querySelector<HTMLCanvasElement>('[data-el="canvas"]')!;
    const ctx = canvas.getContext('2d')!;
    const modeSel = container.querySelector<HTMLSelectElement>('[data-el="mode"]')!;
    const starterSel = container.querySelector<HTMLSelectElement>('[data-el="starter"]')!;
    const newBtn = container.querySelector<HTMLButtonElement>('[data-el="newBtn"]')!;
    const countsEl = container.querySelector<HTMLElement>('[data-el="counts"]')!;
    const turnEl = container.querySelector<HTMLElement>('[data-el="turn"]')!;

    const CELL = 50;
    let board = createInitialBoard();
    let turn: Player = 1;
    let selected: { x: number; y: number } | null = null;
    let winner: Player | null = null;
    let aiTimer: number | null = null;

    const countPieces = () => {
      let red = 0;
      let white = 0;
      for (const row of board) {
        for (const p of row) {
          if (p > 0) red++;
          else if (p < 0) white++;
        }
      }
      return { red, white };
    };

    const draw = () => {
      const legal = winner ? [] : getLegalMoves(board, turn);
      const selectable = new Set(legal.map((m) => `${m.fromX},${m.fromY}`));
      const selectedMoves = selected
        ? legal.filter((m) => m.fromX === selected!.x && m.fromY === selected!.y)
        : [];
      const targets = new Map<string, MoveChain>();
      for (const m of selectedMoves) {
        targets.set(`${m.finalX},${m.finalY}`, m);
      }

      for (let y = 0; y < 8; y++) {
        for (let x = 0; x < 8; x++) {
          const isDark = (x + y) % 2 === 0;
          ctx.fillStyle = isDark ? '#1e293b' : '#e2e8f0';
          ctx.fillRect(x * CELL, y * CELL, CELL, CELL);

          const key = `${x},${y}`;
          if (selected && selected.x === x && selected.y === y) {
            ctx.fillStyle = 'rgba(250, 204, 21, 0.38)';
            ctx.fillRect(x * CELL, y * CELL, CELL, CELL);
          } else if (targets.has(key)) {
            ctx.fillStyle = 'rgba(34, 197, 94, 0.42)';
            ctx.fillRect(x * CELL, y * CELL, CELL, CELL);
            ctx.fillStyle = '#4ade80';
            ctx.beginPath();
            ctx.arc(x * CELL + CELL / 2, y * CELL + CELL / 2, 7, 0, Math.PI * 2);
            ctx.fill();
          } else if (!selected && selectable.has(key)) {
            ctx.strokeStyle = 'rgba(56, 189, 248, 0.7)';
            ctx.lineWidth = 2;
            ctx.strokeRect(x * CELL + 2, y * CELL + 2, CELL - 4, CELL - 4);
          }

          const p = board[y][x];
          if (p !== 0) {
            const cx = x * CELL + CELL / 2;
            const cy = y * CELL + CELL / 2;
            const r = CELL * 0.37;

            ctx.save();
            ctx.shadowColor = 'rgba(0,0,0,0.45)';
            ctx.shadowBlur = 4;
            ctx.shadowOffsetY = 2;
            ctx.fillStyle = p > 0 ? '#dc2626' : '#f8fafc';
            ctx.beginPath();
            ctx.arc(cx, cy, r, 0, Math.PI * 2);
            ctx.fill();
            ctx.restore();

            ctx.strokeStyle = p > 0 ? '#7f1d1d' : '#94a3b8';
            ctx.lineWidth = 2;
            ctx.beginPath();
            ctx.arc(cx, cy, r - 4, 0, Math.PI * 2);
            ctx.stroke();

            if (isQueen(p)) {
              ctx.fillStyle = p > 0 ? '#fde047' : '#eab308';
              ctx.font = 'bold 18px system-ui, sans-serif';
              ctx.textAlign = 'center';
              ctx.textBaseline = 'middle';
              ctx.fillText('♛', cx, cy + 1);
            }
          }
        }
      }

      if (winner !== null) {
        ctx.fillStyle = 'rgba(15, 23, 42, 0.78)';
        ctx.fillRect(0, 0, 400, 400);
        ctx.textAlign = 'center';
        ctx.fillStyle = winner === 1 ? '#f87171' : '#f8fafc';
        ctx.font = 'bold 28px system-ui, sans-serif';
        ctx.fillText(`${winner === 1 ? 'RED' : 'WHITE'} WINS!`, 200, 190);
        ctx.fillStyle = '#cbd5e1';
        ctx.font = '14px system-ui, sans-serif';
        ctx.fillText('Click "New Game" to play again', 200, 222);
      }

      const { red, white } = countPieces();
      countsEl.textContent = `Red: ${red} • White: ${white}`;
      if (winner !== null) {
        turnEl.textContent = `${winner === 1 ? 'Red' : 'White'} Wins!`;
        turnEl.className = 'pill ok';
      } else {
        const cpuTag = modeSel.value === '1' && turn === -1 ? ' (CPU)' : '';
        turnEl.textContent = `${turn === 1 ? 'Red' : 'White'}'s Turn${cpuTag}`;
        turnEl.className = turn === 1 ? 'pill danger' : 'pill';
      }
    };

    const executeMove = (move: MoveChain) => {
      const beforePiece = board[move.fromY][move.fromX];
      move.steps.forEach((s) => applyStep(board, s));
      const afterPiece = board[move.finalY][move.finalX];

      if (!isQueen(beforePiece) && isQueen(afterPiece)) {
        audio.play('assets/checkers/sound/nqueen');
      } else if (move.captures > 0) {
        audio.play('assets/checkers/sound/yea');
      } else {
        audio.play('assets/checkers/sound/move');
      }

      selected = null;
      const nextTurn = (turn * -1) as Player;
      const nextMoves = getLegalMoves(board, nextTurn);
      if (nextMoves.length === 0) {
        winner = turn;
        audio.play(winner === 1 ? 'assets/checkers/sound/applause' : 'assets/checkers/sound/gameover');
      } else {
        turn = nextTurn;
      }
      draw();

      if (winner === null && modeSel.value === '1' && turn === -1) {
        aiTimer = window.setTimeout(() => {
          const aiMove = pickBestAiMove(board, -1);
          if (aiMove) executeMove(aiMove);
        }, 320);
      }
    };

    const newGame = () => {
      if (aiTimer !== null) clearTimeout(aiTimer);
      board = createInitialBoard();
      turn = Number(starterSel.value) as Player;
      selected = null;
      winner = null;
      draw();
      if (modeSel.value === '1' && turn === -1) {
        aiTimer = window.setTimeout(() => {
          const aiMove = pickBestAiMove(board, -1);
          if (aiMove) executeMove(aiMove);
        }, 320);
      }
    };

    const onClick = (e: MouseEvent) => {
      if (winner !== null) return;
      if (modeSel.value === '1' && turn === -1) return;

      const rect = canvas.getBoundingClientRect();
      const x = Math.floor(((e.clientX - rect.left) * canvas.width) / rect.width / CELL);
      const y = Math.floor(((e.clientY - rect.top) * canvas.height) / rect.height / CELL);
      if (x < 0 || x >= 8 || y < 0 || y >= 8) return;

      const legal = getLegalMoves(board, turn);
      if (selected) {
        const chosen = legal.find(
          (m) => m.fromX === selected!.x && m.fromY === selected!.y && m.finalX === x && m.finalY === y,
        );
        if (chosen) {
          executeMove(chosen);
          return;
        }
      }

      if (ownerOf(board[y][x]) === turn) {
        const hasMoves = legal.some((m) => m.fromX === x && m.fromY === y);
        if (hasMoves) {
          selected = { x, y };
        } else {
          selected = null;
          audio.play('assets/checkers/sound/illegal');
        }
        draw();
      } else {
        selected = null;
        draw();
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
