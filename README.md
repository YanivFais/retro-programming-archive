# Retro Programming Archive & HTML5 Java Applet Recreations

A curated archive of personal programming projects from ~1996–2003 across **C/C++ (DOS & Win32/MFC)**, **Delphi**, **Visual Basic**, and **Java Applets & Coursework**, paired with **modern HTML5 Canvas + TypeScript** recreations of the Java Applets.

These are games I created long, long ago while learning to program. Vibe coding moved them to new technologies 🙂

**[Play them in your browser](https://yanivfais.github.io/retro-programming-archive/)**

## Interactive Web Showcase (`web-applets/`)

All classic Java Applets have been recreated as standalone, zero-plugin browser apps using **TypeScript**, **HTML5 Canvas**, and **Web Audio** (with the original textures, 3D geometry files, and converted `.au` sound effects):

| Applet | Description | Original Java Source |
| :--- | :--- | :--- |
| **Pac-Man 3D** | First-person software DDA raycaster with procedural mazes, pellets, power pills, roaming/fleeing ghosts, and `Tab` radar map | [`java/applets/pacman-3d/pacman.java`](java/applets/pacman-3d/pacman.java) |
| **Maze 3D Explorer** | Textured floor/ceiling/wall raycasting engine with toggleable distance fog and overhead map | [`java/applets/maze-3d/maze.java`](java/applets/maze-3d/maze.java) |
| **World 3D Renderer** | Software 3D polygon renderer using painter's algorithm Z-sorting and `.3d1` model loading (`Mycube.3d1`, `MYCYL.3D1`, `MYTRI.3D1`) | [`java/applets/world-3d/World3D.java`](java/applets/world-3d/World3D.java) |
| **Checkers (Damka)** | 8×8 Checkers with forced captures, multi-jump chains, queen promotion, 2P mode, and 4-ply minimax AI | [`java/applets/checkers/standalone-game/GameCheckers.java`](java/applets/checkers/standalone-game/GameCheckers.java) |
| **Tanks Artillery** | 2D procedural terrain artillery duel with projectile physics, crater carving, trajectory trace, and ballistic CPU solver | [`java/applets/tanks/TanksGame/TanksGame.java`](java/applets/tanks/TanksGame/TanksGame.java) |
| **Tic-Tac-Toe (TTT)** | 3×3 Tic-Tac-Toe with minimax lookahead AI, configurable starter, and 2P local mode | [`java/applets/tic-tac-toe/TTT/TTT.java`](java/applets/tic-tac-toe/TTT/TTT.java) |
| **Interactive Lab (Ex4)** | University Java applet lab with live `<PARAM>` customization, 3-state click progression, and hover audio zone | [`java/applets/ex4-interactive/ex4.java`](java/applets/ex4-interactive/ex4.java) |

### New for the Web

**[Astro Lanes](https://yanivfais.github.io/retro-programming-archive/#astro-lanes)** is not a recreation but a new game in the spirit of *SkyRoads* (Bluemoon, 1993), with original code, graphics, sounds and ten original routes. Fly a small ship along roads in space: change speed, steer, jump gaps, and watch for boost, tar, ice, burning and refill tiles. Routes are plain text maps in [`routes.ts`](web-applets/src/lanes/routes.ts); after editing one, `npm run check:routes -- --write` proves it can still be finished and records its demo flight.

### Running the Web Showcase

```bash
cd web-applets
npm install
npm run dev
```

---

## Archive Directory Layout

- **`web-applets/`** — Modern TypeScript + HTML5 Canvas recreations and showcase webpage
- **`java/`**
  - `applets/` — Original Java Applet sources (`pacman-3d`, `maze-3d`, `world-3d`, `checkers`, `tanks`, `tic-tac-toe`, `igame-multiplayer`, `ex4-interactive`)
  - `coursework/` — Java OOP & data structures coursework (`bank-system`, `tree23`, `ex1a`–`ex3`)
- **`c-cpp/`**
  - `dos-3d-engine/` — Early DOS Mode-13h 3D polygon & raycasting experiments
  - `dos-games/` — DOS C/C++ games & assets (`tic-tac-toe`, `checkers`, `soccer`, `tank-3d`, `pathfinding`, `pacman-sprites`)
  - `dos-tools/` — DOS graphics, font, sound, and TSR utilities
  - `mfc-calculator/`, `mfc-tic-tac-toe/`, `dos-calc/` — Win32 MFC & console calculator/game apps
  - `tau-robot-simulator/` — Tel Aviv University C++ robot/cannon interpreter project
- **`delphi/`** — Object Pascal / Delphi projects (`graph-plotter`, `matrix`, `palette-changer`, `replace-wallpaper`, `rush-hour`, `snake`, `tanks`, `tic-tac-toe`)
- **`vb/`** — Early Visual Basic bookmark converter & image viewer (`bookmark-and-viewer`)
