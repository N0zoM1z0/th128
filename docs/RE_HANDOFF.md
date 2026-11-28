# TH128 reconstruction handoff

Prepared 2026-11-28 for the next agent. Last executable-code checkpoint:
**`c9b8ddc` — `TinyWave01` batch (10 exact functions, +263B)**.
No background job remains running. Local `main` is ahead of `origin/main`
(`3b1f79a`); no push was performed.

## Resume

1. Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md),
   [Oracles](ORACLES.md), and the relevant source/ledger rows.
   Preserve dirty/untracked work; inspect `git status --short --branch`
   and `git log -12 --oneline` before editing.
2. Before target-dependent work in a new session, run once:

   ~~~bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/verify-toolchain.py --check
   ~~~

3. Analyze through `scripts/repo-python scripts/ghidra.py` (or direct PE/Capstone
   inspection of `resources/th128.exe` via `linked_image.PEImage(path).read_address(va, sz)`).
   Ghidra boundaries/types/decompilation remain provisional hypotheses, never
   exactness evidence.
4. Keep **VC10 RTM** (`cl 16.00.30319.01`, `link 10.00.30319.01`) and `/GL`
   ownership. Run **only one Wine/VC10 build at a time** on
   `.tools/wineprefix-msvc1000`. Documentation/handoff edits need diff review
   only (`git diff --check`), not a compiler or replay.

Only use ignored `resources/th128.exe`: original Japanese v1.00a,
752,640 bytes, SHA-256
`ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
[Shared tools](SHARED_TOOLS.md) explains the isolated Factory runtime.

## Current state

[PROGRESS.md](PROGRESS.md) is generated from canonical ledgers (`scripts/repo-python scripts/progress.py`).
At `c9b8ddc`:

| Measure | Count |
| --- | ---: |
| Tracked 1.00a function candidates | 3,516 |
| Boundary reviewed / provisional | 3,452 / 64 |
| Origin review pending | 21 |
| Confirmed authored functions / bytes | 2,226 / 435,812B |
| Source-present mappings (authored / pending) | 1,476 (1,440 / 16) |
| Authored source-present exact backlog | 89 |
| **Canonical exact functions / bytes** | **1,386 / 102,986B** |
| **Canonical exact authored functions / bytes** | **1,351 / 101,591B (23.31%)** |

Remaining non-exact confirmed authored functions (`875` funcs, `334,221B`) by size bucket:

- `1–49B`: 302 funcs (`6,574B`)
- `50–99B`: 118 funcs (`8,324B`)
- `100–299B`: 190 funcs (`34,594B`)
- `300–999B`: 185 funcs (`95,105B`)
- `1000+B`: 80 funcs (`189,624B`)

`config/matches.csv` grants exact credit; `config/match-units.toml` defines
each reproducible owner context, complete extent and exhaustive address fields.
The native Windows product has not been closed or runtime-validated.

## Latest verified work

Recent commits advanced exact reconstruction across `Enemy`, `Bullet`, `Stage`,
`Gui`, `Replay`, `AnmManager`, `Help`, `Player`, `Item`, and `Util`:

| Commit | Wave / Unit | Exact units landed | Bytes |
| --- | --- | --- | ---: |
| `c9b8ddc` | `TinyWave01` | 10 functions (`0x00424A30`, `0x00461570`, `0x0041DE30`, `0x00411DE0`, `0x00442070`, `0x0045F0D0`, `0x004275F0`, `0x0045E430`, `0x00427610`, `0x0043A380`) | +263B |
| `9f3c1f6` | `SmallWave01` | `Gui::SetBossTimer` (`0x00414E10`), `ReplayHeader::Init` (`0x004425C0`) | +95B |
| `66c1fba` | `CleanWaveA` | `Bullet::StartCancel` (`0x0040BFC0`), `Stage::UpdateBgObjects` (`0x00405260`), `BgScript::JumpToLabel` (`0x004061E0`) | +388B |
| `4ffed7a` | `EnemySpawn` | `EnemyManager::SpawnEnemy` (`0x00414FF0`, with jump-table + trailing byte-index `data_spans`) | +636B |
| `3b1f79a` | `EnemyGetFloatVar` | `Enemy::GetFloatVar` (`0x0041D2C0`, large switch + jump table) | +2,392B |
| `fb7f377` | `ItemWave1` | `ItemManager::~ItemManager` (`0x00428430`, `/EHsc`) | +203B |
| `8c8cb69` | `AnmWave3` | `AnmManager::DrawFilledCircle` (`0x00462A00`) | +396B |

See [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md#vc10-ltcg-large-function--batch-findings-2026-11-28)
for the reusable VC10 LTCG codegen patterns and probe idioms from these waves.

## Roadmap: large-function-first strategy

Small functions (`< 300B`, 610 funcs) account for only `49,492B` (`14.8%`) of
the remaining `334,221B` authored backlog, whereas **`>= 1,000B` (80 funcs)
account for `189,624B` (`56.7%`)** and `300–999B` (185 funcs) account for
`95,105B` (`28.5%`). Among the 80 remaining `>= 1,000B` functions, **only 1 uses
`fsincos`** (`1,171B`) and **only 2 use C++ EH** (`0x00417FF0` and `0x004055F0`);
the other 78 are plain non-EH C++.

### Phase 1 — Low-call high-yield large functions (`>= 1,700B`, `calls <= 41`)

Tackle one function per isolated TU (`src/<Fn>.cpp` + `probes/<fn>-context.cpp`)
so LTCG interprocedural register noise stays minimal. Pre-dumped Ghidra
decompilations for most of these are already on disk in
`.analysis/phase1-decomp.txt` and `.analysis/clean-wave1.txt`:

| Address | Size | Calls | Status / Notes |
| --- | ---: | ---: | --- |
| `0x0041D2C0` | 2,392B | 11 | **DONE (`3b1f79a`, `Enemy::GetFloatVar`)** |
| `0x00401AD0` | 2,296B | 12 | **Near-exact WIP** (`src/AsciiDrawString.cpp`): exact size, only 3 `fmul st(2)` vs `fmul [ebx+0x120]` diffs (21B) |
| `0x004091F0` | 2,196B | 16 | **Near-exact WIP** (`src/BulletShootOne.cpp`): exact size, 97.1% match, all 16 calls aligned at constant -2B |
| `0x0042AC10` | 1,734B | 12 | **Near-exact WIP** (`src/LaserRunEx.cpp`): 391/386 ins, `/GS` + `and esp, -8` matched; only `xor edi, edi` vs `mov edi, 1` hoisting |
| `0x00422680` | 1,750B | 20 | **WIP** (`src/GuiDrawHudText.cpp`): 1,738/1,750B (-12B, `Alpha()` DSE before `0xFFC0FFC0U`) |
| `0x0044A440` | 3,951B | 14 | **WIP** (`src/TitleScoreDisplay.cpp`): needs `/O2` loop non-inlining tuning |
| `0x004645F0` | 1,774B | 6 | `AnmHelpers::FillTransparentTextureColors` (existing frontier in `src/AnmTextureLoading.cpp`) |
| `0x00460270` | 1,868B | 12 | `AnmDraw` band, low-call non-EH (decompiled in `.analysis/phase1-decomp.txt`) |
| `0x0042C180` | 1,773B | 17 | `Laser`/`Stage` band, low-call non-EH (decompiled in `.analysis/phase1-decomp.txt`) |
| `0x00409A90` | 3,680B | 31 | `Bullet` band, non-EH |
| `0x004210B0` | 5,438B | 41 | `Gui` band, non-EH |

### Phase 2 — Close existing large/medium frontiers in `config/match-units.toml` (`~50 KB` already written)

Close large non-`fsincos` functions that already have C++ source in `src/`
before writing new code from scratch:

- `0x0045E920` (1,532B) & `0x00461B00` (1,392B) — `src/AnmDraw.cpp`
- `0x0040DD70` (1,496B) & `0x0040E350` (398B) — `src/CardInfActions.cpp`
- `0x00427CD0` (1,184B) — `src/HelpInf.cpp`
- `0x00424B80` (1,072B) — `src/PopupNotifications.cpp`
- `0x0045F110` (1,209B) & `0x0045F610` (1,020B) — `src/AnmVmView.cpp`
- `0x00465770` (1,000B) — `src/AnmFinalization.cpp`
- `0x004519C0` (817B), `0x00452840` (696B), `0x00452B00` (584B) — `src/TextTexture.cpp`
- `0x00454940` (653B) — `src/SupervisorPresent.cpp` (`supervisor-present-adaptive`: **2B diff** at offsets 90/92, `and edx, eax` vs `and eax, edx`)
- `0x004631A0` (764B) & `0x004634A0` (561B) — `src/AnmVmEffects.cpp`
- `0x004703F0` (538B) — `src/EclResource.cpp`; `0x00450860` (443B) — `src/Lzss.cpp`; `0x0044F9A0` (384B) — `src/PbgArchive.cpp`

### Phase 3 — The three mega-VM opcode dispatchers (`39,841B` = `9.1%` of the game)

Align opcode `switch` cases incrementally (verify jump-table shape, stack frame
size, and per-case byte counts via Capstone):

1. `0x00459D90` `AnmVm::Update` (**13,604B**, 289 calls) — closest to exact
   (already in `src/AnmVmScript.cpp`, ~84B off).
2. `0x0046E100` `EclVm::Run` (**7,453B**, 116 calls) — WIP already on disk in
   `src/EclVmRun.cpp`.
3. `0x00417FF0` Enemy ECL opcode dispatcher (**18,784B**, 535 calls, `/EHsc`) —
   tackle after the first two VM dispatchers and `Enemy` struct layout stabilize.

### Phase 4 — Subsystem-ordered sweep of remaining `>= 1,000B` and `300–999B` (largest first)

Clear remaining `1,000B+` and `300–999B` functions subsystem-by-subsystem,
pulling in small callees only when needed to settle a large caller's ABI/layout:

1. `0x428000..0x42FFFF` (Laser / Item / Stage — 13 funcs `>= 1KB`, 20.0 KB)
2. `0x444000..0x44FFFF` (Title / Score / Replay — 12 funcs `>= 1KB`, 26.0 KB)
3. `0x434000..0x43FFFF` (Player / Pause / GameManager — 11 funcs `>= 1KB`, 22.9 KB)
4. `0x404000..0x40FFFF` (Bullet / Ice / Card — 9 funcs `>= 1KB`, 20.8 KB)

### High-yield near-exact WIPs already on disk (ready to finish)

- `src/EnemyCtor.cpp` (`0x00415A70`, **1,091B**): **1,091/1,091B, 98.7% match** —
  only a 3-instruction scheduling window at `+176..+19c` (`push 0x34`, `lea edi`,
  `push ebx` vs `fst [esi+0x1298..0x12a4]`).
- `src/LaserCurveHitbox.cpp` (`0x00431AF0`, **688B**): **195/196 instructions** —
  only `LchSpawnItem` `ecx`/`eax` register swap + `np` stack offset (`-0x110` vs `-0x11c`).
- `src/SurfaceBlit.cpp` (`0x00452310`, **645B**): **235/233 instructions** —
  only `case 0x1A` `or [edi], dl` vs `or bl, dl` register pressure.
- `src/EnemyCheckInterrupts.cpp` (`0x0041DEA0`, **536B**): `+000..+0ef` and
  `+170..+217` 100% identical; only `idiv esi` (`0x3c`) vs magic multiply at `+0ff`.
- `src/CleanWaveB.cpp` (`0x00410500` **138B** `CwbEffectUnlink` exact size 48/48 ins;
  `0x00413650` **116B** `CwbEnemyUpdateFrame` exact size 39/39 ins).

### Per-unit exact banking sequence

1. Build & diff in one command (remember: **only one Wine/VC10 build at a time**).
   For small/medium batches, pack 10–25 functions into one shared `output_dir`
   with `/Ob1` so one ~20s Wine build compiles the whole batch.
2. Append `[units.<unit_id>]` to `config/match-units.toml` from `source.exe` +
   `source.map`. If a switch has a trailing byte-index table, put only the byte
   table in `data_spans` (never overlap PE `DIR32` jump-table relocations).
3. Record non-exact source mapping **before** running `compare-linked-function.py`:
   ~~~bash
   scripts/repo-python scripts/record-source.py <unit_id> \
     --module <Module> --convention <conv> --signature "<sig>" \
     --boundary target-exact --notes "<notes>"
   ~~~
4. Run targeted cold build + exact comparison (never full cold replay). For a
   multi-unit TU sharing one `output_dir`, build once and compare each unit:
   ~~~bash
   scripts/repo-python scripts/build-match-unit.py --unit <first_unit>
   scripts/repo-python scripts/compare-linked-function.py --unit <u1>
   scripts/repo-python scripts/compare-linked-function.py --unit <u2>
   ~~~
   (For a single unit, `scripts/repo-python scripts/replay-exact-units.py --unit <unit_id>`
   builds and compares in one step.)
5. Re-run `record-source.py` with `--exact "linked-pe-exact"`, then run:
   ~~~bash
   scripts/repo-python scripts/progress.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   ~~~
6. Stage all 6 tracking files (`config/match-units.toml`,
   `config/function-boundaries.csv`, `config/functions.csv`,
   `config/implemented.csv`, `config/matches.csv`,
   `config/reccmp-functions.csv`) plus `docs/PROGRESS.md`,
   `resources/progress.svg`, and the unit's `src/` + `probes/` files.
   Finish with `git diff --cached --check` and commit.

## Preserved dirty / untracked WIP & cleaned storage

- **Storage cleaned (2026-11-28):** Ephemeral build outputs in `build/` (~15 MB,
  342 files), `scripts/__pycache__/`, and 4 stale/empty dumps in `.analysis/`
  (`fn-44a440-decomp.txt`, `clean-batch-n-disasm.txt`, `eh-batch-f-disasm.txt`,
  `small-wave01.asm`) were removed. `resources/th128.exe`,
  `.tools/wineprefix-msvc1000`, `ghidra-project/`, `.analysis/architecture/`,
  `.analysis/factory-runtime/`, and all files referenced by `docs/*.md` are intact.
- **Preserved WIP on disk** (do not run `git clean -fdx`):
  - Tracked modified WIP (pre-existing): `src/EclVmRun.hpp`, `src/EclVmRun.cpp`,
    `probes/ecl-vm-run-context.cpp`.
  - Untracked near-exact large/medium WIPs: `EnemyCtor`, `AsciiDrawString`,
    `BulletShootOne`, `LaserRunEx`, `LaserCurveHitbox`, `SurfaceBlit`,
    `EnemyCheckInterrupts`, `GuiDrawHudText`, `TitleScoreDisplay`, `CleanWaveB`.
  - Untracked earlier WIP waves: `AnmMgrWave1`, `AnmWave4`, `ReplayWave1`,
    `ScoreWave1`, `CleanMedWave1/2`, `EngineWave1C/D`, `TextTextureWave`,
    `SupervisorFrameWave`, `AnmDrawLeafWave1`, `EhBatchD/E/G/H`, plus earlier
    scratch waves.
  - Active pre-dumped decompilations & disassemblies kept in `.analysis/`:
    `phase1-decomp.txt`, `clean-wave1.txt`, `anm-mgr-wave1-disasm.txt`,
    `anm-wave4-disasm.txt`, `replay-wave1-disasm.txt`, `score-wave1-disasm.txt`,
    `laser-wave1-disasm.txt`.

## References

- Historical checkpoint archive: [RE_CHECKPOINT_NOTES.md](RE_CHECKPOINT_NOTES.md)
- Compiler/target findings and falsified hypotheses: [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md)
- Linked Oracle contract: [LINKED_ORACLE.md](LINKED_ORACLE.md)
