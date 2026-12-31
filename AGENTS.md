# Instructions for AI agents

This is a byte-matching decompilation of Link's Awakening (Switch) 1.1.0. Read [docs/SETUP.md](docs/SETUP.md),
[CONTRIBUTING.md](CONTRIBUTING.md) and [docs/MATCHING.md](docs/MATCHING.md) before you change code. The rules in CONTRIBUTING.md apply to you too.

## Hard rules

- **Only a full match counts.** Never call a function matched from its diff or from reading it. `./run check` must list it in
  `config/matched.csv`, or `./run fam` in `config/family.csv`.
- **Do not write equivalent code.** Source that only does the same thing is not wanted, however good it is.
- **Never edit `config/matched.csv` or `config/family.csv` by hand.** The tools write them.
- **Never add game files,** bytes copied from them or raw disassembly. Do not send the game file or its contents to other services.
- **No forced matches:** no inline assembly, no byte arrays, no attributes that only exist to bend the output, no `__builtin_expect`.
- **No code or knowledge from leaked or confidential sources.** Do not copy from projects without a suitable license.
- **Do not invent evidence.** If a name or type is a guess, say so in a comment.
- Leave the game file and the toolchains where the user put them. Do not download anything without asking.

## Commands

| Command | Use |
|---|---|
| `./run asm <address or name>` | Annotated disassembly |
| `./run asm --refs <address>`, `./run asm --str <regex>` | Who uses an address, and which code uses a string |
| `./run differ <file> <address> -v` | One function against the game, in seconds. Use this while working. |
| `./run check [address]` | Compile `src/` and compare. Without an address it writes the match list. |
| `./run fam` | Compare `src/families/` with every copy in the game |
| `./run pgo <file>` | How many counts each function needs |
| `./run counts <file> <address> <symbol> <profiled symbol> "1000 0" ...` | Try sets of counts |
| `./run progress` | The totals |
| `./run open_list` | Rebuild `config/open.csv`, the list of open functions |

Good to know:

- The first `./run check` compiles everything and takes minutes, even with an address. Later runs reuse what did not change.
- `./run differ` compares before linking, so lines that only differ in the address of a call or a global (`bl`, `adrp`, `add`) do not count.
  Trust the number it prints and the references in its `check:` line.
- `./run counts` prints 1000000 when a set did not compile or the function is not in the object file.
- Names in the documentation such as `./run tune` or `lifter` belong to search tools that are not in this repository.

`./run check` ends with exit code 1 and a list of functions that do not match yet. That is normal. Compare the match lists before and after
your change instead: nothing may be lost.

## Working on a function

1. Take a function from `config/open.csv` (easiest first; skip `blocked`). Its `relative` is the most similar matched function: start from
   that source. Without one, look for the same callers, the same vtable or similar instructions.
2. Read the assembly for the facts: member offsets and sizes, signed or unsigned, order of loads and stores, what is inlined.
3. Get the instructions right first, then the registers, then the order of blocks.
4. Wrong block order or saved registers with otherwise equal code points to profile counts, not to the source.
5. After about ten attempts without progress, stop and write down what differs and what you tried.

### Why stop after ten attempts?

Ten is a rule of thumb, not a measured limit. It counts attempts without progress: while the number of differing words keeps falling, go on.

- Being stuck usually means that the idea is wrong, not the detail: a wrong type, a missing helper function, missing profile counts or a
  compiler setting. More variants of the same source rarely fix that.
- It is easy to go in circles with small variations and use up a contributor's limits without noticing that nothing improves.
- Thousands of other functions are open. An easier one is usually the better use of the same effort.
- Trying many small variants is a job for a program, such as `./run counts` for profile counts.

The work is not lost if you write it down, in an issue for example. Often many functions are stuck on the same thing, and one new finding then
solves a whole group.

## Before you finish

- Run `./run check` and `./run fam` completely. A header or a row of counts can break functions far away.
- Report the new addresses, the totals before and after, and anything lost. If a check did not run or did not finish, say so.
- Remove temporary files. Names starting with `zz_` are ignored by the tools and by git.
- Add what you learned to `docs/MATCHING.md`, with an address that shows it.
- Commit or open a pull request only when the user asks for it.
