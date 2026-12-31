# The game's own systems

Offsets and addresses are exact. Names marked "ours" are guesses from how something is used; the rest come from the game's
data.

## Overview

- NintendoSDK 8.2.0, an engine called "Bezel", and PhysX 3.4.0.
- The class names of game code were not kept, so names come from strings and data files.
- About 104 enemy classes each have their own copy of the same AI code, mostly at 0x7c0000 to 0x7d7000.

## Event system (`src/event`)

Cutscenes and conversations are event flows, stored in `.bfevfl` files. A flow calls handlers in the game by name.
`config/event_handlers.csv` lists the 123 names found so far. They are original, including the typo `IsNewRecrod`.

| Kind | Receives | Returns |
|---|---|---|
| Query | `QueryArg` | a number that selects the next branch |
| Action | `ActionArg` | a task to wait for, or nothing to continue at once |

Handlers read their parameters by name through `evfl::ParamAccessor` (`getInt`, `getBool`, `getFloat`, `getString`).

## Game state (`include/game/GameState.h`)

`gGameState` (0x1cc1360) points to the clock and the save data. Field names are ours.

| Save data offset | Contents |
|---|---|
| 0x088 | Secret Seashells, one bit each |
| 0x0a8 | items, one bit each, in two 32-bit words |
| 0x0c2 | Golden Leaves, one bit each |
| 0x138, 0x140 | start time of the current level, time of the previous one |

The eight instruments are bits 7 to 14 of the second item word. `gCurrentDungeon` (0x1cc13c8) is 0xff outside dungeons.

## Flags (`include/game/Flags.h`)

Event flags are looked up by name (`gEventFlags`, 0x1cc1120). Level flags are looked up by number (`gLevelFlags`,
0x1cc1188).

## Singletons

| Class (names are ours) | Instance | Size | Purpose |
|---|---|---|---|
| `GameSession` | 0x1cbb110 | 0x1d0 | mini-game session: mode, start, cancel, results |
| `PanelDungeonManager` | 0x1cb9fb8 | 0x1920 | Chamber Dungeons and amiibo gifts |

Both are created on first use.

## Random numbers (`include/util/Random.h`)

`gRandom` (0x1c341f8) is Marsaglia's xorshift128.

## Engine (`src/engine`, `include/engine`)

Nintendo's own engine code sits in 0xe80000-0x1140000. Names marked "ours" in the headers are guesses. Pass and block
names are in the game's data.

**Memory (`Heap.h`).** `Graphics` (instance 0x1cc8b30, size 0xc8) owns the heap for all graphics objects. A `Heap` wraps
`nn::mem::StandardAllocator`, notes which part of the engine is allocating, and can report every allocation to a tracker.

**Render passes (`RenderPass.h`).** A frame is a tree of `RenderPass` objects (vtable 0x1c45d58, size 0x70). Each one has
an id, a name, a debug colour, child passes and a queue of things to draw. Most only choose render states and targets, then
draw their queue. `Base3DPass`, `Front3DPass` and `UnderWaterPass` create their own children.

**Shader constants (`UniformBlock.h`).** Each block of shader constants is a class with the same nine virtual functions,
its values, a `GpuBuffer` and its name. `update(frame)` copies the values into that frame's copy of the buffer.
`GpuBuffer` (vtable 0x1c34900, size 0x68) keeps one `nn::gfx::Buffer` per frame. Mapping one frame unmaps the other.
Mapping the frame that is already mapped gives a null pointer.

**Shaders (`ShaderObjects.h`).** Every shader has a `ShaderFactory` that makes a `ShadingModel` (one per shader archive) and
a `ShaderSelector` (one per drawn shape, picks the variant). `addAllShaders()` (0xfef0f0) registers all of them by name.

**Large passes (`MainPasses.h`).** Light culling, shadow map, water reflection, post processing and capture are passes with
their own targets and blocks. `PassFactory.cpp` has one function per pass that creates it in the graphics heap.

**Post processing (`PostProcess.h`).** Bloom, colour filter, depth of field, two kinds of ambient occlusion, FXAA, grey scale
and fade are child passes of `PostProcessPass`. Each effect holds its shaders, a slot number per shader input, its blocks and
its textures.

**Effects (`EffectPasses.h`).** Particle effects are drawn by eight passes. They call `EffectSystem` (instance 0x1ccef58, size
0x228, name is ours), which draws one group of effects with a `ViewParam` (`ViewParam.h`, size 0x140: camera matrices and depth
range as the effect library wants them). Two passes draw into the picture of what is under water, one in front of everything.

**Screen shaders (`ScreenShaders.h`).** `ScreenShaders` (instance 0x1cc8d20, size 0x48) makes the shaders that draw over the
whole picture and keeps them by archive and name. A post processing pass asks for its shaders in `initialize`, then looks up
one `ShaderSlot` per input. `Shader3` of the depth of field factors has one slot the game never gives a start value.

**Drawing over the screen (`ScreenQuad.h`, `ScreenDraws.cpp`).** `ScreenQuad` (instance 0x1cc8f08, size 0x3c0, name is ours) holds
the rectangle, its constants, two blend states and two samplers (point +0x238, linear +0x2c0). Every screen shader has a
`draw` with the same steps: wait for the GPU, set the shader, set the target, fill the blocks, set the textures, draw the
rectangle. A target is a `RenderTexture` of the pass or the frame's own output (`RenderContext` +0x168); the picture so far is at
+0x160. The FXAA pass uses the new width for the height as well when the screen changes size (0x1074020).

**Textures (`GpuObjects.h`, `RenderTargets.h`).** `GpuObject` is a counted object, `GpuObjects` (instance 0x1cc6f68, size 0x88)
the list of all of them. `GpuTexture` (vtable 0x1c479f8, size 0xe0) comes from a file or from a `TextureDescription`, of which
there is one kind for `nn::gfx` and one for NVN. `ResizableTexture` and `CubeMapTexture` are the two other kinds.
`ColorTarget` and `DepthTarget` hold a texture of the largest size and are cut to the size in use. `ScreenColor` and
`ScreenTarget` are the ones that belong to the screen.

**Resources (`GraphicsResources.h`).** `Graphics` holds one `GraphicsResources` (size 0x8640): device, memory pools, descriptor
pools, fixed render states, the windows, the screen size (+0x6e30), the number of frames (+0x6e50) and the functions to call
when the screen mode changes.

**Lights (`LightSet.h`).** A light set collects `Light` objects (size 0x9c) and copies them into `LightSetBlock`.

**Start and end (`Graphics.cpp`, `GraphicsSetup.cpp`, `GraphicsFinalize.cpp`).** `Graphics::initialize` (0xfedb00) makes the
heap, `GraphicsResources` and the asset loaders, then the targets and the primitive renderer. `Graphics::finalize`
(0xfee8b0) does the reverse. `GraphicsResources::finalize` (0x10175b0) runs `RenderJobs` and collects unused objects four
times before it closes the device.

**Unused objects (`GpuObjects.cpp`).** New objects go to a list of their own (+0x18). `GpuObjects::collect` (0xfe2b90) gives
the work to a thread. It moves the new objects to the main list. An object that only the list still holds goes to a third
list (+0x30) and is destroyed in the next round. `collect(true)` waits for the thread.

**Recording a frame (`CommandBuffer.h`, `GraphicsFrame.h`, `CommandList.cpp`).** A `CommandList` is an `nn::gfx` command
buffer with its memory. `GraphicsFrame` is what one frame needs to be recorded.

**Memory for one frame (`FrameMemory.cpp`).** `FrameMemory` (vtable 0x1c35468, size 0xa0, name is ours) is one buffer with a
part per frame. `map(frame)` opens the part of a frame, and `take` hands out pieces of it from the front.

**Simple shapes (`PrimitiveRenderer.h`, `PrimitiveShape.h`).** `PrimitiveRenderer` draws points, lines, triangles, quads, cubes,
spheres, circles, cones, pipes, cylinders and capsules. `PrimitiveMeshes` holds the 37 kinds with their corners, and
`PrimitiveShapes` the shader and the fixed states. The vertices of lines and triangles go into a `FrameMemory`.

**Dock and handheld (`ScreenMode.cpp`).** `setDisplaySize` (0x10238c0) sets the part of the display that is shown, the size
of the two screen targets and the size the primitive renderer works with.

**Buffers (`UniformBlock.h`, `NewBuffer.h`, `GpuBuffer.cpp`, `BufferKinds.cpp`).** `GpuBuffer` creates its `nn::gfx::Buffer`
objects in one block of memory from a pool. The kinds of buffer differ only in what they are for. `QuadVertices` holds the
corners of the rectangle that `ScreenQuad` draws.

**Changing size (`PostProcessResize.cpp`).** When the screen size changes, every effect resizes its own textures.
`RenderTexture::resize` (0x1079760) does that for one picture of a `RenderTexture`.

**Work for other threads (`WorkQueue.h`).** `WorkQueue` (size 0x70) belongs to one thread, which does the work left there while
it waits for something. `ThreadPool` (size 0x78) has threads of its own; it looks like the
well-known small class of that name, but its error text is in Japanese. All names are ours.

**The steps of a frame (`CallList.h`).** `CallList` (size 0xf8, name is ours) holds functions in groups by priority. `run` calls one
group after the other. A function may start work on another thread and return a future; `run` waits for the whole group
before it starts the next. Additions and removals during `run` are written down and done at the end. `GraphicsResources` has
two lists: +0x81d0 with the three steps of a frame (0x1019f90 adds them) and +0x82c8 with calls that set something up, each
under its own number.

**Signals (`Signal.h`).** `Signal<void(Args...)>` (size 0x58, name is ours) is a list of functions to call when something
happens. The game contains the class about 32 times, once per kind of argument. The small functions are shared shapes; `connect`,
`disconnect` and `emit` depend on how often that signal was used, so most signals have their own version
(`src/families/engine/signal*.cpp`).

**Loading files (`AssetLoader.h`, `AssetManager.cpp`).** `AssetManager` (size 0x4b8) knows one loader per file ending and one per
kind of file, and keeps every running request under its key, so the same file is loaded once. The tables are ordinary
`std::unordered_map`s; their names and those of the keys are ours.

**Material animations (`MaterialAnimation.h`).** 0xfe7170 starts one animation on all materials of a model that it fits.

**Models in a scene (`SceneModel.h`).** `RenderEntity` (vtable 0x1c346d0) is anything that can be drawn: it knows the views it is
in and the passes that draw it, each as a list and as a bit set. `SceneModel` (size 0x3a0) is one model. Each frame it places its
bones, leaves out what the camera cannot see, and queues one `DrawItem` per visible shape. A `BoneCallback` lets other code move
single bones after they were placed. The class with the vtable at 0x1c34eb8 (`InstancedModels.h`) draws many copies of one model.

**Shape renderers (`SceneModel.h`, `ShapeRenderer.cpp`, `ShapeRecord.cpp`, `DepthShape.cpp`, `OtherShape.cpp`).** Every shape has three: the usual one (or the shared one,
0x1c47e68), one for depth (0x1c47958) and one for another pass (0x1c479a8). A shape that stays the same keeps its commands in a
list of its own per frame; `draw` records that list once and copies it afterwards. A shader program has six slots for each block,
one per shader stage; -1 means that the stage does not use the block (`ShaderBlocks.h`).

**View and scissor (`Texture.h`).** `Texture` in this header wraps `nn::gfx::ViewportScissorState`; the name is still wrong.

**The end of a frame (`FrameAdvance.cpp`).** `GraphicsResources::advanceFrame` (0x101f8f0) waits up to a second for the GPU to finish the
last frame. It then runs the calls that others left for it: some on the pool of threads at +0x83e0, the rest itself. It waits for the
screen, swaps the two frames and reads from the time stamps how long the GPU worked.

**Finding a block or texture by name (`ResDic.cpp`, `ShapeBlocks.cpp`).** Shader and model files hold a `ResDic`, a tree of names that is
searched bit by bit. `ShapeBlocks` looks up which slot each block and texture of a material has in a shader, and remembers it.

**Shader files (`ShaderFiles.cpp`).** `addShader` (0xfef480) loads a shader archive through the asset manager and puts it into a map by name,
together with the factory for its shaders.

**Samplers (`SamplerCache.cpp`).** `SamplerCache` (+0x80a0 of `GraphicsResources`) makes one sampler for each description. The key is a
64 bit sum over the 20 bytes that matter. The color of the border and the kind of comparison only count when they are used.

**Shadows of what is not seen (`ShadowCaster.cpp`).** `castsShadow` (0x103abe0) moves the eight corners of a box along the light to the
edge of the view's own box. The box is skipped only when each corner has some plane of the view that both ends of its way are outside of.

**Asking for a file (`AssetLoader.h`, `AssetRequests.cpp`).** `AssetManager::request` (0xfbc650) looks up the request for a file by its name
in a hash map (`getRequest`, 0xfc4c30) and makes one if there is none. When the file is already there, the caller gets it at once.
Otherwise the caller gets an `AssetPending` to wait for. `AssetManager::load` (0xfbbe50) leaves the work for the threads of the manager.

**Reading a file (`AssetJobs.cpp`, `AssetBuffers.cpp`).** The manager starts a job for each request (`makeJob`, 0xfc05e0). The loader's file may be
made at once or by the threads: from a file in an archive (`startJob`), from a stream (`startStream`, 0xfc0da0) or from nothing (`startMade`,
0xfc1770). A job that is done already is an `AssetFinishedJob`, one for a thread an `AssetThreadJob`. When the job is done, the file goes to the
`AssetPending` (`setFile`, 0xfbfd00), which tells those who wait once the file itself is ready; an `AssetPending` that goes away before that
sets an empty file. A request that got no file moves to a second list; the manager gives up the requests of that list (`cancel`, 0xfc3280)
when it needs memory. `AssetManager::read` (0xfbdea0,
`AssetRead.cpp`, not exact yet) asks the reader for the names of the file. A file in an archive reads the archive first, through a second
request. Any other file is looked up by its loader, and then comes from bytes that are there already or from a stream of the reader. Bytes of up to 64 stay where the caller has them, more come from the
manager's allocator or from `new` (`AssetBuffer`).

**Message files and event flows** (`MessageBinary.h`, `MessageFile.h`, `Message*.cpp`, `EventFlowAsset.cpp`): the texts come from Nintendo's Message
Studio: `.msbt` (texts), `.msbf` (order of the texts) and `.msbp` (project). Each file is a list of blocks with names of four letters: LBL1, TXT2, ATR1,
ATO1, TSY1 in .msbt; FLW3, FEN1, REF1 in .msbf; CLB1, CLR1, ALB1, ATI2, ALI2, TGG2, TAG2, TGP2, TGL2, SYL3, SLB1, CTI1 in .msbp (`create` notes the
number of each block, -1 for none). The engine wraps each file in an asset. `AssetBase` (0xfb8f10) is the base of what the loaders make: the names of the file
and a pointer to itself. A `.msbp` asset (`MessageProject`) lists its .msbt files, by CTI1, as handles and by name; when one is loaded, it gets a weak
pointer to its project (0x10adaa0). `SharedText` is a text that keeps the memory it stands in. `MessageRef`, `MessageStyleRef` and `MessageTagRef` are numbers
in a file together with that file. A `.bfevfl` asset holds an `EventFlow`; the pointers in the file are made ready once, from its table of
places (0x10a9010).

`EventFlowAsset.cpp` also waits for a flow and for its texts; `MessageWait.cpp` does the same for message files and `SheetAsset.cpp` for `SheetFile` assets
(`AssetWait.h`). Of this range 0x10a8de0 (place of one block, 13 words) and 0x10ae420 (3,604 bytes, loads one .msbt, only looked at) are open.

**Bodies of the scene (`SceneBody.h`, `CharacterBody.h`, `SceneBody*.cpp`, `Physics*.cpp`, 0x10b0000 to 0x10c9000).** The engine puts its own objects around
PhysX 3.4. `PhysX.h` only describes the tables of functions of its classes, with the names of the public headers. A `SceneBody` is a `SceneNode` (its place)
with a `BodyInterface` at +0x148 (filters, shapes, materials). It holds a `PhysicsActor` (+0x170), which holds the PxRigidActor, up to 64 `PhysicsShape`
and the node it belongs to. `DynamicActor` (0x680 bytes) keeps the PxRigidDynamic, `StaticActor` has nothing more. `ShapeBody<Geometry>` makes its actor
from one box, sphere or capsule and a material of its own: `createActor` (0x10bd8f0) asks the `PhysicsWorld` (weak pointer at 0x1ccf6b0), the makers
are in `PhysicsMakers.cpp`. A capsule of PhysX lies along x, so its shape is turned by 90 degrees. Everything comes from one heap (0x1ccf668).
When the node moves, `moveActor` moves the actor; after a step of the scene `afterStep` reads its place back. `CharacterBody` uses a PxController: when
others move the node, its feet follow, and speed and gravity are set to zero (0x10b6c30).
The filter words are the category, the mask, one more word and the state; bit 31 is always set for characters, bit 0 means switched off.
A `PhysicsActor` reads its shapes again whenever one is added (`readShapes`, `addShape`) and has six signals (`Signal.h`): three for contacts, two for
touches, one for its end. A `SceneBody` calls `mOnEnter` and `mOnLeave` with its actor. `ControllerCalls` tells PhysX how a controller treats what it meets. `MeshBody` is made from the triangles of a file; what each surface
is stands behind the mesh in the same file. Joints are in `Joints.cpp`.
Open here, with what is known:
| Address | What | State |
|---|---|---|
| 0x10c6ef0 | `makeStaticActor`, 408 | the empty landing pad of `createShape` stands at the end in the game, ours has both in the middle (16 words) |
| 0x10b2e20 | `PhysicsActor::getOwner`, 392 | takes the actor as `const void*`; with the counts noted at the function 22 words |
| 0x10b7330 | `CharacterBody::setPosition`, 192 | the position stays in x1 in the game |
| 0x10bb770, 0x10bbbd0, 0x10bc4b0, 0x10bb340, 0x10bafa0 | name, filters, moving the actor | see the notes at the functions |
| 0x10b9da0 | destroys a map of functions, 108 | the node lies on the stack during the call in the game |
| 0x10bfa40 | `MeshBody::makeActor`, 668: body from a mesh of a file | one landing pad has its end twice in ours (39 words after it moved) |
| 0x10bdff0 | `SceneBody::createMeshActor`, 908 | the tests of the block come out in another order; the game compares the version three times, one of them for nothing |
| 0x10ce970 | `ValueReader::update`, 440 | same instructions; order of the blocks, and the landing pad calls the destructor in the game |
| 0x10ccaa0 | destructor of `ContactRecords`, 92 | `Free` is called and then returned in the game, ours jumps to it (5 words) |
| 0x10d76a0 | `ScenePart::isBusy`, 292 | the address of the count stays in a register in the game, ours reads it from the header (64 of 73 words) |
| 0x10cdc30 | `PhysicsScene::castRay` for all hits, 480 | the hits are cleared in another order of blocks (40 words) |
| 0x10cdfe0 | `PhysicsScene::sweep` for all hits, 396 | one jump more in ours after the last landing pad (5 words) |
| 0x10ce310 | `PhysicsScene::overlap` for all hits, 468 | the loop that clears the hits stands behind the function in the game (118 words) |

Not started in 0x10c0000 to 0x10d8000 (address:size in bytes, 63 functions, 60,672 bytes; `AnyGeometry` of `ShapeGeometry.h` takes the form of a shape,
whatever it is; `SweepResults.cpp` has what a shape or a ray touched; 0x10cfxxx and later use `ResourcePools`):
10c05b0:456, 10c0780:1272, 10c0c80:352, 10c1070:296, 10c1780:640, 10c1a00:712, 10c3430:1708, 10c41b0:348, 10c53b0:800, 10c58a0:860, 10c5d40:896,
10c63c0:232, 10c73d0:536, 10c75f0:3848, 10c8500:460, 10c8e80:2304, 10c9c10:332, 10c9d60:1624, 10caac0:4080, 10cbab0:4056, 10ccba0:620, 10cd080:1316,
10ce5a0:968, 10ceb30:800, 10cef50:580, 10cf280:284, 10cf440:432, 10cf5f0:540, 10cfaf0:412, 10cfc90:640, 10d0040:528, 10d0250:716, 10d0690:668,
10d0930:1132, 10d0da0:548, 10d0fd0:2052, 10d18c0:1588, 10d1f00:988, 10d22e0:384, 10d2550:1492, 10d2e80:1392, 10d33f0:492, 10d3670:476, 10d3850:968,
10d3c20:772, 10d3f30:1248, 10d4410:1012, 10d4810:1008, 10d4ce0:504, 10d4ee0:840, 10d5230:456, 10d5400:824, 10d5740:592, 10d5990:420, 10d5b40:516,
10d5d50:676, 10d6000:1120, 10d6800:1152, 10d6c80:300, 10d6db0:2288, 10d79a0:500, 10d7da0:292, 10d7fa0:324

**Shapes with a shared renderer (`SharedShape.cpp`).** `SharedShapeRenderer::record` (0x10425b0) writes the commands of one shape and `bind`
(0x1042c90) sets its blocks and textures. It also serves water: color, depth and reflection have a texture and a sampler of their own.

## Class tree (`config/classes.csv`)

Game classes carry a type object, and a virtual function that compares a given type with their own and with each parent up to
the root. `./run classes` reads the parents from those compares: 862 classes, no contradictions, 704 of the 829 type checks
found in a vtable. The classes have no names in the game, so they are listed by the address of their type object.

- `0x1cab338`: the root.
- `0x1cab3e8`: actors, 591 classes below it. `0x1cab400`, below that, has 312: enemies (the name is ours). Each of the 45 copies
  of `Enemy::load` is called from one function; 18 of those callers can be traced to a class, all in this branch, always
  virtual function 4 of the class.
- `0x1cab328`: the other half, 267 classes. `0x1cae060` has 85 direct children of one kind.

## Range 0xd80000 to 0xfa0000 (worker late)

Found from strings, tables and callers. Class names are guesses unless they come from a string in the game.

| Range | What it is |
|---|---|
| 0xd80000-0xde9000 | The player: his actions and states (hookshot, boomerang, bottle, push, pull, fishing, guard, ladder, magic powder, shovel, swim, sword, talk, warp) |
| 0xdec000-0xdf2000 | The raft ride |
| 0xdf3000-0xdf7000 | Play reports (LevelName, SaveId, FishKind, Panel) |
| 0xdf9000-0xe08000 | Save data and save files (`save:\savedata0.bin`) |
| 0xe09000-0xe3f000 | Mixed game objects and events: fisherman, crystal switch, event flow, pick-ups, animation helpers |
| 0xe40000-0xe54000 | Effect, sound and material clips; loading of environments |
| 0xe5a000-0xe6b000 | Base of the user interface parts; screens for choosing, copying and deleting files |
| 0xe6c000-0xef0000 | Screens by layout file (Cm_Dlg, Dg_DgnMap, Gm_Event, Gm_Map, Gm_GameOver, Cm_HUD, Gm_Item, Gm_Memory); manager at 0xecc6e0; loading of ui/*.arc and fonts at 0xed2000-0xed8000 |
| 0xef0000-0xf33000 | Chamber Dungeon menus, amiibo, Pd_* layouts |
| 0xf34000-0xf7a000 | The parts of the user interface: 97 classes, vtables 0x1c27338-0x1c2fa70 |
| 0xf7b000-0xf9ffff | More screens and helpers (setMessage 0xf8c980) |

### User interface parts

- `ui::Part` (include/ui/Part.h, 0x78 bytes) is the base. Each class has an `initialize` that looks up its panes by name.
- `per::TableMachine<Owner, N>` runs the steps of a screen (include/ui/Steps.h, include/actor/StateTable.h).
- `ui::Manager::find<T>()` finds an open screen by its type and returns a shared_ptr. `Locked<T>` holds it (include/ui/Manager.h).
- `ui::pads()` gives the pads. It reads PlayerManager +0x518 (include/ui/Pad.h).
- The "makers" build a part from the name of a layout file (include/ui/LayoutPart.h, src/families/late/ui_makers.cpp).

## Sound library, upper half (`src/sdk/atk_*`, 0x10dfde0 to 0x1108000)
NintendoWare Atk 8.2.0, no profile, no rows. Names follow older libraries of the family where the data has none.
- `SoundArchiveFile` / `SoundArchiveFileReader`: the tables of the sound archive (ids with the type in the top byte, strings, players, groups). `SoundArchive` is the interface over them, `FsSoundArchive` reads from a file.
- `BasicSound` (0x210 bytes): what all sounds share. Owners at 8 to 0x38, ambient values 0x40, actor values 0xa0, fades 0xbc, state 0xfc, volume 0x140, mix 0x150 to 0x1c0, list links 0x1d8, 0x1e0, 0x1f0, 0x200. It sends commands to `driver::BasicSoundPlayer` in the sound thread.
- `SoundPlayer` (0x88 bytes): limits and sorts the sounds by priority. `ExternalSoundPlayer`: the same for a `SoundActor`.
- `SoundArchivePlayer` starts a sound: it reads the archive (`StartInfoReader`: the archive's values with the program's own over them), asks a `SoundPlayer` for room and hands over to one of the runtimes (sequence, stream, wave, advanced wave). `SoundArchiveManager` holds the main archive and the added ones.
- `SoundSystem` (statics only): memory for the whole library, start and stop of the threads. `HardwareManager` (one instance, 0xa70 bytes): the audio renderer, submixes, final mix, device sink, output mode and volumes. `BiquadFilter.h`: ten filter classes with their coefficient tables.
- `detail::FileManager` loads files and single waves; `SoundDataManager` keeps an address per file, `SoundArchiveLoader` the nine files of one sound. `DisposeCallbackManager` tells every owner when data goes away.
- Files: "FWAV" one wave (`WaveFile`, `DspAdpcmFile` for the plain ADPCM header), "FWAR" many waves (blocks 0x6800, 0x6801; the table "FWAT" for waves loaded one by one), "FBNK" instruments (key region, velocity region, wave id), "FSEQ" sequence with labels, "FWSD" wave sounds.
- `AdvancedWaveSound`: up to eight tracks of clips, each clip starts a channel at its own time.
- `Sound3DManager`, `Sound3DListener`, `Sound3DActor`, `Sound3DEngine`, `Sound3DCalculator`: position, listeners, volume, pan and pitch.
- `SoundArchiveManager`: the main archive and the added ones, by name.
- Sequence sound: `SequenceSoundPlayer` holds up to 16 `SequenceTrack`s, `MmlParser` reads the commands of "FSEQ" and `Bank` finds the wave of a note. The variables are `volatile s16`: 16 of the sequence, 16 global ones, 16 of each track.
- Stream sound: `StreamSoundPlayer` (0x11a28 bytes, 16 channels, 8 tracks, up to 32 blocks) plays a ring of blocks. `StreamSoundLoader` (0x3640 bytes) reads them in the task thread and reports by command (`StreamSoundLoadHeaderCommand`, `StreamSoundLoadDataCommand`). `StreamSoundRegion` is the part that plays now, with a callback that picks the next one. "FSTM" is the file (`StreamSoundFile`), "FSTP" the first blocks kept in memory (`StreamSoundPrefetchFile`). Opus files go through `IStreamDataDecoder`.
- Commands: the game thread writes a `Command` into the ring memory of a `CommandManager` and sends the list, the sound thread runs it (`DriverCommand` for the players and voices). A command knows its tag, so the memory comes back when it is done.
- `SoundThread` runs the callbacks once per audio frame: players first, then the voices, and measures them in three buffers in turn.
- `SoundArchivePlayer` keeps in a flag whether the hooks of a sound tool are off for the sound that starts. The game holds this flag in memory only.
