# las-decomp-cc0

A byte-matching decompilation of The Legend of Zelda: Link's Awakening (Switch), version 1.1.0: C++ source that compiles to
exactly the same machine code as the game.

## Status

**63.906% of the code matches: 77,685 of 85,971 functions** (13,143,880 of 20,567,524 bytes, December 30, 2026).

| Part | Functions | Bytes | Share of the code |
|---|---:|---:|---:|
| Game code, written function by function | 3,655 | 952,024 | 4.629% |
| Game code, written once and matched against every copy | 69,011 | 9,490,804 | 46.145% |
| PhysX, built from NVIDIA's source with our patch | 4,689 | 2,553,760 | 12.416% |
| Event system (`events/`) | 330 | 147,292 | 0.716% |
| **Total** | **77,685** | **13,143,880** | **63.906%** |

About 8,300 functions are still open ([list](config/open.csv)). Most of the missing code is game logic: enemies, items and events. The rest is mainly
the player, save files, menus and parts of the engine.

- Only functions whose machine code is identical to the game's are counted. A few files also hold single functions that do not
  match yet; those are not counted.
- Many names are guesses, because the game has no names for most of its functions. Thousands of functions were matched by
  machine and still have names made from their address, mostly in `src/families/lifted`. They match, but they are not
  easy to read yet.
- This is not a source port. The source cannot be built into a working game yet.
