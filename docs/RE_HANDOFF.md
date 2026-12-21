# TH128 reconstruction handoff

## Resume safely

Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
and [linked acceptance](LINKED_ORACLE.md). Use the original Japanese TH12.8
v1.00a at `resources/th128.exe`, VC10 RTM, and the [TH128-local environment](SHARED_TOOLS.md).
Check the [private workspace note](../.analysis/HANDOFF.md), if present, for
pending edits, workers and retained controls. A fresh clone does not carry
any of that private material. Preserve dirty work and check for live builders.

Before target-dependent work:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use [generated progress](PROGRESS.md) and [the exact ledger](../config/matches.csv)
for accepted status, [recipes](../config/match-units.toml) for build inputs and
[the knowledge base](KNOWLEDGE_BASE.md) for prior experiments. Accepted exact
codegen, a current local receipt, and native product/runtime closure are
separate. The reconstructed Windows product has not been linked or runtime-tested.

## Start here: Title Music Room

`title-music-room-update` (`0x0044E9A0`, [source](../src/TitleMusicRoom.cpp))
is **2,480 B / 62 of 87 fields positioned / 40 ordered calls**. The `0x24`
frame, 116 B state-0 transition tail, complete states 1 and 3, and the four
switch destinations match in place. Strict replay rejects 25 displaced
initialization fields. State 2 has all 44 fields positioned and 27 ordinary
differences (stack homes and the order of two Move setup instructions).

```bash
scripts/repo-python scripts/compare-linked-function.py --unit title-music-room-update
```

If the receipt is missing or stale, cold-build just that unit with
`scripts/repo-python scripts/build-match-unit.py --unit title-music-room-update`.
Do not treat the expected field-map rejection as a receipt/build failure.

- Preserve the [reset, scroll and positioned windows](KNOWLEDGE_BASE.md#store-order-and-a-guarded-scroll-loop-position-every-state-2-field).
  The private [three-leaf clamp](KNOWLEDGE_BASE.md#the-three-leaf-clamp-recovers-the-music-rooms-first-seven-calls-but-shifts-the-rest)
  places the first seven calls, but delays later states by eight bytes. Use
  that prefix to isolate the second clamp and label loop; do not replace
  the maintained owner wholesale. Vertical `FIADD` and shared cursor/ID
  homes are still unresolved.
- The target `OpenPath` reads three stack arguments; Music Room's current
  link passes the filename in EAX. Five real extra readers were neutral.
  The [accepted replay-reader context](KNOWLEDGE_BASE.md#replay-loader-recovered-494b-exact-with-shared-reader-binding-2026-12-02)
  is distinct from the Music Room graph. Do not assume a correct call-site
  position implies the correct argument lane or qualify the provider itself.
- On a `src/TitleMusicRoom.cpp` change, compare the full frontier and
  replay the exact `title-frame-callback`, `title-help-page`,
  `title-option-labels`, `title-key-labels`, and `title-refresh-route-display`.
  Both latest source checkpoints passed that five-unit cold scope.

## Other substantial frontiers

These are last measured recipe diagnostics, not new exact claims. The unit
ID in each row can be passed to `compare-linked-function.py --unit`.

| Unit | Last measurement | Next useful gap |
| --- | --- | --- |
| `gui-dialog-execute-script` | 6,204 B; all 322 fields and 44 destinations; 74 ordinary differences | Separate `0x11` global font-flag lanes from local speaker/effect picks; preserve portrait factory ABI and ranked `IDIV`. |
| `gui-calc` | 5,412/5,438 B; 85 fields emitted, 52/87 positioned | Restore both fallback manager reads without breaking the clock pairs or `+0xC75` teardown. |
| `ecl-run-main` | 7,141/7,453 B; 180 emitted fields | Recover local alignment through real scheduler inputs. The private aligned reader kept 36 wrong SIB bytes. |
| `scene-script-execute` | 2,912/3,056 B; 88 fields, both tables accounted for | Shared transition resets and local `0xA0` frame. Preserve the camera world-VM guard and rebased shake arm. |
| `stage-fog-step` | Standalone 735 B; 16 positioned fields, 16 ordinary differences | Isolate first-channel mode 7 and mode 17 scheduling. Scene-linked view is distinct (733 B). |
| `card-effect-manager-update` | 4,540 B; 51/177 positioned; all 67 calls ordered | Bullet cursor latch +6 B and laser alignment +7 B; preserve the 339 B query grid and HUD/expiry tails. |
| `item-manager-calc` | 2,824 B; 111/113 fields, 41 positioned | Separate score calls and recover signed division without moving the VM/age tail or `0x5C` frame. |
| `enemy-item-create` | 830/834 B; 15/16 positioned | Remaining frame and final color/return register lanes. The actual velocity provider matters to callers. |
| `pause-menu-tick` | 3,572 B; 161/180 positioned, 15/17 destinations | Real `SaveReplay` ABI; preview and state-6/8 placement. The 180-position external declaration is private only. |
| `pause-result-game-over` / `pause-result-stage-clear` | 3,232/3,324 B, 12/177 positioned; 2,952/2,976 B, 45/144 positioned | GameOver's entry/name editor bound and StageClear's child/reopen/cancel; preserve EH and the StageClear choice prefix. |
| `ending-script-run` | 1,696 B; 66/88 positioned, 17/18 destinations | Wait-5 manager lane and wait-6 +1 B; preserve `IDIV` and the two live line-ID samples. |
| `title-main-menu` | 2,820/2,816 B; 80/118 positioned | Case-4 cursor lifetime, timer/null handoff and common exit. |

Useful scope reminders:

- GUI Calc and the executor are reciprocal comparison neighbors. Protect the
  exact `gui-dialog-result-screen`. The exact 210 B sprite renderer does not
  qualify the two text writers; changes to the writers/formatter can affect
  title, ending, card and GUI consumers.
- SceneScript has one recipe; `src/StageInterp.cpp` is shared. ECL's scheduler
  evidence includes the exact `spt-test-update` and `debug-menu-update`, not
  the separate Spt file worker. Derive ECL support consumers before editing.
- `enemy-drop-emit` is exact (**431 B / 25 fields**) with the real item and
  velocity providers; include it on either provider change. The CardEffect
  manager/polar family also has reciprocal `freeze-pulse-update` and
  `enemy-world-animation-create` exact peers. See the private note for
  Item Calc and enemy-death comparison neighbors.
- For Pause Tick and result-menu changes, protect the exact frame callback
  and compare both result owners in the shared result link. The title
  mode-15 replay caller is private only. `replay-manager-dtor` is independently
  exact; the real destructor's ESI input does not fix the result owner.
- `anm-vm-update-frame` is accepted (**13,604 B / 460 fields**, both tables).
  Recover only its own recipe if the cached receipt is missing; do not
  reopen it based on stale notes about unrelated ANM texture helpers.

## Storage and recovery

**Never run `git clean -fdx`.** Preserve the target, `.tools/` (including the
isolated Wine prefix), `ghidra-project/`, unique drafts and private evidence.
`build/match-linked/` and `build/match/` are rebuildable caches, not the
ledger. Old scratch logs or documentation may outlive their EXE/MAP/PDB/OBJ
families. Rebuild only the selected recipe or its original probe, not the
whole cache, and never substitute an image or compiler from another game.

`replay-exact-units.py --source` selects primary owners only. Inspect actual
support inputs in `config/match-units.toml` and name affected consumers with
`--unit`. Documentation/knowledge changes need diff review only. See
[architecture](ARCHITECTURE.md) and [historical checkpoints](RE_CHECKPOINT_NOTES.md)
for other owners and prior results.
