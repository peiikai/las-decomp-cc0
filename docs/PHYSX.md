# PhysX

The game contains PhysX 3.4.0, at about 0x1180000 to 0x1430000. NVIDIA's public source (repository
`NVIDIAGameWorks/PhysX-3.4`, tag `v3.4.2-bsd`, BSD licence) is in `external/PhysX-3.4`, source folders only.

## Build settings

clang **5.0.1** for most of the library, not the game's compiler, so it was probably built separately. The flags that matter:

| Flag | How we know |
|---|---|
| `-O3` | `-O2` matches little more than half as much |
| `-fstrict-aliasing` | large increase in matches |
| `-mno-implicit-float` | large increase in matches |
| `-fexceptions` | the largest single gain; cleanup code such as `_Unwind_Resume` is present throughout |
| `-g` | debug markers change how the compiler assigns floating-point registers; the largest functions only match with it |
| no `-fvisibility=hidden` | global variables are reached through the import table |
| `-fno-builtin` | `memset` is called like any other function, with the value -1 instead of 255 |
| `-funwind-tables` | keeps the frame setup at the start of each function |
| release build (`PX_CHECKED=0`) | the messages of the checked build are not in the game |

### Three libraries use an older compiler

PhysXCooking, PhysXCharacterKinematic and PhysXExtensions (0x12a4000 to 0x12b4000 and 0x1398000 to 0x13cc000) were built
with clang **4.0.0**, with the same flags. Their functions start on 4-byte boundaries instead of 16. With 4.0.0, the
confirmed code in Cooking went from 8 KB to 86 KB. `tools/physx.py` picks the compiler per library.

These three libraries keep their own copies of shared template functions, so one symbol can have two addresses, one per
compiler. PhysXCooking also needs `-DPX_COOKING`, as in NVIDIA's makefiles.

Clang 6.0.0, 7.0.0, other CPU models and size optimisation were tested and are worse.

NVIDIA did not publish the Switch headers. Our stand-ins in `include/physx_compat` reuse the Unix versions.

## Workflow

```
./run physx build           compile everything
./run physx scan            find it in the game, write config/physx.csv
./run pverify               check the result independently
./run pround                build, scan and verify in one go; lists functions lost and gained
./run gaps 100              what is still missing, largest first
./run arank 400             closest misses
./run adiff <addr>          structural diff of one function
./run vary <file> <symbol part> <addr> <n>   try n versions of a passage, chosen with #if VARY == k
./run neardiff              what the closest misses have in common
./run pdiff <symbol> <addr> one function side by side
./run layout <file> <class> member offsets of a class
```

A difference such as `ldr 0x48 -> 0x40` means a member sits 8 bytes lower in the game. `layout` shows which members come
before it. After editing the source, save the changes:

```
git -C external/PhysX-3.4 diff > patches/physx-3.4.0.patch
```

### Statuses in `config/physx.csv`

- **confirmed**: the code is identical, the name is unique or reached from another confirmed function, and all calls and
  data agree. Only these count as progress.
- **ambiguous**: the code is identical, but several identical template functions fit, so the name is uncertain.
  A vtable whose address is known from a confirmed function names the functions in its slots, if every slot agrees.
- **rejected**: the code has the same shape but uses a different constant, string or function.

`./run pverify shuffle` swaps addresses on purpose and must report many conflicts. It shows that the check works.

## Differences between 3.4.0 and 3.4.2

All changes are in `patches/physx-3.4.0.patch`. "Exact" means the class size and offsets agree with the game. The function
bodies we had to rewrite are guesses until they match.

| Part | In 3.4.0 | State |
|---|---|---|
| `PxSceneDesc` | no pair filtering modes, `solverOffsetSlop`, `sceneQueryUpdateMode` or `maxBiasCoefficient` | exact |
| `PxScene`, `NpScene` | no `sceneQueriesUpdate`, `checkQueries`, `fetchQueries` or update mode | exact |
| `NpSceneQueries` | no separate tasks for updating scene queries | exact |
| `Sq::SceneQueryManager` | no `mPrunerNeedsUpdating`; `flushUpdates` always takes the lock | exact |
| `Sc::ActorSim` | no `mNumElements` counter | exact |
| `Sc::Scene` | no pair filtering modes, no `mPostBroadPhaseCont` task | exact |
| `Dy::Context` | no `mSolverOffsetSlop` or `mMaxBiasCoefficient` | exact |
| `Dy::CorrelationBuffer` | no patch bounds; `growPatches` never rebuilds a patch with two anchors | exact |
| `PxsCCDPair` | no `mMaxImpulse` | exact |
| `PxSolverConstraintDesc` | different member order | exact |
| `Bp::BroadPhasePair` | 16 bytes, with `mUserData`; reported pairs are 24 bytes and add `mHandle` | exact |
| `MBP`, `MBP_PairManager` | different member order; groups and objects are passed as arguments | exact |
| Broad-phase filtering | compared groups only, no table of types | exact |
| `Sc::Scene` | no `mUseGpuRigidBodies` | exact |
| `ScBeforeSolverTask` | an extra `PxU64` context ID | exact |

### Broad phase and simulation

- Most of the tasks after the broad phase did not exist: the work ran in one go inside `postBroadPhase`, and shape bounds,
  kinematic updates and island insertion were plain serial loops.
- `BroadPhaseSap::batchCreate` copied and sorted all new boxes, then called one `performBoxPruning`. `singleThreadedUpdate`
  and `resizeBuffers` were not virtual.
- Overlaps were passed around with the list of `BroadPhasePair`; each interaction was stored in its pair's `mUserData`.
  Markers and shape interactions were not registered in the pair map of `NPhaseCore`.
- Several tasks took 256 shapes or bodies each, whatever the shapes cost.
- `Sc::ConstraintSim::visualize` always asked for both frames and limits.
- `RigidSim`, `BodySim` and `ShapeSim` had fewer special cases: no group update when switching to kinematic or dynamic, no
  marking of shapes for bounds synchronisation.

### Solver, collision detection and islands

- The array of largest impulses per contact is optional, and the block solver point has no `maxContactImpulse` (96 bytes).
- `startTasks` fills the body arrays while walking the islands, with no sort for enhanced determinism.
- Articulation contacts use -t1 instead of -t0 in one place (a bug fixed later).
- Continuous collision: 16-bit island labels, no islands for kinematic or static bodies. A pair with its response disabled
  still advances both bodies.
- `copyBuffers` gives no overflow warnings and does not align the force block.
- Mesh contacts have no edge cache or deferred contacts, except for convex shapes. Margins ignore the length scale, except in
  convex against mesh or heightfield.
- Heightfield tracing clamps both ends to the cell range. Mesh files are written one element at a time.
- `Cm::visualizeDoubleCone` uses `sin` where 3.4.2 uses `tan`. `visualizeLinearLimit` drew its arrow wrongly.

### Geometry and cooking

- PCM: the mesh generator has no edge cache, deferred contacts or silhouette flag; sphere against mesh adds contacts at once. Margins
  ignore the tolerance length except for convex against mesh and heightfield. The sphere-sphere contact point is midway between surfaces.
- EPA takes a lower and an upper bound, builds triangles from the shorter edge, flips the normal by the shape centres, and does not
  test for edge buffer overflow. `ConvexV::setMargin` has no clamp.
- Sweeps of spheres and capsules against triangles do not write the normal on initial overlap. CCD mesh sweeps use the previous
  rotation of shape 0. `raycast_heightField` does not inflate its bounds by 1.01.
- RTree ray tests accept `t >= -geomEpsilon`; RTree query constants are local.
- Mesh version is 14 with GPU valency and adjacency data (total first); midphase version is 1. Files are read element by element.
- QuickHull: `canMergeFaces` tests merged edges only; `checkRedundantVertices` uses `memmove`. `BigConvexData` makes two allocations.
- `createConvexMesh` has no `condition` parameter. `IDPool::processDeferredIds` pushes straight to the free list.

Open: `ConvexTraceSegmentReport::onEvent` (0x1376da0, one instruction: two stores merged), `extractHullPolygons` (0x13a0220, only the
trap instruction: the game has 0xe7ffdefe where clang 4.0 writes `brk #1`; the game has that word in 260 functions).

### API, scene queries, extensions, foundation

- `NpArticulation::setStabilizationThreshold` set the sleep threshold (a bug fixed later).
- `NpScene::visualize` draws no culling box. `PxConstraintVisualizer` has no `visualizeLine`.
- **Not from NVIDIA:** `NpShapeManager::visualize` in the game has a table of 12 colours, picked by triangle material. This
  looks like Nintendo's own debugging addition.
- `ExtendedBucketPruner` has no incremental pruner. Tree queries use a fixed stack of 256 entries.
- `PruningStructure::build` never advances its bounds pointer (a bug fixed later).
- `RevoluteJoint::getVelocity` returns the x component, not the length. Joint drawing ignores the flags.
- Bit scans use De Bruijn lookup tables. `Ps::Array` uses `memcpy`, `memset`, `memcmp` and `memmove` for simple types.
- Switch has its own mutex, thread, sync and floating-point files, and its own task dispatcher. Those are ours, in
  `PxShared/src/foundation/src/nx` and `PhysXExtensions/src/switch`; file names are guesses.

PhysXVehicle does not seem to be in the game.

PhysX passes source line numbers to its memory allocator, so they are part of the code. `#line` markers reproduce the
original numbers. `./run lines apply` adds them after a scan and `./run near 6 14 > build/near.txt`.
