# Setup and folders

## What is here

| Folder | Contents |
|---|---|
| `src/`, `include/` | Decompiled source and headers. A comment above a function gives its address in the game. |
| `src/families/` | Functions that occur many times in the game, written once |
| `events/` | The event system, which has to be compiled and linked as a whole |
| `config/` | List of all functions, the matches and the profile counts used for compiling |
| `patches/`, `signatures/` | Changes to PhysX 3.4.0, and library code used to recognize standard functions |
| `tools/` | The tools that compile the source and compare it with the game |
| `docs/` | How the matching works and what is known about the game |

No game files are included.

## Checking the matches

Run `./setup.sh`. It checks everything and says what is missing, but installs and downloads nothing. You need:

- your own `main` file from version 1.1.0. Write its path into `config/local.json`, which git ignores: `{"main": "/path/to/main"}`
- the complete LLVM 7.0.0 build in `toolchains/7.0.0`
- Python 3.9 or newer with capstone 5, lz4 and unicorn, in `.venv` or named by `LASD_PYTHON`

PhysX also needs clang 4.0.0 and 5.0.1 and its source in `external/PhysX-3.4`. So far everything was only run on Macs.

```
./run check 0x7e13c0     compare one function side by side
./run check              compile src/ and compare every function
./run fam                compare src/families/ with every copy
./run progress           the totals
```

`events/` has its own check: run `./run check` inside that folder.

Start with [docs/MATCHING.md](MATCHING.md) for compiler settings and source patterns, and [docs/GAME.md](GAME.md) for
the game's systems.

## License

Our own work here is dedicated to the public domain under [CC0 1.0](../LICENSE). It does not cover the game, which belongs to its
owners, or [third-party code](THIRD_PARTY.md).
