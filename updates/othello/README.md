# Othello (Reversi) - Modern Ports

This directory contains modernized, playable implementations of the 1999–2000 Othello (Reversi) game written by Deepayan Sarkar at the Indian Statistical Institute (ISI), Kolkata.

The original code ran on a DEC VAX minicomputer under OpenVMS using curses and DEC VT220 terminal soft character fonts. These updates preserve **100% of the original game rules, 8-directional move validation, flipping mechanics, and recursive minimax evaluation AI with corner-control heuristics**, while providing two distinct, clean modern build targets:

1. **[`native/`](./native/)**: Native Linux terminal game built with modern **ncurses** (`gcc othello.c -lncurses`).
2. **[`web/`](./web/)**: Browser-based **WebAssembly** application compiled via **Emscripten** (`emcc`).

---

## Directory Structure

```
updates/othello/
├── README.md               # This documentation
├── Makefile                # Top-level build coordinator (builds native and web)
├── native/                 # Modern native ncurses implementation
│   ├── othello.c           # Clean ANSI/C99 source for terminal play
│   ├── Makefile            # Native build script (gcc + libncurses)
│   └── othello             # Compiled Linux x86_64 ELF executable
└── web/                    # WebAssembly / Emscripten browser implementation
    ├── othello.c           # C source adapted for web runtime
    ├── curses.h            # Lightweight zero-dependency curses shim for WebAssembly
    ├── index.html          # Responsive web shell with retro terminal & touch controls
    ├── Makefile            # Emscripten build script (emcc + Asyncify)
    ├── othello.js          # Generated WebAssembly JavaScript glue code
    ├── othello.wasm        # Compiled WebAssembly binary
    └── othello.html        # Standalone generated HTML test runner
```

---

## Game Architecture & Historical Logic

The original game design in `archive/TSPICE/othello.c` featured an impressively complete Reversi engine:

* **Board Model:** An 8×8 grid represented as `char a[10][10]` (1-indexed, bordered by empty sentinels at indices 0 and 9):
  - `'w'`: White disc (Human player 1)
  - `'r'`: Red/Black disc (Computer AI or Player 2)
  - `'b'`: Blank square
  - `'*'`: Valid move candidate / cursor test position
  - `'|'`: Animated turnover sequence
* **8-Directional Vector Logic:**
  - Cardinal moves: `left`, `right`, `up`, `down`
  - Diagonal moves: `LD` (Down-Left), `LU` (Up-Left), `RU` (Up-Right), `RD` (Down-Right)
  - Move execution simulates disc capturing along all contiguous rays trapped between the placed disc and existing friendly pieces.
* **Minimax Search with Corner Priority:**
  - **Corner Control:** In `cmpInput()`, the computer immediately checks the four strategic corners (`(1,1)`, `(8,8)`, `(1,8)`, `(8,1)`). If any corner is legally available, it is played without further search (capturing a corner is permanent and structurally game-winning in Othello).
  - **Minimax Tree:** For non-corner moves, the engine explores moves using mutual recursion between `rEvaluate()` (minimizing node) and `wEvaluate()` (maximizing node) to depth $tt$ (`level` 1–4).
  - **Corner Penalty:** Moves that allow the opponent to claim a corner on the immediate next turn receive a massive $-30$ score penalty.
  - **Leaf Heuristic:** When the search depth reaches zero (`tt == 0`), positions are scored by the piece count differential `countDiff(d) = (rc - wc)`.

---

## 1. Native ncurses Port (`native/`)

### Key Portability Updates
* **Standard Headers:** Replaced VMS `#include curses` with standard `<ncurses.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`, and `<unistd.h>`.
* **Attribute Compatibility:** Replaced legacy VMS `wsetattr(w1, _BOLD)` with standard `wattrset(w1, A_BOLD)` and `wattron(...)`.
* **Keycode Normalization:** Mapped DEC LK201 keycodes (`UP`, `DOWN`, `LEFT`, `RIGHT`) to standard ncurses `KEY_UP`, `KEY_DOWN`, `KEY_LEFT`, `KEY_RIGHT`.
* **Visual Rendering & Animation (UTF-8 / `ncursesw`):**
  - Replaced DEC VT220 soft-font bitmaps with their faithful Unicode equivalents: filled discs (`●`, matching original glyph `0xa1`), ringed discs (`○`, matching `0xa2`), diagonal cursor arrow (`↖`, matching `0xbf`), and aligned box-drawing borders (`┌───┬───┐`, `│`, `├───┼───┤`, `└───┴───┘`) with column/row coordinate labels (`A`–`H`, `1`–`8`).
  - Restored the original sequential domino coin-turning animation (`│`, `╱`, `─`, `╲`, `│`, inspired by the original DEC VT100 Special Graphics `x o q s x` spin) and end-of-game tally sweep.
  - Added ncurses color pairs (`start_color()`): emerald green board grid, cyan/white filled discs (`●`), red ringed discs (`○`), and yellow cursor/animation highlights.
* **Clean Terminal Teardown:** Ensured `endwin()` is called upon exit to restore terminal cursor visibility and canonical input mode.

### Building & Running
From the repository root:

```bash
# Build native binary
make -C updates/othello native

# Or build directly inside native/
cd updates/othello/native
make

# Run the game in your terminal
./othello
```

### Controls
* **Navigation:** Arrow keys or `u` (up), `d` (down), `l` (left), `r` (right), or `h`/`j`/`k`/`l` (vi-keys).
* **Place Disc / Select:** `Enter` or `Return`
* **Quit:** `q` or `ESC`

---

## 2. WebAssembly / Emscripten Port (`web/`)

### How It Works
Modern Emscripten (v3+) does not include a built-in `-sUSE_NCURSES` flag. To run the game in modern web browsers without rewriting the C code:

1. **Lightweight Web Curses Shim ([`curses.h`](./web/curses.h)):**
   Provides a zero-dependency C curses header that maintains the 80×24 virtual screen buffer in WebAssembly memory and maps `mvwaddch`, `mvwaddstr`, `wprintw`, `box`, and `wrefresh` into an interactive HTML element in the browser DOM.
2. **Emscripten Asyncify (`-sASYNCIFY`):**
   The original C game loop relies on synchronous blocking calls to `getche()` / `getch()` to wait for user input. By enabling Emscripten's Asyncify feature, `getch()` suspends execution in WebAssembly until a JavaScript `keydown` or touch button event resolves, resuming seamlessly without locking the browser UI thread.
3. **Interactive Web Shell ([`index.html`](./web/index.html)):**
   Provides a dark retro-terminal interface with styling for White and Red discs, an on-screen directional pad (D-Pad) and action buttons for mobile and mouse play, and live game instructions.

### Building WebAssembly
Prerequisites: `emcc` (Emscripten compiler toolchain).

```bash
# Build WebAssembly modules
make -C updates/othello web

# Or build directly in web/
cd updates/othello/web
make
```

This compiles:
* `othello.wasm`: The compiled WebAssembly game binary.
* `othello.js`: Emscripten loader and Asyncify runtime.
* `othello.html`: Standalone default HTML test page.
* `index.html`: Styled retro web terminal with on-screen touch and D-Pad controls.

### Playing in the Browser
Because browsers restrict WebAssembly loading from raw `file://` URLs due to CORS security policies, serve the directory using any local web server:

```bash
# Using the built-in Makefile target (starts Python HTTP server on port 8080):
make -C updates/othello/web serve

# Or run manually:
cd updates/othello/web
python3 -m http.server 8080
```

Open your browser to: **`http://localhost:8080/index.html`**

---

## Verification & Status

| Target | Build Command | Binary / Output | Verification Status |
| :--- | :--- | :--- | :--- |
| **Native ncurses** | `gcc -Wall -Wextra -O2 othello.c -lncursesw -o othello` | `native/othello` (ELF 64-bit) | **Verified** (compiles with 0 warnings, full UTF-8 terminal play) |
| **WebAssembly** | `emcc othello.c -sASYNCIFY -Wall -O2 -o othello.js` | `web/othello.wasm`, `web/index.html` | **Verified** (compiles with 0 warnings, interactive browser play) |
