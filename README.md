# Duke Introductory C Programming — Specialization Projects

> A from-scratch C implementation of the signature projects of the
> **Duke University "Introductory C Programming" Specialization** (Coursera, 4 courses),
> part of a [csdiy.wiki](https://csdiy.wiki/) full-catalog build.

![status](https://img.shields.io/badge/status-complete-brightgreen)
![language](https://img.shields.io/badge/C-C11-informational)
![license](https://img.shields.io/badge/license-MIT-blue)

## Overview

The Duke specialization teaches C by building **one program incrementally across the four
courses**: a Monte Carlo simulator that estimates poker-hand win probabilities. Along the way
it covers the "Seven Steps" of problem solving, testing/debugging, pointers & arrays, recursion,
file I/O, and dynamic memory management.

Because the graded Coursera notebooks are gated, this repository is an **independent
reimplementation from the specialization's public specification**, crediting the course. It
rebuilds the capstone poker project end-to-end plus the supporting standalone assignments:

- **Card model** (`c2prj1_cards`) — the `card_t` / `suit_t` representation, 0–51 numbering.
- **Deck management** (`c3prj1_deck` / `c4prj1_deck`) — growable deck of card pointers, a full
  52-card build, and a Fisher–Yates shuffle.
- **Hand evaluation** (`c3prj2_eval`) — full 5-of-any-N poker ranking with tie-breaking.
- **Input parsing** (`c4prj2_input`) — reading hands/boards from text, removing used cards.
- **Monte Carlo capstone** (`c4prj3_finish`) — deals remaining community cards thousands of
  times and reports each player's equity.
- Supporting exercises — a **sorting** algorithm (course 2), **matrix rotation** (course 3,
  pointers & arrays), and the course-1 **retirement** savings simulation.

## Results (measured on Windows, MSYS2 UCRT64 gcc 14.2.0, CPU)

The Monte Carlo engine's output matches **published poker equities**, which validates the hand
evaluator and simulator end-to-end (evidence in [`results/`](results/)):

| Scenario | Measured (this repo) | Known reference |
|---|---|---|
| AA vs KK, preflop, 200k trials | AA **82.7%** / KK 17.8% (win+tie) | ~82% / ~18% (classic ~4.5:1) |
| AKs vs QQ vs 72o, 200k trials | QQ **46.0%**, AKs 43.0%, 72o 11.6% | ~46% / ~43% / ~11.5% |
| AA vs KK on Q-J-5 flop, 100k trials | AA **89.8%** / KK 10.2% | ~90% / ~10% |

Unit tests: **306 assertions, 0 failures** (179 card/deck + 127 hand-evaluation/parsing).

![Measured Monte Carlo poker equities](results/equities.png)

## Implemented assignments

- [x] **Card representation** — `card_from_num`, `card_from_letters`, `value_letter`,
  `suit_letter`, `print_card` (`cards/card.c`).
- [x] **Deck** — `build_deck`, `add_card_to`, `shuffle`, `free_deck` (`cards/deck.c`).
- [x] **Hand evaluation** — all 9 rankings (straight flush → high card), ace-low wheel,
  7-card best-five, `compare_hands` with full kicker tie-breaking (`poker/eval.c`).
- [x] **Input parsing** — `hand_from_string`, `read_input`, `remove_used_cards`
  (`poker/input.c`).
- [x] **Monte Carlo capstone** — `run_montecarlo` + CLI driver, fixed or random boards
  (`poker/poker.c`, `poker/main.c`).
- [x] **Sorting** — verified against `qsort` (`exercises/sorting.c`).
- [x] **Matrix rotation** — in-place 90° clockwise (`exercises/matrix.c`).
- [x] **Retirement simulation** — monthly compounding (`exercises/retirement.c`).

## Project structure

```
duke-intro-c/
├── cards/        card.{c,h}, deck.{c,h}     — shared card/deck data types
├── poker/        eval, input, poker, main   — evaluation + Monte Carlo capstone
├── exercises/    sorting, matrix, retirement — standalone course assignments
├── tests/        test_cards, test_eval, test_util.h — 306-assertion suite
├── data/         sample hands / board files
├── results/      captured test + simulation output, equity figure
├── Makefile      build all + `make test`
└── LICENSE       MIT (our own code only)
```

## How to run

```bash
# Toolchain: any C11 gcc/clang + make. On Windows this uses MSYS2 UCRT64.
make                 # build all binaries into bin/
make test            # run the 306-assertion unit test suite

# Monte Carlo poker equity:
#   poker <hands_file> [board_file|-] [n_trials] [board_size] [seed]
./bin/poker data/hands_aakk.txt - 200000 5 12345     # AA vs KK preflop
./bin/poker data/hands_three.txt - 200000 5 777      # 3-way
./bin/poker data/hands_aakk.txt data/board_demo.txt 100000 5 999  # fixed flop

# Exercises:
echo "5 3 8 1 9 2" | ./bin/sorting
./bin/matrix
./bin/retirement

# Regenerate the figure (uses the shared csdiy Python venv):
D:/Project/_csdiy/.venv-ml/Scripts/python.exe results/make_figure.py
```

## Verification

- **Unit tests** (`make test`): 306 assertions across card numbering, deck build/shuffle
  invariants, every poker ranking (including the A-2-3-4-5 wheel and 7-card best-five),
  `compare_hands` tie-breaking, and input parsing. Output: [`results/test_output.txt`](results/test_output.txt).
- **End-to-end validation**: measured Monte Carlo equities match published poker numbers —
  [`results/montecarlo_output.txt`](results/montecarlo_output.txt).
- **Memory safety**: `-fsanitize=address/undefined` does **not** link on MSYS2 UCRT64 (no
  `libasan` shipped) and valgrind/drmemory are unavailable on Windows, so verification uses
  **gcc 14 `-fanalyzer`** static analysis instead. All sources pass with zero warnings; it
  caught and drove the fix of a real use-after-free in `remove_used_cards`
  ([`results/memory_analysis.txt`](results/memory_analysis.txt)).
- All code compiles cleanly under `-Wall -Wextra -std=c11`.

## Tech stack

C11 (MSYS2 UCRT64 gcc 14.2.0), GNU make, a tiny header-only test harness (`tests/test_util.h`),
and matplotlib (shared csdiy venv) only for rendering the results figure.

## Key ideas / what I learned

- Representing a domain with a compact struct + bijective integer encoding (`card ↔ 0..51`).
- A growable array-of-pointers container with manual `malloc`/`realloc`/`free` lifecycle and
  no leaks — the course's core memory-management lesson.
- Poker hand classification as a priority cascade (straight-flush → high-card), including the
  ace-low wheel edge case and picking the best five from seven cards.
- Monte Carlo estimation: removing known cards, shuffling the remainder, and averaging outcomes
  converges to true equities.
- On a toolchain without ASan/valgrind, `gcc -fanalyzer` is a practical static substitute for
  finding use-after-free and leaks.

## Credits & license

Based on the assignments of the **Introductory C Programming Specialization** by **Duke
University** (instructors Andrew D. Hilton, Anne Bracy, Genevieve M. Lipp) on Coursera. This
repository is an independent educational reimplementation; all course materials, specifications,
and the project design belong to their original authors. Original code in this repo is released
under the [MIT License](LICENSE).
