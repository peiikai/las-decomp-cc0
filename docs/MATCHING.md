# Getting game code to match

PhysX uses other settings, see [PHYSX.md](PHYSX.md).

## Compiler

clang 7.0.0, `-O2`, cortex-a57, with frame pointers, exceptions and libc++ 7. The full flags are in `tools/check.py`.
Versions 5.0.1 and 6.0.0 order instructions differently. 7.0.0 is the closest public release; Nintendo's own build may
still differ from it in places.

`-funwind-tables` is needed: without it, functions that cannot throw set up their frame at a different point.

Game globals need hidden visibility, which `include/prefix.h` sets for every file. Without it they are reached through the
import table and nothing matches.

### `-O2` or `-O3`? Open

Almost all matched code comes out the same at both levels. The difference shows in two places:

- Only `-O3` fits the file loader template (0x847990, 77 copies): its search loop exists twice, once per case. Clang 7 makes that
  copy ("loop unswitching") only at `-O3`. It matches completely now.
- Only `-O2` fits `event::HasPrize`, five `isKindOf` families and 0xfd38f0. All of those depend on what gets inlined, so another
  explanation is possible.

The default stays `-O2`. A source can ask for the other level with a line `// level: O3`. Note every function that fits only one.

## Profile data

The game was built with profile-guided optimisation: the compiler was told how often each branch ran in a test session.
That decides which code is moved behind the return and where registers are saved.

The evidence: `CheckPanelAddStone` differs in 42 of 45 words with `__builtin_expect` and matches exactly with a more
extreme ratio. One count per singleton also explains all eight functions that use `GameSession`.

The counts we work out go in `config/profile.csv`:

- `symbol`: the function the counts belong to. For inlined code this is the inlined function, not its caller.
- `counts`: one number per region: the function entry first, then each branch body. `./run pgo <file.cpp>` lists how many
  regions each function has.

Only ratios matter. If everything except block order or register saving matches, try counts before rewriting the source.
Do not use `__builtin_expect` for this: its ratio is fixed at 2000 to 1, and it overrides the profile.

Things the counts decide, seen many times in the function families:

- A function with an entry count and one without any row lay out rare paths differently. Try both.
- A function whose counts are all 0 never ran. It is not inlined into others if it is larger than a few instructions.
- Blocks moved behind the return are ordered by how often they run, most frequent first.
- Region order for `a && b ? x : y`: function, `x`, `b`. For `if (a && b)`: function, body, `b`.
  `std::function` copy and move: function, empty, stored inside. Its destructor: function, stored inside, on the heap.
- An early `return` and an `if` around the rest give different code, even with the same counts.
- The largest count matters too: only functions with at least about a third of it get the larger inlining limit.
  Do not add a huge count to one function; it makes the others look cold.

Things the engine code taught us:

- A count is shared by every inlined copy of a function. If two callers need different layouts, look for a template: each
  instance has its own counts (`GpuBuffer::map<T>`).
- `1000 0` and `1000 1` can give opposite layouts. Try small numbers too.
- A count of 0 or 1 on code that runs once keeps its helpers out of line.
- A loop with one round pulled out in front has an average of one round (`1000 1000`).
- Lambdas do not show up in `./run pgo`. Use a small functor struct when counts are needed.

Guess, not proven: the game used profile data collected after a first round of inlining, so one inline function can have
different counts in different callers. 0x17a930 and 0x17aa00, two destructors of one class, point that way. We give the
function a template number (`Other<1>`, `Other<2>`) where that is needed.

Things the callback list (0x15e430) taught us:

- The size of a count decides the order of blocks that never run: `1000 0` puts the rare block at 1 in 1000, `1000000 0` at 1 in
  a million. If a rare block sits too early, use larger counts for its own function; between 1000000 and 1500000 can matter.
- A rare block that keeps values on the stack instead of in saved registers is much rarer than its surroundings.
- A loop split in two by a value that never changes in it (loop unswitching) means `// level: O3`.
- `if (!p) return !q; if (!q) return false;` and `if (!p || !q) return p == q;` lead to different loops.
- `n = length; if (!text) n = 0;` after the constructor keeps a branch where `?:` becomes a `csel`.
- A call of `__clang_call_terminate` behind a throw means that the constructor is `noexcept`.
- A family only counts when what it calls is matched too: read the "dropped" notes of `./run fam`.
- Helpers of the library exist in several versions (a vector's clean-up, a signal's tree, `std::function::swap`), because every type has
  counts of its own. A caller whose callee is "not a copy of it" usually needs a second element type, not other code: copy the rows of
  the first type and change one or two (`shared_ptr` destructor `0 0` = release stays a call; `std::function` destructor `1000 1000 0`
  = the object sits inside). A helper with one caller is inlined at any count above 0: give it a second caller.
- The compiler decides the place of a block with an 80% threshold in a function without an entry count and 51% with one, so a row
  that says only `1000` can already change the order. Rare blocks stand in order of frequency, landing pads from rare to common.
- A function whose clean-up blocks are in source order had no counts in the game: it must have no row.
- `bl 0x5350` (terminate) at the end, one per `noexcept` region: counting them shows how the source groups its destructors.
- Thread-local variables: the game's linker replaced the four access instructions by the plain offset. `tools/elf.py` does the same.

### Finding counts

`./run counts` does the searching. In this order:

1. Set the counts you can read off the block order. Blocks behind the return ran rarely.
2. For library code such as a hash map, work the counts out: simulate the real use and count the branches.
3. `--climb --blind` improves one function at a time and ignores register numbers, which hide everything else at first.
4. `--wander` changes several counts at random. For the last few lines.

Early exits often come in steps: each takes none, half or all of the runs that are left (`1000 0 500 250 0`).

If a load sits above a branch in our code and in both branches in the game, the two loads had different types. Check the pointer
types of the calls that use the value (`add` in `families/component/add.cpp`: `destroy(Object*)`, `appendChild(..., Node*)`).

A type name used twice for different things shares its counts, and one of them will be wrong. Search `config/profile.csv` before
naming a type.

## Link-time optimisation

The whole game was compiled as one unit at link time (full LTO, linked as an executable). A source with this line near the
top is built that way:

```cpp
// build: lto
// build: lto types.cpp      the same, linked together with another file from the same folder
```

What it changes, with the plain source `sharedFrom<T>(const weak_ptr<Object>&)` as the example (0x21470, 193 copies;
0x31f70, 448 copies):

- Functions become internal, so the compiler may change how they are called. Here the two fields of the weak_ptr arrive in
  registers instead of a reference to it.
- A returned class goes to the address in x0, not x8. 0x296f0 and 0xfa99f0 do this too. So a free function that returns a
  class needs no explicit `out` parameter; write it normally and use this mode. The older sources with `out` still match,
  but the parameter was not in the original.
- Results nobody uses are dropped.
- Functions defined in another file are inlined late, after the calls around them. The type objects of the base classes
  show it: `isA()` is first inlined through all levels, and only then the getters (0x17df30, 0x17a260, 0x370d0). They match
  only when the getters are in another file, `src/families/lib/types.cpp`.

Mark functions the test file must keep with `__attribute__((used))`. They keep the normal calling convention, so do not use
it on a function whose changed arguments you want to match. Unused functions and classes disappear.

This mode keeps all 36 event functions that match without it, and does not fix the 7 open ones.

## Patterns

**`cmp w0, #0; b.le` instead of `cmp w0, #1; b.lt`.** The body comes after the exit in the compiler's own block order:

```cpp
    if (count > 0) goto take;
done:
    finishImmediately(out);
    return;
take:
    addBombs(-count);
    goto done;
```

**Class returned through x0.** A sign of link-time optimisation, see above.

**A loaded pointer used after a call.** Read it into a variable before the call if the game does; the compiler will not
move the load over the call.

**Temporaries above the caller's variables on the stack.** They come from an inlined function: its variables get the higher
addresses.

**A lambda that copies what it could move.** It captures a `const` reference parameter by value, which makes the member
const. With a by-value parameter it moves.

**Fields copied one at a time, `ldr`, `str`, `ldr`, `str`.** The class has a copy constructor written by hand. The
compiler's own constructor copies neighbouring simple fields together with `ldp`/`stp` (0x16c8a0).

**A lone `bl _Unwind_Resume` at the end.** A local object has a destructor, even an empty one. `evfl::ParamAccessor` is
the usual cause.

**Lazy creation.** Use `Singleton<T>::instance()` from `include/util/Singleton.h`, plus a line in `config/profile.csv`.

**Small blocks moved to the end.** The function that contains them never ran: give it a line of zeros in `config/profile.csv`. The same
line keeps such a function separate where the compiler would otherwise inline it.

**Vector growth as separate functions.** Give `__push_back_slow_path`, the `__split_buffer` constructor and destructor and
`__swap_out_circular_buffer` a count of 0. They then all match together.

**No tail call and `bl` to 0x5350 at the end.** The function is `noexcept`.

**`and w8, w8, w9; cmp w8, #0` for a bit array.** The bit and the result are `unsigned char` variables.

**A line in `config/profile.csv` does nothing.** The name is misspelled or the number of counters is wrong; neither gives an error.
`./run pgo <file>` prints the names and the number of counters.

## What the checker proves

- Every instruction is identical, apart from addresses filled in at link time.
- Each of those addresses is consistent: one symbol always means one address in the game.
- Constants, strings and imported function names are the same.

It does not prove a name. A function that is called only once and has no annotation of its own could be named wrongly.

**Copying a struct.** `*a = b` copies in blocks of 8 or 16 bytes. Four separate 4-byte copies mean the members were
assigned one by one. A copy that goes through a constructor (`new (p) T(v)`) can also change which null checks survive.

**All loads before the first store.** The source read the members into locals first.

## More engine lessons

- **Constructors from another file.** With `// build: lto Other.cpp`, a constructor defined in `Other.cpp` is still inlined, but
  the first compiler phase does not know that it cannot throw. This changes the order of the stores around it. It solved the
  passes that hold a `TextureView` (`Texture.cpp`) and the SSAO constructor (`Blur.cpp`). Try it when only the order of a few
  stores differs.
- **`operator delete` for placement new.** A cleanup that calls a small function and then `_Unwind_Resume` comes from
  `new (Tag{}) T` with its own `operator delete`. It must be defined in another file.
- `mArray()` in the member list clears the whole array first when the element type has an implicit constructor. A constructor
  written by hand (`T() {}`) is not cleared first.
- Values set in the body of a constructor keep the order they are written in, so their order can show there.
- `x -> float` conversions: `float(c.r) * f` gives `ucvtf`, `c.r * f` gives `scvtf`.

### From the textures, lights and screen shaders
- **The counts of `unique_ptr<Graphics>::reset` are `2 0`.** With that value a function that has a profile row moves the creation
  of `Graphics` behind the return, one without a row keeps it in place. So `cbnz x0` to a far block means "give it a row", and
  `cbz x0` around an inline `blr` means "no row".
- A row with the wrong number of regions is ignored as a whole. Look for "has N regions, not M" in the check output.
- **Helpers in another file.** A helper that returns a class by value and is inlined only at link time removes the tail call at the
  end of its callers and changes registers and store order. This solved the shader `initialize` functions (`ScreenShader.cpp`).
- `bl 0x5350` at the end: three mean the caller is noexcept, one means only the deleter's pad.
- One more `_Unwind_Resume` pad in a constructor: an earlier array member whose elements have an empty destructor written by hand.
- Loop peeling shows the true number of elements: `Tonemap::initialize` needs `1 5`, five shaders.
- `!(x > 0)` gives `b.le`, `x <= 0` gives `b.ls`. A ratio above 99% turns a select into a branch.
- Copy values into locals first when only the order of loads and stores differs.
- A member without a start value shows in the constructor: slot +0x1c of depth of field shader 3 is never set to -1.
- Growth of a vector of `unique_ptr` with a function as deleter: slow path `1000`, `__recommend` `1000 0 5`, `allocate` `1000 0`,
  split buffer `1000 960`, `__construct_backward` `1000 500`, `__destruct_at_end` `1000 400`.

### `-O3` tried on the engine
With every engine source on -O3, no open function starts to match and three matching ones stop:

| Address | Function | -O2 | -O3 |
|---|---|---|---|
| 0xff18c0 | Heap::alloc(size, name, line) | match | 54 words differ |
| 0xff1940 | Heap::alloc(size, alignment, name, line) | match | 53 words differ |
| 0xffbd20 | LightSetBlock::update | match | 341 words differ |

I did not try other counts for these three at -O3. The two Heap ones may only show the higher inline limit, since
`Heap::track` is not matched itself. The rest of the engine matches with both. Outside the engine, `HasPrize` 0x7e3260 matches
only at -O2, and 0x811700 and 0x8146e0 are closer at -O2.

## Stand-ins and other lessons from the item creators and start-up functions
- **A stand-in for a function that is not written yet** needs care under link-time optimisation. Give it a `noinline` body in the same
  file that calls an opaque external function (`prepare();`) before it reads its arguments; otherwise the arguments are passed as
  values. If it fills a result, let it write the fields itself, or the caller loads them again.
- `__attribute__((noescape))` on a parameter tells the caller that the address is not kept (the name parameter in `items.cpp`).
- Two uses of the same `std::function` type share their counts. Give them separate argument types (`Arg<1300>`, `Arg<1301>`) and keep
  those numbers unique across files. The same goes for class names.
- Start-up functions (`_GLOBAL__sub_I_*`) may use private `_ZL` variables at another address in each copy; `tools/fam.py` allows that.
- **A `final` class** knows where its virtual base is: the constructor then uses fixed offsets instead of reading the table
  (`ArrayStream` in `families/lib/format.cpp`).
- `include/libc/locale.h` holds the declarations that let libc++'s stream headers compile.
- **Copies of one pointer laid out in two ways** mean two types. In `Factory::create` the alive check takes a pointer to a base class
  between `Object` and the made class, so its conversion and destructor have counts of their own. That one change matched two variants
  that no counts could reach. Before searching counts, ask whether each copy, conversion and destructor really is the same function.
- `weak_ptr<Object>::lock` is `1000 999 999`: a few locks failed. With no failures at all the "already gone" path lands behind the release.
- Event code that never ran needs a row of zeros for the function itself; then only the small helpers are left to settle.
- In the copy constructor of `std::function`, "stored elsewhere" is rare but not zero (`1000 0 999`).
- `clang -mllvm -print-bfi` prints block frequencies, so the order of rare blocks can be worked out instead of searched.
- A range check compiles to `cmp #4, b.hs` only when written as `if (!(i >= 0 && i < 4))`.
- **Creators with everything inlined** (`families/actor/creators.cpp`): when one count row cannot serve two functions, look for two types.
  `ownerOf` holds its owner as `weak_ptr<Placed>`, so its `lock()` is not the one in `lockAs`.
- The class table is stored before the call of the base constructor when an argument of that call uses `this`.
- A returned class goes to `x0` only if the function is internal: leave out `__attribute__((used))` and call it twice.
- Destructors the compiler writes itself have no run count, so nothing inlined into them is scaled. Write the destructor out and give it a row.
- `weak_ptr<Object>::expired` is `1000000 0`: while objects are made it ran far more often than anything else, always true.
- `./run ctor <address>` runs the constructor inside a creator and lists every member it sets, without the known `Enemy` part. That list is
  the class: sizes, start values, tables and trait flags. `./run ctor --all` gives one line for each open creator.

## Creators: from a listing to a class

About 150 functions create one kind of object and contain the whole constructor of its class. `./run gen_creators` writes the
classes from what the constructor stores (`tools/ctor.py`), with these rules. They hold for any large constructor:

- **Know the parts.** A run of stores is usually an embedded class. Using the real class instead of loose members took one enemy
  from 863 differing words to 104. `include/actor/Creator.h` has the step machine (`StepsPart<N>`; N is the distance between its two
  tables, less 0x48, divided by 0x30), `Turn` and `ListPart`.
- **Tables stored late** mean a base class: the part of the base is built first, so its members come before the table.
- **Flags set early** (before the members) belong to a class in between: `EnemyWith<Kinds, Traits>`.
- **One caller only.** The enemy base constructor is inlined only while it has a single caller, so each enemy has its own file.
- **Groups of zeros.** A `shared_ptr`, a `vector` and an array store their zeros in a different order than single members.
  `STYLE` in the generator holds the grouping of each class.
- **Overlapping zero stores** are an array whose length is not a multiple of 8.
- **The order of assignments in a small constructor shows.** `Blink` in `EnemyStates.h` sets its last member first; both the shared
  constructor and the inlined ones need that.
- **Counts:** `1000 1 10 1 20 20` for `create` fits most creators, `700 300 100 0 0 25` the others. If two uses of one type need
  different counts, they are two types.
- **Names are shared.** Rows in `config/profile.csv` go by symbol. Two classes with the same name in different files take each
  other's counts (`Owner` did), so check with `grep` before naming a class.
- A member stored later than all others, next to the flags, was set in the constructor's body (`LAST` in `gen_creators.py`; a `Turn` is
  switched on there). If the vtable is stored late as well, a class in between ends before that member (`MIDDLE`).
- `tools/search/`: `climb.py` (counts), `tune.py` (grouping of zeros), `late.py` (members set in the body) and `hand.py` (text variants) search these.

## When only registers or the place of a constant differ

- A large constant that the game loads *before* a branch and we load after it (or the reverse) is decided by "constant hoisting": the
  compiler moves it up when the frequencies of the blocks that use it add up to that of the block above. That comes down to rounding,
  so try many count ratios for the loop below (`1000 18000`, `1000 80000` hit, `1000 28000` missed) before changing the code.
- To see it: `llvm-dis build/obj/src/.../x.elf.0.5.precodegen.bc`, then `llc -O2 -print-after=consthoist -filter-print-funcs=<symbol>`.
- Forms of the code that were tried with the wrong counts prove nothing. After a better set of counts, run the same list of forms again.
- One swapped pair of registers with everything else equal is usually a difference in the source: whether a small helper reads its
  members into locals first (`const char* p = s.data(); size_t n = s.size();`) changed it here.

## Which pass did it

Ask the compiler instead of guessing at forms of the source. For a source with `build: lto` the linker can print the code after every pass:

```
toolchains/7.0.0/bin/ld.lld -m aarch64elf -pie --unresolved-symbols=ignore-all --lto-O2 -mllvm -print-after-all \
  -mllvm -filter-print-funcs=<symbol> -o x.elf build/obj/src/.../x.bc 2> passes.txt
```

Look for the first pass after which the instruction in question changes. Examples:
- Names compared one after the other (0x16d010, 0x16c270): in the game a test of the length survives that GVN removes in ours, because our
  length tests are already one `switch` at that point. The lengths must have become known, or the tests been merged, later in the game. Open.
- `ObjectList::add` (0x320a0, 0xfae3a0, 0x66d00, 0xb8120): the pass that pairs loads joins the pointer and its count, in the game it could not
  prove that the key's stack slot is a different object. 16 forms of the call and the lambda give the same pair. Open.

## More lessons (engine, text library, enemy set-up)

- Arguments set one by one right before a call, after all loads: the call sits in a part that must not throw. Wrap it in a `noexcept`
  lambda (`guard` in `ScreenQuad.h`).
- Two equal `throw` calls that are not merged: one is inside such a part, the other is not.
- A clamp with a branch instead of `fmin`: `if (v < low) v = low; else if (v > high) v = high;` with small counts for both.
- What is "hot" is decided per source, so many counts in one source change each other. Split a source when a match breaks because of new neighbours.
- A register is kept over a call only if the path is not colder than 5/16384 of the entry: `1000000 0` and `1000 0` are not the same count.
- Filling a class from a reference gives load, store, load, store; building it through a returned object gives a pair (`ldp`).
- Class arguments passed by value never share their stack slot; temporaries bound to a `const&` do.
- Exception table: pads with action 1 ending in `__clang_call_terminate` mean the function itself is `noexcept`. Two copies with equal code can
  differ only in this.
- Two equal blocks in the wrong order need slightly different counts: `10000 9999 100` instead of `1000 1000 0`.
- A row that "fits" is not proven until several users share it. If two users of a template need different rows, take one of them from another
  instance (`Linked<1>` and `Linked<2>` in linked.cpp).


## Order of stores in a constructor

- **Zeroed fields next to a class with a table (0x23d700).** Fields that are cleared as one object keep their own `memset`; separate `long`s are joined
  later and end up behind the next object. When the game clears a group before the list that follows it, make the group one object
  (`std::shared_ptr`, `long m[4] = {}`; `STYLE` in gen_creators). `llvm-dis` on `<name>.elf.0.5.precodegen.bc` shows it: memsets made inside
  an object carry an attribute (`#3`), joined ones do not.
- **A flag that should not join the clear before it (0x87e90).** Something has to read memory in between. Here the traits: one bit is set before
  the flag is cleared and one after (`FLAGS_SPLIT`).
- **Traits read before the class's table is stored, written after the members (0x345c0).** A base class sets both bits and the class sets one of
  them again: the first calculation stays, only the last write stays (third form of `MIDDLE`).
- When a score does not change, still look at the difference: the same number of words can be other words, and they show the next step.
- **A single clear that runs over the end of a part (0x511dc0):** the fields behind the part are zeroed as well. gen_creators keeps that remainder now.
- **Everything right except which register holds a value:** the structure is done, search the counts (`build/t/rnd.py`). For 0x5782f0 it was "the name is
  already taken": 250 of 1000 instead of 1. Before the structure is right the same search finds nothing.
- **More forms seen in the creators:** traits that are read early, masked and written last (`and` with a mask, then `or`): the class clears bits its base
  class set and sets others (0x9a3590). `-1.0f, 0, -1` in a row is one small timer object whose constructor sets the id first (0x231030, 0x71ec80). Two
  floats and a flag stored with an unaligned `str x` are one object as well (0x7ac140). A member that is cleared as a whole and then partly
  stored again is a class without a constructor of its own, initialised with `m()` (0x3a8d70).
- **Two parts of one class share a table.** When the game keeps the address of a table in a register and stores it twice, both parts are the same class;
  two look-alike classes of ours give two addresses. Found with `StepsPart<5>`, whose names are the `StepNames` of every enemy (0x5b1820, 0x7885c0, 0x794da0).
- A constant that is read again for each copy is copied as a whole struct (`Quaternion m = ConstantIdentity`). Copied field by field the compiler
  reads it once, because a new object cannot overlap the constant.
- A small number stored with `strh` is a `short`; two neighbouring bytes that happen to be stored together are rare (none seen below 256).

## Destructors

`tools/gen_dtors.py` reads a destructor back into a class. Two things that would otherwise need a search can be read from the code:

- **Is a pointer usually set?** `cbz` over the release that follows: usually set. `cbnz` to a release placed behind the return: rarely set.
- **Which pointer is set more often?** The code that destroys the object behind a pointer is placed in order of how often it runs. When these
  blocks are in the order of the releases all pointers are alike; a block that comes earlier than its turn belongs to a pointer that was set more often.
  The generator uses `Set<Level>` as the pointed-to type, with one row per level in `config/profile.csv`.
- An object at `+0x20` (or `+0x18`) in a function that ends in `~__shared_weak_count` is one made with `std::make_shared`; `+0x20` means it is
  aligned to 16 bytes.

Small numbers are loaded with `orr` (1, 2, 3, 4, 6, 7, 8 and other bit patterns), others with `movz`; both are the same source.
- A `std::function` that dies: `1000 999 0` or `1000 900 90` often fits. When both ways out are moved behind the return and the second one is the very last block, the object was usually stored outside
  (about 40%) and almost never inside the other way (one in a million): counts `1000000 400000 1`.
- Members that share a table are one class (the table's address then stays in a register); equal steps at equal distances are an array, destroyed from the end.
- A destructor with an empty body does not store its table again. When the game does, the body held something that disappeared (an inline call to an empty function).

## The NintendoWare libraries (0x1108000 - 0x11b0000)
atk, font, g3d, gfx, ui2d and vfx were not built like the game: clang 7.0.0, `-O3 -fno-exceptions`, no profile, default visibility.
Put `// level: O3 no-exceptions` near the top of the source and include `sdk/base.h`. `./run sdk <file part>` compiles one file and shows the
differences, `./run brief <address>` prints a short listing. The evidence and what the public compiler cannot reproduce are in the sdk REPORT.md.

## Switches
What the compiler does to a `switch` before it becomes a jump table, and how to undo it:

- **The range test** in front (`sub; cmp; b.hi`) belongs to the switch. `switch (x - 5) { case 0: ...` and `switch (x) { case 5: ...` give the same code.
- **The most likely case is tested first** (`cmp w8, #5; b.ne table`) when the counts give it more than two thirds. It is still a case of the source; the table then has the default at its place.
- **Values that do the same as the default must not be listed as cases.** With them the switch looks dense and becomes a table of values instead of a jump table.
- **Work between the range test and the jump** was written *before* the switch; it was moved down because only the cases use it.
- **`&member` chosen by the cases and one common end** (`x8 = &a; goto end; ... end: *x8 = -*x8`): each case did the whole thing (`a = -a; break;`), the compiler merged the equal ends.
- **Return values:** the case whose value is loaded before the jump is the first one in the source. The others follow in the order of their blocks.
- `(1987 >> (x - 1)) & 1` is a small switch with only true and false as results.
- In the profile every `case`, the `default` and every label that is jumped to has a count of its own; `case 1: case 2:` are two.

## Other rules the lifter uses
- `LOCAL` in lifted sources stands for a local object with a destructor that leaves no code. It keeps the last call from becoming a jump. The real source has one; which is not known.
- In a function that may not throw (`noexcept`), clean-up blocks that end in `terminate` belong to calls that are not known to be safe; calls without one are declared `noexcept`.
- `br x4` at the end tells how many arguments are passed on: the target goes into the first register that holds none.
- `return T(...)` as the last call hands on `x8`. Nothing is written to a local `T` in that case.
- Loop counters are integers in the source even where the code counts addresses or counts down. Write `for (int i = 0; i < n; ++i)` and `a[i]`.
- `x = p->next` once in front of a loop and once at its end is one read at the top of the loop.
- A pair `x`, `y = x + 8` that is carried along everywhere is one variable.
- A `bool` argument is only ever tested with `tst w1, #1`; as an integer argument the two values of a `?:` change places.

## Weak pointers, living objects and active objects (found through the lifter)

About 2,300 open functions test byte 0x43 of an object against 0x40. The source is always this:

```cpp
auto p = weak.lock();
if (isAlive(p)) p->doSomething();      // bool isAlive(std::shared_ptr<Object> p) { return p && !(p->mFlags & cDead); }
```

- `isAlive` takes the pointer *by value*: the copy is counted up and down again around the test. It must be a function of its own. The same test written in place is
  opened too early, and the compiler then splits the ways (`tbnz w23, #6` in two places, no `cset`).
- After `lock()` the *object* is null when no owner is left (`p = owner ? object : nullptr`), and there is one test after that. Written as `if (owner) { ... if (isAlive) }`
  the second test in the clean-up block is `cbnz w23`; the original has `tbnz w23, #0`. The way without an object is made by the compiler.
- Counts for the lifted stand-in: `_Z7isAliveNSt3__110shared_ptrI5ThingEE,1000 1000`.
- Link-time optimisation makes no difference for lifted functions (101 functions tried both ways), so they are built without it.

About 820 open functions test `(flags & 0x40000017) == 0x17`:

```cpp
bool was = isActive(p);
p->mFlags |= 1;                        // or &= ~1, |= 2 ...
if (was != isActive(p)) p->v10();      // the object is told
```

Here too `isActive` has to be a function: only then the first test is worked out before the flags are stored. The lifter writes both forms (`alive`, `locks`, `active` in `tools/lift.py`).

A virtual table that is read once and used in both branches of an `if` is simply two virtual calls.

## Searching for the counts (`./run tune`)

Most misses of the lifter were not wrong code but unknown profile counts. `./run tune` writes the lifted function in several styles and looks for the counts one branch at a time.
- A counter belongs to: the function, every `if` and loop (parents first), every `? :`, the right side of `&&` and `||`, a `switch` (one, one per case, the default) and **every label**.
- The score is how well the instruction sequences line up, not how many words differ: one moved block changes every word after it.
- `./run results` finds out for the whole program which functions give something back. A value left in x0 is not a result if no caller reads it.

What the near misses showed:
- **Counts belong together per file.** clang calls a block cold in relation to all counts of the file. A function with very high counts can break a neighbour. `config/lift_apart.txt` lists the
  functions that need a file of their own.
- **isAlive** fits everywhere with counts `1000 990`. Where the object is mostly missing, the copy constructor of its `shared_ptr` was rarely entered: type `Rare`, style `few`.
- **A call that ends the program when it throws** (landing pad with `__clang_call_terminate`): either the whole function is `noexcept` (all calls that can throw have the pad), or the call sits in a
  small `noexcept` function that was inlined. Then the other calls have no pad. Style `mixed`.
- **bool**: a value that is only used as `& 1` is a `bool`, also through copies, and so is the result of the function.
- **Flags**: the game writes `if (c) f |= K; else f &= ~K;`.
- **Pointers compared with `<`**: no cast on the left side. The right side takes the type of the left.
- **Clean-up**: the guarded object begins right before its first guarded call. Objects that are only used after an early `return` are declared after it, or the last call cannot become a jump.
- **Small values whose address is taken** (4 bytes or less) are plain variables, not structs with one field: the slot is another one.
- **Steps of a loop** (`x += 1`) may stand at its end, after the last call. Styles `tail` and `back`.
- **Two bytes given back together** are built in place: `new ((void*)&v) Two(call())`.
- A pointer to a value in the system library: `nn::util::FloatPi` is a variable in a namespace, not a member of a class. The symbol looks the same for both.
- From `late`: the lower stack slot belongs to the branch written last; landing pads come rarest first; `return a && b->f()` and `if (a) return b->f(); return false;` clean up differently;
  `tbnz` on a value kept over a call is a bit field, `cbnz` a `bool`. A function without an entry count moves blocks out at 20%, with one at 50%.

### What the near misses taught (2026-12-29)

- **Compared pointers:** a cast on one side is a bitcast and makes LLVM swap the operands of `cmp`. Give both the same type, or cast the
  right side to the type of the left.
- **bool parameters:** `p & 1` on a 32-bit parameter means the parameter is `bool`; members it is compared with or stored to are `bool`
  too (style `yes`). `if (x) x = x->answer(); return x & 1` is a separate `bool` variable that is 0 without `x`.
- **Widths:** a number handed on with 64 bits came in with 64 bits (style `wide`); a call result handed on unchanged is style `raw`.
- **Library calls without landing pads:** `nn::` functions, `mutex::unlock`, `recursive_mutex::unlock` and `notify_*` are `noexcept`.
- **Two result registers:** x0 and x1 together are one struct of 12 or 16 bytes (`Pair`).
- **`mov v8.16b, v0.16b`** also saves a plain float argument; call sites and uses decide whether it is a vector.
- **Products of rotations** evaluate the vector before the rotation (`vRotate(v, q)`); table lookups must stay lookups (`vLook`), because
  a free shuffle lets the compiler choose another instruction.
- **Cold blocks** are judged against the whole file: a function next to one with very high counts can change. `config/lift_apart.txt`
  lists functions that get a file of their own.
- **Struct by value:** a missing landing pad together with a larger stack frame means a struct is passed by value (game worker).
- **Profile rows** with the wrong number of regions are ignored without an error. A last branch the wrong way round can need a count just
  over half, such as 501 of 1000 (game worker).
- **Matrix of a transform:** `matrices[index] = make(scale, rotation, position)` reads index, scale, the matrix table, position, rotation in
  that order. `vPlaces` in `include/lib/vec.h` keeps that order; with it 0xadd270 matches straight from the lifter.

### Debug info changes the code (`// flags: -g`)

- The game was very likely compiled with `-g`. Debug instructions stand between loads and use their registers, so clang 7 does not join
  `ldr; ldr` to `ldp`, and the A57 pass that balances fmul registers ends its chains there. Found by the api worker.
- Solved with it, from sources that already existed: 0x320a0 (104 copies), 0xb8120, 0x66d00, 0xfae3a0, 0xffce30, 0xc89d0, 0x19f1c0.
- 7,661 functions that matched without it still match with it, three are lost (0xfd5880, 0xfd59d0, 0xfd5b20 in item_values.cpp; cause open).
  So it is set per file; everything `lift.py` writes has it.
- `-mimplicit-float` is wrong for the game: of 581 functions 5 were lost, 1 won (0x13797a0, a library function).

### Ranges, switches and calls (2026-12-29)

- `sub; cmp #N; b.hi` comes from `p == 3 || p == 4` or `p >= a && p <= b`; written as `(unsigned char)(p - 3) <= 1` LLVM changes it.
- A range check followed by a test of bits (`and #0x3f; cmp #2`) is a `switch` that returns values. Several tests of one value, one of them
  a range, are a `switch` with several targets. `lift.py` works these out by trying every value (`sets()`).
- `x - 1 < 3` with a byte `x` is a signed comparison in C++; the game's is unsigned (`3u`).
- `member.virtualCall()` on an object inside another one is resolved by clang; the game looks the function up, so the call goes through a
  reference (`itself(member).v6()`).

### Arguments, statics and visible symbols in drafts (2026-12-29)

- **A register that is written and never read before a call is an argument** the called function ignores, or an argument of a virtual call.
  Compilers leave no dead writes. `draft.py` had this rule, but tracked floats as `v0` and looked for `s0`: 1,532 open functions lost a float.
- **Local statics:** clang takes `the guard is not set` for almost never true, so the initialisation goes to the end of the function and
  registers are saved only there. A guard written by hand needs `unset(g)` (`__builtin_expect`). 1,346 open functions have one; 21 of the
  90 best drafts matched with this line alone, none before. This is the one place for `__builtin_expect`.
- **`adrp x19; ldr x19, [x19]`** (the same register) is the address of a symbol visible to other modules, taken from the global offset
  table (0x1c93d10-0x1c96e38, 1,502 entries that point into the program). Drafts and lifted code name it `slot_<entry>`. A normal pointer
  variable is loaded as `adrp x8; ldr x19, [x8]`.
- **`add x1, x20, #1, lsl #12` adds 4096.** `draft.py` dropped the shift in additions and subtractions (comparisons were right), so 122 open
  functions had a wrong offset or, with `sub sp`, a wrong frame size. `decode()` now turns the pair into the plain number for everything after it.

### Counts, decimals, bytes and call order in lifted code (2026-12-29)

- **A count is not a pointer.** `if (--m40 == 0)` on a member of type `void*` lets clang assume that a pointer minus one is not null, and the
  branch disappears. `counters()` marks a member as a number if it is changed by a constant that is not a multiple of 8 and written back.
- **`!(a > b)` is not `a <= b` for decimals** (not a number). `decimals()` marks these comparisons, also inside `&&` and in helper variables.
- **`x0 = p0`** in a draft is the parameter itself; if only its low byte is used, the parameter is `unsigned char` (`and; cmp #3`, not `tst #0xfc`).
- **A call through a global function pointer:** clang loads the pointer first, then the arguments. If the game loads an argument first, that
  argument was a local variable.

### What a constructor and a setter look like (2026-12-29)

- **Function objects (`std::function` made in the frame):** the pointer to the table is stored first, then the captured values in the order of
  the members, then the pointer to the object itself. The machine code shows another order. `tables()` in `lift.py`; opt out with the style `late`.
  In 545 open functions such an object dies in place; the block order comes from counts (`1000 900 90`: in place rare, elsewhere rarer).
- **`p->owner->flag = b & 1`:** if the game loads `owner` before it works out the value, the object was a local (or a reference) first:
  `auto* o = p->owner; o->flag = b & 1;`. Rule in `fold()`; opt out with the style `ahead`.
- **`tools/search/handtry.py ADDRESS ['c=1000 900 90'] 'old=>new' ... [-d]`** tries edits of a lifted function and prints how many words differ.
- `tools/angles.py` puts `vFromAngles`, `vAroundAxis` and `vSinCos` in the place of inlined sines and cosines; 10 of the 213 functions
  matched at once, the others miss for other reasons too.
- **`mov x8, x0` before a call** and x8 not read again: x0 is the address where a result goes (a function that returns an object by value and hands
  the address on), and x8 is that address for the called function. `draft.py` now passes it on (`put<N>(x0, ...)` in lifted code).
- **The NintendoWare libraries (0x1108000-0x11b0000) were built with `-g` as well.** Every file in `src/sdk` has `// flags: -g`. It fixed 27 functions
  without a source change; sources bent into shape without it had to go back to their natural form. `-mimplicit-float` is wrong there (breaks 46).
- With `-g` in these libraries: a local declared in the loop body gives all `continue`s one common end; the order of declarations before a loop
  decides registers (try all orders by script).
- **A flag read by a clean-up** (`1` after `operator new`, `0` after the constructor) is the compiler's own for `new T(...)` in a longer expression.
  Lifted code keeps it as `HIDDEN bool` (`nodebug`): with `-g` a named variable is set one place too early.
- When a rewrite is a few instructions out of order, build it with and without `-g` and with and without counts (`tools/search/ir.py` for the IR).
- **A function address followed by a zero word 8 bytes on** is a pointer to a member function (16 bytes: function, adjustment). Two zero words stored
  from the back (`+8` first) are an empty one. Tables of states are filled as `enter, update, leave` plus a name: `Method` in lifted code
  (`Lift.members()`; opt-out style `loose`). Stores of zero come out late and in another order than in the source; keep the source order of the table.
- **The order of loads.** `B - A` where the game loads A first: A was a local variable before. The lifter keeps a loaded value as a local when folding it
  would load it behind something it stood in front of (`Lift.first`, `kept`; opt-out style `swap`).
- A global that is tested as a byte but written as 8 bytes is 8-aligned (`ldrb w8, [x19, :lo12:]` and `str x8, [x19, :lo12:]` with one `adrp`).
  Never put `aligned(8)` on a vector: that lowers its alignment from 16 and costs an extra `add`.

## Counts of a family by reading

- Write all counts of a family on one scale of 1,000,000. Two marks are fixed: destroying an object is about 1,000 to 2,000, the guard of a static about 1. A block behind a mark is rarer than it.
- Siblings need no wide search: compare the game's copies with each other, see which blocks moved, move their counts (20 enemy steps were solved from the first one).
- Only landing pads differ (4 words): one count is wrong, that of the rare path whose pad is out of place.
- A rare block taken in more than about a fifth of the cases goes into the hot path, and the length changes.
- Check in the real file: very different scales between rows change what is inlined.
- An `int` flag gives `cbz`, a `bool` gives `tbz #0`.

## More creators

- `bl 0x5350` at the end of the clean-up: the function is `noexcept`; `bl 0x1431250` there: it is not. `tools/search/lsda.py` shows from the exception table which calls can throw.
- The clean-up keeps a value in a register while the normal path loads it again: the called function only reads its argument, and the real one must be linked in (`// build: lto`).
- A register saved on the stack inside a cold block: the block is extremely rare (one row needed 100000000 to 0).
- A row for the function itself matters even with only one number in it. A helper in another file of the unit is simplified before it is inlined.

## Creators with a few words left

- A table store one place too early or late: there is one instruction more or less before the next call. Often two 4-byte zero stores that are joined later: three zero
  floats instead of `long` + `int` solved 0x52af90 and 0x6fc9d0.
- Two registers swapped through a whole function come from block frequencies: the early-return count of `create` (`1000 200 10 1 20 20` instead of `1000 1 10 ...`).

## Counts of set-up and waiting functions by reading

- The blocks behind the `ret` lie from frequent to rare; landing pads the rarest first, and a pad's frequency is the sum over the calls that lead to it.
- A function with one region also needs a row `=1000`. An empty destructor of a small by-value struct leaves a landing pad that does nothing.
- Good start values for `After::end`: `end` 1000000 999400 420000; `~shared_ptr<Ending>` 1000 400; `~function` 10000 9980 1; slow path of an instance 1000000000 100.
- Guard weights are fixed: thread_local 1/1024, local static 1/1048576.
- Tools: `tools/search/cd.py` (search for counts from known values), `ex.py` (quick compare of one source; no call targets or strings), `twins.py` (open functions equal
  to one of ours).

## insertPart with its constructor inside

- Copy the rows of the most similar class, then change mainly the row of `insertedPart`. Rare blocks stand in falling order of their counts and a release runs 1/1000 as
  often as the code around it, so each misplaced block shows which count is wrong.
- `weak_ptr<const T>`/`shared_ptr<const T>` gives a class its own row for a library pointer. Only a device for the counts, not seen in the game.
- A constructor that only reads its argument must be a strong symbol with its body in the same source; then the caller keeps the argument in a register.

## Creators, part two

- The fourth count of `create` (not alive after make) is often 200 or 300, not 0 or 1.
- Three class levels: the lowest sets the flags, the middle one has the later members, the top one adds only its table.
- A "pointer member" into the object's own table is a second base class; the distance between the two tables gives the number of virtual functions.
- Two equal places for a spill: an own row for `__enable_weak_this` decides. `#define World EnemyWorld` gives a file its own counts for the `shared_ptr<World>` copy.

## Clean-ups and loops

- The game has two equal landing pads, ours one merged pad and is 8 bytes short: an inlined function that could throw stood there, even if nothing of it is left. A checked
  `array.at(i)` solved it.
- `ld.lld --lto-O2 -mllvm -print-after-all -mllvm -filter-print-funcs=SYMBOL` on the `.bc` prints every compiler pass for one function.
- A rare block stays in a loop only if it runs at least 1/5 as often as the function, so some loop counts can be calculated.
- A by-value argument gets its own stack slot, unless the call stands in an inlined helper.
- `RECIPE=1 K=12 ./run search/cd FILE N 0xADDRESS SECONDS` searches for counts from known values. FILE: a small source of its own in which every class and function has the
  number N in its name (it is copied K times with other numbers). It writes `zz_vs*.cpp` next to FILE; all checks pass over `zz_` files.
- (round 12) `createOnly` needs a row of its own (`1000`): it changes how the cold blocks are placed (solved 0x923d70 and 0x59c2c0).
- (late, batch 5) Two releases of `std::function` that want different counts: the functions take different arguments, so each gets its own tag type and row. A function that the
  game kept but that has one caller is inlined in our merged build; a second use in the source keeps it. The order of the stack slots tells what was made inside a wrapper.
- (game, batch 4) The second count of `unique_ptr<T>::reset` means "there was an old object" and decides the registers where a singleton is made. `b.mi` kept instead of `fcsel`
  needs a count above 99 %. A `std::function` passed by value gets its own stack slot, by const reference it shares one. Profile rows of `static` functions need the `L` in the name.
- (sdk, batch 9) The compiler adds 1 to every profile weight, so 0 is not zero (at a scale of 1,000,000 it practically is). Rows of file-local functions are keyed by the file
  name: a test copy under another name loses them silently. NEON polynomials: every constant into a named local, in source order. Matrix rows into locals, stored at the end.
  `// build: lto OTHER.cpp ../../engine/ResDic.cpp` gives the game's inlined name lookup.
- (lowlevel, round 13) A changed row of a shared libc++ function can cost matches in src/engine that only `check` shows: give the elements a type of their own instead. A landing pad
  that cleans up and ends in `terminate` instead of `_Unwind_Resume`: the function itself is `noexcept`. The call-site table shows which callees are `noexcept`.
- (api) "Order in straight code" can be a loop over an array that the compiler wrote out completely: the same statements with every address moved by the same step. With the loop
  back in the text the order comes out right by itself. An address kept over the calls is the end of one array and the start of the next. Style `array`, not merged yet.
- (mid, batch 9) An assignment that does not release the old empty value: the function returning the new value stands in another source file (its atomic decrement hides that the
  old pointer is null). An address kept in a register over two branches came from a call to a base class function. A call with its own landing pad has an argument with a destructor,
  even an empty one. Rare blocks stand in falling order of their counts, so most counts can be worked out.
- (api) Functions that throw: allocating an exception cannot throw itself, the declaration must say so, else there is one clean-up too many. `if (length >= 32) throw ...;` stands
  FIRST in the source; written the other way round, the comparison (31 against 32) and the block order turn. Style `throws`.

## Counts computed from the block order


## Lessons
- **The function itself needs a row.** Without a row for its own symbol clang takes it for a function without a profile and uses the static limits (80%) for the layout instead of 51%. Sign: releases that run in only 20% of the cases are inline. For a `std::function` target the symbol is `__func<...>::operator()`; its row is just `1000`. e6a570 was solved by this row alone.
- **Counts can be computed.** `./run search/mf SOURCE.cpp 0xADDR [pads]` prints the game's blocks where a new chain starts, with the frequency of our block. After `ret` the numbers must fall; for landing pads they must rise. Choose the counts so that they do. 8561d0 and 837980 were solved like this, without a search.
- Limits of the layout: a block follows if no other way into it that is not yet placed is stronger (51 to 49). If one way out leads to the other one, the limit is 68 to 32.
- A loop counts with its loop frequency: an `ldxr/stxr` loop is about 32 times its block. A small loop block early in the cold part means that it runs in about 1 of 100 cases.
- A two-way branch without a fall-through tests for the likelier side. If two copies of one branch point in different directions, the count is exactly one half.
- The order of the counts follows the source, but the body of an `if` comes before the right side of its `&&`.
- A null check that ends in `return` takes its share from the count of that `return`. If a later check gets 0, the earlier one (often `weak_ptr::lock`) needs its own row.
- A second row with a very large first number (1000000000) moves the hot limit: pieces stop being inlined. Use the same ratio with small numbers.
- Two places with the same class but different releases have different types in the game: add an empty base type at offset 0.
- `make_shared<T>` clears T first if the constructor is implicit; a constructor written by hand does not.
- `--n; if (n <= 0)` is a `ldaxr/stlxr` loop and then `ldar`.
- Constants loaded as q registers are `float32x4_t` members, also in objects made in place.

- (api, streams) A stream base destructor in a tail call also gets the table of its virtual bases; `basic_ios::init` sets its own two members right after `ios_base::init`. Style
  `clone`: only the part behind `operator new` is noexcept, and the new object is given back. The compiler knows __cxa_guard_acquire and library destructors, str*, mem*, math as noexcept.
- (geom, sdk) Two functions that seem to need different counts of the same shared row: look at the rows of the FILE-LOCAL functions around the one that fails; they may be fitted to
  the old value. 0xfdecd0 matched the new rows after `getSkeletonBuffer` went from `1000000 991950` to `1000000 999000`, and six functions of sdk's came in.
- (lowlevel) Exception to "the function needs a row of its own": when rare blocks lie in the MIDDLE, before the main path goes on, the function had no profile; leave the row out
  (0xb53ed0 matches only without). `tbz` instead of `cbz` on a kept yes/no value: an early return in the source. A 16-byte copy with the upper half first is `memmove`, not `=`.
- (sdk, batch 10) The first register moves of a function show the order of its parameters. Stores of a constructor in an odd order with the table in the middle: a base class holds the
  first members. `if (p == nullptr) return nullptr;` before a loop keeps two tests, `if (p != nullptr) { loop }` joins them. A row of zeros written as pairs is often a `memset`.
- (mid, batch 11) Three or four motions written out need `// level: O3`. Two callbacks of one object can have two different types. An argument that is passed on may need a type of its
  own with its own count. `./run search/enemygist 0xADDR` prints an enemy's set-up as a short list, a good start for a new one.
- (sdk, batch 11) A `union` around flags in a class changes how addresses are formed; plain `u8` members were right. The parameter order of an inline helper decides load order and
  registers: a script with 24 random orders solved 0x119fb00. A float saved before the x registers is the last parameter. Long constructors: hill climbing over the order of the stores
  (a few minutes). The order of the `case` blocks decides which one keeps a shared store. `./run sdk -q` does not compare message texts, the full check does.
- (mid, batch 11) A function that never ran while the game was measured has a row of ZEROS; leaving the row out is not the same. The set-up functions of all enemies are like that. A
  strangely high loop count (about 31 rounds) is a sign for it: the compiler assumes about 32 rounds for a loop without counts. Try zeros early for set-up code.
- (geom, batch 8) A value read before a branch and overwritten in one arm keeps two loads. A block written out several times plus a rest loop is loop peeling from the counts; if the
  copies are cold, the source has a condition of its own before the loop. A local reference to a member vector before a loop changes the registers of the whole loop. Real element types
  instead of `vector<uint64_t>` with casts give each vector destructor a row of its own.
- (sdk, batch 12) Values copied together through the stack in a fixed order are one struct passed by reference. `Copy(const From&, To&)` and `Copy(To&, const From&)` give different
  load orders. A long row of paired zero stores is a memset or a struct assignment, not a loop. Stack objects of an inlined helper stand above those of the caller. Scripts in
  tools/search (help at the top): `order.py` (order of the statements of one line), `params.py` (order of a helper's parameters), `calls.py` (calls that use a sister function's name).
- (mid, enemies with a loop) A loop can need its real number of rounds even where all other counts are zero (Monea `1000 7000`). What the game has in another source file must be in
  another file here too, else the compiler simplifies it too early. `cond ? (void)(a = b) : (void)0` keeps the exception blocks in order where `if (cond) a = b;` does not. A function
  that is only declared may change its arguments for all the compiler knows: giving it its body removes releases that the game does not have.
- (api, `catch`) "Catch everything and throw again" at the end of a function is nearly always `std::shared_ptr<T>(p, deleter)`: without memory for the owner the deleter runs and the exception
  goes on. Written with the real shared_ptr it matches (src/families/actor/shared_deleters.cpp, shared_known.cpp). The getter with x, y, z: include/actor/place_of.h, tools/places.py.
- OPEN, toolchain: 253 functions of 4 bytes are the single trap word 0xe7ffdefe (looks like the deleting destructors of abstract classes, about 740 table entries point to them); the word
  also stands 9 times inside larger functions (0x1012f0, 0x119ff0, 0x11a330, 0xfa49b0 ...). Our clang writes `brk #1` for the same trap and the game contains that nowhere. They do NOT count.
  A byte-exact whole game needs a compiler that writes that word; the check was not loosened for it.
- (mid, batch 12) Two registers swapped and all else equal: two values can have live ranges of the same length; one hidden copy more in the source decides it, counts do not (`tools/search/ranges.py`
  lists the longest ranges). Functions that were inlined only at the link: `__attribute__((weak))` on an inline function. Motions in a loop: `1000 35000` or `1000 6000`.
- (late, batch 8, after the move to 1000 6) The answer is often a mix of old and moved rows: a row that never stood next to a release goes back to its old value. Counts for "make room" in push_back and
  emplace_back grew with the release (`1000 1` became 1000 8 to 11). Loops: the real number of rounds (hooker_parts 24, not 86). LLVM puts the rarest exception pad first, so the order of the pads
  gives bounds for the counts of the main code. `if (!x) return;` and `if (x) {...}` order the pads differently. Tools: `ls.py` (order of cold blocks), `acc.py` (takes a result only if no other user
  of the row is lost), `sib.py` (rows of solved siblings as start values), all in tools/search.
- (geom, batch 12) A setter with two parameters loads both values before the first store. `x = x * a * b` and `x *= a; x *= b` differ. A `switch` inside a `switch` keeps two tests apart that `&&`
  joins. List loops with `begin()` and `end()` can be much closer than node pointers.
- (sdk, batch 13) Write a very large function in the order of the game's blocks and compare early (0x11ace40, 8,060 bytes; 0x11a18e0, 7,000). When only registers differ the cause can stand far away:
  writing the result in both branches of a small helper fixed ten words. Change one statement at a time and keep what is equal or better; that beats random search. Equal loads are merged only if
  the address is spelled the same way. A type can decide the layout (u16 keeps two calls apart that int joins). A compile error in one file drops its functions WITHOUT a clear message: read "lost".
- (lowlevel, round 13 part 4) A small function that the game put in only at link time needs a file of its own. A class argument by value gets its own stack slot, a temporary bound to a reference
  shares one. A block near the end can still have a high count, if it can only stand after another late block. The operand order in `rotate` shows whether the turn was calculated in the same file.
- (mid, batch 13) Plain calls of one scope that may throw share ONE exception block, made at the first of them. If the game has many blocks that are only `b` to one shared block and ours repeat the
  code, look for a small call before it that must be `noexcept`. A loop is peeled only if it has one exit; a call that may throw inside a `noexcept` function is a second exit.
- (api, readable signs) `if (isAlive(x))` gives cbz as the first test, `if (!isAlive(x))` gives tbz. Turning the question by that sign gave 20 matches in 283 functions that had failed before.
- (api, readable signs) A comparison with a number shows which side stood right behind the test: `cmp #64` with lo/hs (lt/ge) = the block for x >= 64; `cmp #63` with hi/ls (gt/le) = the block for
  x < 64 (a test whose true side comes next is turned round and its number moves by one). The lifter orders the sides by it. Sample: 6 of 50 near misses matched, all of 304 bytes or less.
- (api) Noexcept can be read from the game's exception tables: 2,639 callees lie outside every entry and never stand in one alone.
- (sdk, batch 14, ui2d) `./run sdk` does not compare literals, only `./run check` does. The game keeps a member's address in a register across the cases of a switch: write the member out in every case,
  a reference taken before the switch does not match. Two branches compute the same address for one shared store: the if/else was an inline helper of its own. fmax needs `x < 1 ? 1 : x` on a local,
  `x > 1 ? x : 1` gives fmaxnm. The position of float parameters in a signature decides the order of the moves.
- (late, batch 9) READ the order of the blocks instead of searching: `sibstart` takes start rows from a solved sibling, `RUNS=1 ./run search/mf` shows the FIRST wrong place, change only the count that
  decides it, look again; `padfreq` shows the landing pads (the rarest first: limits for the main code). actor_lock went from 52 breaks to a match in 15 minutes. A switch without `default:` has no
  count for that path, `default: break;` adds one. 0 breaks is not yet a match: compare the bytes.
- (mid, batch 14) The whole function is `noexcept` if it ends with `bl 0x5350` (`__clang_call_terminate`) and not with `_Unwind_Resume`, and every row of its exception table has action 1; this also
  moves instructions of the normal path (Hidy 0x3aef80). Many temporaries on few stack slots: the function was split into members that were inlined. `cbz` or `cbnz` at the end of an exception block
  shows whether the count of that release is over a half. A profile row whose symbol does not exist is ignored without a message: `./run pgo FILE` lists the real names.
- (lowlevel, round 13 part 5) A value read early in the source gets its register earlier, even when the final order of the instructions is the same. An empty shared_ptr is set to zero with the count
  first; pointer first means the pointer is also copied into something else. Helpers used by two functions of one template must be templates too, or they are called instead of taken in.
  OPEN for about a dozen birth records with `sincosf` (0x6888e0, 0x4740f0, 0x783d50 ...): the game builds the second use of the turn from two halves, ours uses the whole register.
- (api, readable signs) A shared_ptr member gets a new value: std::shared_ptr swaps the object first, then the owner, so the old owner is read BETWEEN the two stores (`m318 = x8; old = m320; m320 = x9;`),
  although the machine code reads it before both. Written the wrong way it turns registers or moves instructions. Use the real assignment or this order. Sample: 7 of the first 43 near misses matched.
  config/noexcept.txt: 2,639 callees that are noexcept in the game, read by draft.py (right, but a sample of 31 gave no match from it).
- (mid, batch 15: Leever, Piranha, Zora) A set-up that ends with `bl 0x5350` but has ONE row with action 0 in its exception table: `setUp()` itself may throw in its last two calls, all its parts are
  inlined `noexcept` functions. An exception block with only that call belongs to a call that stands alone in its part, which shows how the calls are divided into parts.
- (api, readable signs, 1230-c) The shared_ptr order also holds where the old owner is let go of in a function of its own (`m0 = 0; old = m8; m8 = 0; f(old); f(0)`; 21 of 25 small ones matched) and for
  weak_ptr. A global pointer that is read again after every store through it lies in a LARGER object: declare the whole object, not the pointer (0x1cc1180, 0x1cc1360/1368, 0x1cc6e10). `lsl x` of a
  constant is `1ull << n`. Both `bl 0x5350` and `_Unwind_Resume` in one function: the function itself is NOT noexcept, only a helper in it. One pad to 0x5350 for several calls: no local variables
  with destructors around the calls (each scope with variables of its own gets its own pad).
- (mid, batch 16: Creepee) `add w8, w25, #0xa00, lsl #12`: one constant is built from another; our compiler did it once both floats went through a `const float&`. With a type check in the walking part
  the rare block of `Manager::instance` must be more frequent than the guard block of the type.
- (mid, batch 17: boss events) `std::function` arguments passed by value do not share stack places. A stand-in function with only ONE caller gets its constant arguments folded into it; a second caller
  marked `used` prevents this. An incomplete type behind a pointer keeps two equal address calculations apart.
- (sdk, batch 15: ui2d Material, TextBox) `if (a) {X} else if (b) {X}` keeps the two tests, `a || b` can become one range test. Two or three values read into locals first give ldp/stp. An int that joins
  a 64 bit sum needs a ptrdiff_t local of its own. A pointer read in both branches needs its own variable or cast in each branch. `./run sdk` lines like `_Z... at 0x...` are real errors even when all
  bytes match (a call to the wrong function). What is open in ui2d and vfx, with a good order: docs/UI2D_VFX_OPEN.md.
- (api, 1230-d; details in docs/FAMILIES-api.md) A store through x0 that stands BEHIND the first load of the epilogue: the pointer is noalias, `__restrict` on that parameter (39 of 59 matched). A parameter
  of which only bit 0 is looked at is a `bool`. Changing a count row can break others: the row for single objects of 6,432 bytes broke 0x2a6960, found only by the full `fam`.
- (geom, batch 14) The game still passes an address although only two words are read through it: the read goes through another type (floats read as a vector, `const void*`). The same `add x8,x21,#8`
  done twice in one block: the small function comes from another source file. Nodes, actors and assets have three different classes of type objects.
- (api, 1230-e) A "vector" of which only the first lane is used is a float (`mov v.16b`); 20 of the first 40 matched. tools/search/repair.py: one small change of the text at a time for near misses, no counts
  involved (11 of 31 at most one instruction off; in a random sample up to five lines off about one in eight). __restrict only ever comes from the sign in the machine code, never by trial.
- (api, 1230-f) A call whose result is only looked at through bit 0 returns `bool`: `if (f())`, not `if (f() >> 0 & 1)`. 23 of 413 open functions matched at once, 136 got nearer, 26 further away; 196 of 200
  solved ones stay exact. repair.py on the mini: 71 of the first 250 (nearest first).
- (api, 1230-h) The game's random numbers (include/util/Random.h) are inlined in 229 open functions: write `randomNext() % 61 + 120` and `timerStart(&m, ...)`, not the ten lines of arithmetic. NO rule: which of
  two neighbouring statements comes first (43 of the first 71 repairs). A typical case is a load in front of a plain store where the source has the store first, but as a rule it makes more functions worse.
- (lowlevel, round 13 part 6) The `sincosf` turn is solved for 5 of 13 birth records: the turn function returns the turn twice, once joined from two halves through bytes, once whole; the outer product takes
  the joined one (0x6888e0 written; 0x76db10, 0x7b4460, 0xb42df0, 0x76a5f0 have the pattern). The other eight (0x4740f0, 0x783d50 ...) have another cause. Lines through the physics (0x10cda90, about 60
  callers left): its parameters must be `noescape`, else the start of the line is read again from the stack; use include/actor/RayCast.h.
- (geom, batch 15) One value reloaded in the game: our maker of the object stood in the same LTO unit, in the game it is in another file and takes the place of the result. When the game calls a small
  function that is used only once, give the caller a high count and the function a low one. A temporary whose release is laid out differently has another type, e.g. `shared_ptr<const T>`.
- (sdk, batch 16: ui2d constructors, animation) Compare without registers and stack slots first, it shows the structure of a large function much faster than counting lines. `cmp #2; b.hs` against
  `cmp #1; b.hi`: the branches of the `if` in the other order. Write the stores into both branches instead of joining the values behind the `if`. The end of a loop twice in the game: two different inline
  functions. `const T& p = list[n]; ++n; call(p);` is not `list[n++]`. `__restrict` on an output parameter lets loads move up.
- (late, batch 10) `fam` refuses a function whose bytes are right when one callee name stands for two addresses; a mark must begin with `// family`. A function without a row for its own entry is laid out with
  other thresholds: give it one, even only `1000` (the reverse exists: give_counted has no counts in the game). Two copies of the last `mov x0; bl _Unwind_Resume`: the last cleanup belongs to an inlined
  function, put the tail or the whole body into an inline helper. Result address in x0, not x8: the function is only called from inside its file, write a normal return value. A field loaded again after a
  call: its address escaped, so the function that fills it must be declared only. `default: break;` gives a switch's default path a count.
- (mid, batch 18: boss parts) Landing pads that are only a `b` in the game: `./run search/lsda 0xADDR` shows which call belongs to which pad; a `{}` block with a local variable around the last calls gives them
  a pad of their own. The counts of Manager decide the order of the deleter, the throw and the pads. A comparison that does not change at all: look for compile errors first, the tools then show the old object.
- (geom, batch 16) A clearing in front of a constructor stays only if the constructor leaves out some of the zeros (base made with `()`); if it writes all members, LTO drops it. `bl 0x5350` at the end counts the
  noexcept functions with a call that may throw: one too many in ours means a small getter is not noexcept in the game, one too few means a small noexcept function around the call is missing. A loop whose
  first rounds are written out has a count for its rounds: `__destruct_at_end` 1000 1100 or 1000 3000. One member type released in line here and far away there: the members have different types.
- (lowlevel, round 13 part 7) Without a row of its own clang takes 80 % as the limit for keeping a block in line, with a row 51 % (late saw the same: a function without a row is laid out with other thresholds).
  Where only the block order differs, try the function once WITHOUT its row, or give it one. `findFooting` 0xbbbc80 fits only without.
- (sdk, batch 17) Take the pointer to a piece into a local before the loop, not in its body; a pointer that only one branch needs, before the test. A 4 byte struct of four u8 is unrolled by 2, one with a u32
  by 4. `sizeof(T) * count` with a u8 count gives 32 bit products. Write the branch first whose stores stand first when both branches are joined at the end.
- (mid, batch 19: Karakoro) Give each part of an enemy its own source file, otherwise the compiler puts the constant arguments of the one caller into the part. Try all zeros early as counts for a set-up: some
  never ran in the recorded play (shop item 0xc5e790). When the cold end differs, compare the landing pads first (`./run search/lsda`), they show which callees can throw.
- (geom, batch 17) A base without virtual functions that is named first is made first but stands behind the base that has them. An address made from a pointer of another type: with `char*` arithmetic it is
  computed once, with the pointer's own type again. Two calls in one noexcept function give two pads; with the body in an inline function that is not noexcept, called by the noexcept one, there is one. Four
  pads for a loop over four things: the source has the four calls written out.
- (late, batch 11) FAULT in the tools until 30 Dec 11:35: `profile: ... has 8 regions, not 4` means the counts are DROPPED and the search changes nothing (cause: `vSet` in include/lib/vec.h is a macro with four
  `?:`; 302 open drafts use it). Rule: `x = [+0x80]; if (x) { if (x->me0) x->sub_0fb63e0(); p = &x->mb0; } else p = &data_1cc6e10` is an inlined getter with counts of its own, write `placeOf(x)`; the tests left
  are often exactly even (`1000 500`). `fmov s0` before `mov w4`: the float stands before the integer in the parameter list. `and x0, x0, #0xffffffff` before `ret`: the function returns 64 bits.
- When a function moves from a family into src/engine (matched.csv), a family that CALLS it must lose its `// family` mark for it, otherwise `fam` drops the caller too (0xcd2e0, 30 Dec). So a hand-in that takes
  over family matches needs `./run fam` as well, not only `./run check`.
- (api, 1230-j) The dropped counts are repaired: new texts use `vPut`/`vFour` (include/actor/vec_set.h) instead of `vSet`/`vDup`, range tests `(u8)(x - 4) < 5` count one number more, `Guard<lambda>` no longer gets
  the numbers of its function. A mismatch is an ERROR now. New style `bare` in tune.py: no row for the function, searched numbers for the small functions it opens (such counts begin with `-3` in lifted.json).
- (game, batch 11) If a `shared_ptr` control block stays in a register over a call, the called function is in the same file and only reads it: write its body. An accessor that is a call in some places and inline in
  others is two functions.


## The place getter
- The place getter is always a reference. Seen as a value it is a read that the compiler copied into both ways; seen twice on one object it is two calls; the cold way with the call shows the source order,
  because after a call the compiler has forgotten everything and tests again.
- A net of jumps is best undone by following all ways and proving each against one straight text, not by one pattern per shape: the same 150 lines took 229 drafts that six patterns would not have.
- `placeOf(x) + v` reads the place last: build the other operand in a statement before the sum when the load of the place stands late in the game.
- In a draft an empty statement `;` can stand between a `return` and the next label; a rule that asks "does anything run on into this block" has to look past it.
- `./run tune ADDR` starts fresh workers that read tools/lift.py again: a rule cannot be switched off for it from outside. tools/search/onoff.py is the only on/off measure.
- With a busy Mac (load above 30) repair.py's "20 seconds of search" finds almost nothing; its rate here (4 of 234) says nothing about the list.

## Changes that finished near misses (31 Dec)
When only a few instructions differ, try these before anything else. Each of them alone finished functions here:
- Say the condition the other way round: `if (a || b) { return 0; } return 1;` and `if (!a && !b) { return 1; } return 0;` compile differently. The same goes for the sides of an if/else.
- Swap the operands of `||` and `&&`, or write `a || b` as two ifs with the same body, `a && b` as two nested ifs.
- Return at once in each branch instead of setting a variable that is returned at the end; or take the result before the last call: `bool r = x == y; f(); return r;`.
- A large whole number that is stored as unsigned is often a float: 1056964608 is `0.5f`. The member becomes a float too.
- Another type for a local (`unsigned char` for `unsigned`), then without the `& 255`; an unsigned comparison for a difference of pointers.
- A pointer of its own for the object that is written to: `T* p = a->b; p->c = v;`.
- Move one assignment a few lines up or down.
- Never make it fit by reading a small variable as a larger type: the bytes can be equal and the code still wrong.
- Two functions that are equal except for the library function they call are not copies: each needs its own source.
