# Function families: library and template code

What the families in `src/families/lib/` are, the class layouts found in them, and how sure each name is. The bytes are proven by
`./run fam`; the names are not. Unless a line says otherwise, a name is a guess made from what the code does.

## Files

| File | What it holds |
| --- | --- |
| `captures.cpp`, `captures2.cpp` | `std::function` members for each list of captured variables: clone (two forms), destroy, deallocate, destructors, call |
| `function.cpp` | The first example of the same: a lambda with one weak, shared or plain pointer |
| `states.cpp` | The small state classes that each enemy class has its own copy of (code near 0x7c0000 and 0x17a000) |
| `state_end.cpp` | The shared ways to end a step or a state (0x7cfcf0, 0x7d0120, 0x7cff10) and the group search (0xfa99f0) |
| `state_table.cpp` | A state machine with a table of N states, one copy of the code for each N in use |
| `actor_small.cpp` | Type checks, shared pointer casts, entering the update lists, the number state machine, reference counts |
| `types.cpp` | The type objects of the shared base classes, in a file of their own because the game's link order needs that |
| `weak.cpp` | Collision callbacks that hold a weak pointer, loops over weak pointers, casts and factories |
| `linked.cpp` | Parts linked to an actor that do nothing once it is gone; two first-use singletons |
| `make.cpp` | `std::make_shared` for 105 object sizes, of objects that keep a weak pointer to themselves (`enable_shared_from_this`) |; also `makePlaced` (0x31060), which copies name, world and settings first |
| `enter.cpp` | `enterLists` with everything inlined, for classes that ran in the profiling session (0x35030, 0x3e390, 0x85290, 0x74d10) |
| `append.cpp` | Creates an object as the last child of another one (0x3c460) |
| `sound.cpp` | Actors that wait until a sound is no longer played (0x15fc60, 0x15fe20) |
| `load.cpp` | The step that makes the second object of a linked part from the actor's data (0x170e90)
| `small.cpp` | Short members of unrelated classes |
| `containers.cpp` | Vector growth, hash table remove and rehash for the element types in use |

## Certain, because the library is known

- `std::function` of libc++: 0x30 bytes, a 0x20 byte buffer, the pointer to the stored object at 0x20. The order of the vtable is
  destructor, deleting destructor, clone to the heap, clone in place, destroy, deallocate, call, then the two type queries.
- `std::shared_ptr`, `std::weak_ptr`, the count blocks of `new` and `make_shared`, `std::vector` growth and `std::unordered_map`.
- `__clang_call_terminate` is 0x5350. A call to it at the end of a function means the function is `noexcept`.

## The game's own type check

The game is built without RTTI. Every class has a type object, set up on first use, and a virtual `isKindOf(type)` that compares the
address with its own type object and then with those of its bases. `include/lib/actor.h` writes it as `Kind<Self, Base>`.

`./run classes` reads these functions and writes `config/classes.csv`: 862 classes with their base class, 704 of them with a vtable,
and no contradiction between two functions. The addresses below and in the table file are those of the first-use guards; the
type object is 8 bytes after its guard. The tree itself is proven by the code; the names are guesses from what derives from a class.

| Address | Base | Name used here |
| --- | --- | --- |
| 0x1cab338 | none | Placed |
| 0x1cab3c8 | 0x1cab338 | Moving |
| 0x1cab3e8 | 0x1cab3c8 | Living |
| 0x1cab400 | 0x1cab3e8 | Enemy |
| 0x1cab328 | 0x1cab338 | Drawn |
| 0x1cab3f8 | 0x1cab328 | Actor |
| 0x1cab348 | 0x1cab328 | Entity |
| 0x1cab3b8 | 0x1cab348 | FieldEntity |
| 0x1cab4a0 | 0x1cab3b8 | Person |
| 0x1caccd8 | 0x1cab4a0 | Speaker |
| 0x1cae060 | 0x1caccd8 | Villager (85 classes derive from it) |
| 0x1cab510 | 0x1cab328 | Scenery |

## Layouts

Offsets come from the code. "Guess" is about the meaning of the field.

**Object** (base of everything with a type): vtable 0x0; weak pointer to itself 0x8, as in `enable_shared_from_this` (sure); flags 0x40:
0x100 is in a list, 0x40000000 dead, and an update needs `(flags & 0x40000117) == 0x117` (the values are sure, the meanings are guesses).
Virtual functions: 0x68 `isKindOf`, 0x70 `getType`, 0x78 `enterLists`.

**Actor** (0x1cab3f8): 0x80 `std::function` called with step and state when a state ends; 0xcc one bit for each open step; 0xda state;
0xdb step, 0 to 15; 0xdd done.

**ObjectManager** (0x1cc6d98, 0x6e0 bytes, constructor 0xfac140, deleted by 0xfacb00): seven lists of 0xf8 bytes from 0x8; the number of
objects entered at 0x6d0. **ObjectList**: an ordered list of functions, one for each object, called every update.

**TableMachine** (N states): the current state is a byte at 0xd, and 0xff means none; the owner is at 0x40. The states start at 0x48, 0x30 bytes each: either an object
with virtual functions for enter, run and leave, or three member function pointers. A bit array at 0x50 + 0x30 * N says which, and the names
of the states follow 8 bytes later. That offset gives N for each copy.

**Linked part**: holds weak pointers to two actors and checks both before it does anything. **Collision callback**: a weak pointer to the actor,
then its member function, called with the two hits.

**Object sizes**: `make.cpp` lists the size of every class that is made through 0x318c0, without the 0x20 byte count block in front (0x18 for two of them). The sizes
are certain; which class has which size can be read from the constructor called at offset 0x50 of each copy.

**First-use singletons**: a pointer and next to it the function that deletes it. PlayerManager 0x1c97188 and SoundManager 0x1cb24d8; both names are guesses. A third at 0x1cb9fb8 (0x1920 bytes, constructor 0xcdf1c0) has a plain `unique_ptr`; its byte at 0x15e0 holds a choice.

**Sound**: `SoundManager` (0x1e0 bytes, instance at 0x1cb24d8, constructor 0x81c100, destroy 0x81c430) has a `std::deque` of scenes at 0x1a8; a scene keeps its
player at 0x60. An actor keeps a part, the part keeps the sound at 0x38 or 0x128. `sound.cpp` lists the 29 places where actors keep the part. When the sound
is not played any more, the actor's virtual 0xc0 or 0xc8 is called. The names are guesses.

**A part that is linked to an actor** (`Linked`, larger than what `linked.cpp` spells out; read from its destructor 0x171140 and `clear` 0x162410, neither
matched): 0x00 actor, 0x38 second object, 0x50 end callback, 0x80 and 0x98 vectors of (name, callback) with 0x80 bytes per entry, 0xb0 unordered_map to weak
pointers, 0xd8 voice handle and 0xe0 its actor (weak), 0xf0 effect handle and 0xf8 its actor (weak), 0x108 vector of weak pointers (the group), 0x130 done
callback, 0x170 call callback, 0x1a0, 0x1b0 and 0x1c8 shared objects, 0x1c0 a pointer that belongs to the object at 0x1b0, 0x1d8 sound handle.
Its small helpers that stop the voice (0x162760) and the effect (0x1628c0) are in `small.cpp`.

**`Object::getListPriority` is `noexcept`**: the game's exception tables have no landing pad for the call, even where a shared pointer is alive. With
that the inlined copies match.

## Copies that differ only in how often they ran

The game was built with a profile. The same source gives different code for a class that ran often, seldom or never, so one body can have
several families. In the sources these are template numbers (`Rare...`, `Kept...`, `N`), and `config/profile.csv` gives the counts for each. The counts were
found by trying values until the bytes agreed. They are not the game's real counts; only their ratios matter, and often only their order.

## Fifth round: text library, creators with class names

- Text library: `include/lib/text_part.h` (a view whose copies go field by field), `text_part.cpp` (`trimStart`, `trimEnd`, `trim`),
  `format_number.cpp` (`at`, `part`, `operator<<` with filling and cutting; the number writers are written but open),
  `include/lib/array_stream.h` (the fixed buffer stream, used by `format.cpp` too), `FixedText<N>::format` in ten sizes.
- `factory_named.cpp`: creators that also pass the name of the class, with the factory body, `makeWith` and `make_shared`.
- `child_inline.cpp`: `createPart` for classes with other counts. `rehash.cpp`: `rehash` of a table that never ran.
- `enter.cpp`: `EntersNoneCast`, the variant that asks for a shared pointer of its own class.
- Findings: a member function keeps `this` as one pointer if one caller only has a plain `this`; a reference argument is split into
  its fields if every caller passes a known object. An unused result still costs its address calculation. A constructor argument kept
  on the stack needs `noescape` for the tail call after `make_shared`. A block reached when a check fails tells where the scope ends.
- Only -O2 fits `format.cpp` (13 functions: at -O3 the destructor of `ArrayStream` is inlined). Nothing in `src/families/lib` checked in this round fits only -O3.
