## CESS/ENGINE

> A small, header-only C++ chess engine built from scratch using heuristic stuff.

I was very surprised to see this thing plays a normal opening, maybe I am a genius afterall.

---

## What It Does

**What works:**
- Full legal move generation with check, checkmate, and stalemate check
- Minimax search with **Alpha-Beta pruning** and heuristic move ordering
- Heuristic snapshot evaluation (material + center control)
- Clean chess notation input/output (`e2e4`, `g1f3`,..)
- Single-header C++ (`cess_engine.hpp`), easy to install

**What doesn't work:**
- **No Castling** (comign soon)
- **No En Passant** (wth is enpassant)
- **No UCI syntax support yet** (coming soon)

---
### 1. Requirements
- Any C++17 compiler (g++)

### 2. Compile and Run
- Compile with `-O3` flag (or switch from `Debug` to `Release` in Codeblock), it will be faster trust me.

### 3. Usage guide
- Check `main.cpp` for usage guide.

---

## How It Works

1. **Board Representation:** A `9×9` integer grid (0-indexing hurt my brain). Positive = White, Negative = Black (`1=King, 2=Queen, 3=Rook, 4=Bishop, 5=Horse, 6=Pawn`).
2. **Move Generation:** Uses  `directional` offset arrays and flags so Knights, Bishops, Rooks, Queens, and Kings share one loop.
3. **Evaluation (`rating()`):** Normalizes rating into `[-1.0, +1.0]`, rewarding material and central control (different for king pieces).
4. **Search (`get_best_move()`):** Alpha-Beta pruning with heuristic move sorting. Depth `5–6` runs comfortably in ~1 second under some optimization.

---

## Roadmap
- [ ] Add castling and en passant
- [ ] Pawn promotion support
- [ ] Quiescence search
- [ ] Transposition Table to push depth 8+
- [ ] UCI support for bot integration

---

## Author
Made by **Firlance** ([github.com/made-in-abyss](https://github.com/made-in-abyss/)) give me full credit pls
