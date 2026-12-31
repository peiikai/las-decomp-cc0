# Contributing

The goal is C++ source that compiles to exactly the same machine code as Link's Awakening 1.1.0. A function either matches
completely or it is not done. Small pull requests are welcome: one matched function is a good contribution.

## Setup

1. Run `./setup.sh`. It checks everything, says what is missing and how to get it, and installs nothing by itself.
2. You need your own `main` file from version 1.1.0. Write its path into `config/local.json`, which git ignores. Never add the file, or
   anything taken from the game's files, to the repository.
3. When it says "Ready", run `./run check` once. It compiles everything and takes minutes the first time.

[docs/SETUP.md](docs/SETUP.md) has the details and explains the folders. So far everything was only run on Macs; reports from Linux are
welcome.

With Claude Code, open the folder and say that you want to contribute. [CLAUDE.md](CLAUDE.md) tells it how to go on.

## Matching a function

1. Pick an address from [config/open.csv](config/open.csv). It lists every function that is still open, easiest first:

   | Column | Meaning |
   |---|---|
   | `level` | `easy`, `medium` or `hard`: an estimate from the size and from how much of the code is new. `blocked` cannot be matched yet, because our compiler writes one instruction differently. |
   | `area` | The part of the game, roughly |
   | `alike` | How much of its code also stands in the most similar matched function, in percent |
   | `relative`, `source` | That function and its file. Start from its source. |

   Say in an issue which functions you take, so that nobody does them twice.
2. Read it with `./run asm <address>`. `./run asm --str <text>` and `./run strings_by_func <from> <to>` help to find out what it does.
3. Write the source in the fitting file in `src/`, with the address and symbol above it:

   ```cpp
   // 0x07e13c0 _ZN5event9CheckFlagERKNS_8QueryArgE
   int CheckFlag(const QueryArg& arg) { ... }
   ```

4. Compare with `./run differ <file> <address> -v`. It takes seconds. Lines that only
   differ in an address of a call or a global are fine, because this compares before linking.
5. If only the order of blocks or the saved registers differ, the source may be right and the profile counts in
   `config/profile.csv` missing. See "Profile data" in [docs/MATCHING.md](docs/MATCHING.md).
6. Finish with `./run check`, and with `./run fam` if you changed `src/families/`, a header or the counts.

If the same code occurs many times in the game, write it once in `src/families/`. See [docs/FAMILIES.md](docs/FAMILIES.md).
The documentation mentions a few search tools that are not in this repository, such as `./run tune`. You do not need them.

## What we want in a pull request

**Good:**

- New functions that `./run check` or `./run fam` confirms
- Better names, types and structures for code that already matches, as long as it still matches
- Generated-looking code (`src/families/lifted`) rewritten into readable source that still matches
- Documentation of game systems and matching patterns, with the addresses that show them
- Fixes and speed-ups for the tools

**Every pull request needs:**

- One topic. Do not mix new matches with large renames or formatting.
- The addresses it adds or changes, and the totals of `./run progress` before and after
- No lost matches. If one has to go for a good reason, name it and explain why.
- The updated lists in `config/` as the tools wrote them; run `./run open_list` last. Never add a match to them by hand.
- A sentence for every name that is more than a guess: what shows it (a string, a vtable, a caller)

**We cannot take:**

- Game files or data: binaries, assets, text dumps, long tables of bytes, or raw disassembly
- Code from leaked sources, SDKs or any other confidential material, or knowledge taken from it. If you have seen such
  material for this game, please do not work on the parts it covers.
- Code copied from other projects without a license that allows it. Name the origin and its license for everything you did not write.
- Functions that do not match, or that only do the same thing. An unfinished function belongs in an issue, not in `src/`.
- Inline assembly, byte arrays or compiler tricks that force a match instead of finding the source
- Links to game files, or questions and answers about where to get them

## Style

- Follow the file you are in: four spaces, lines up to about 130 characters, short comments in plain English.
- Mark guessed names as guesses. Names the game itself proves come first.
- Write structures with their size and comment the offsets that matter.
- Keep code plain. Reuse helpers in `include/` before you write a new one: the game used one definition too.
- When a pattern surprised you, add it to `docs/MATCHING.md` with an address as proof.

## AI tools

They are allowed; much of this repository was made with them. You are responsible for what you submit: run the checks yourself,
read the code, and say in the pull request that you used them. [AGENTS.md](AGENTS.md) has the rules for the tools themselves.

## License

By contributing you dedicate your work to the public domain under [CC0 1.0](LICENSE), and you confirm that you are allowed to.
The exceptions are in [docs/THIRD_PARTY.md](docs/THIRD_PARTY.md).
