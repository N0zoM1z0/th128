# TH128 reconstruction handoff

The project is not 100% exact and does not yet produce a verified native game.
Use [PROGRESS.md](PROGRESS.md) for canonical totals. A source mapping, a private
byte match, or an exact caller does not certify a callee or the executable.

## Recover the session

1. Read [AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), [Oracles](ORACLES.md),
   and [shared tools](SHARED_TOOLS.md). Check `git status --short --branch`,
   `git log -8 --oneline`, and `git rev-list --left-right --count origin/main...HEAD`.
   `origin/main` is a local remote-tracking ref, not proof of current remote state.
2. Preserve the dirty `probes/ecl-vm-run-context.cpp` and the existing untracked
   source/probe drafts. The replay-save draft from this session was moved out
   of `src/` to `.analysis/owner-44e9a0/replay-select/handoff/`, with its one-line
   caller patch. The tracked title source is back at its cold-verified state.
3. Before target-dependent work, run once:

   ```bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/verify-toolchain.py --check
   ```

Use only the original Japanese TH12.8 v1.00a `resources/th128.exe`, 752,640 bytes,
SHA-256 `ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`.
Use VC10 RTM (`cl 16.00.30319.01`, `link 10.00.30319.01`), preserve `/GL`,
and query through `scripts/ghidra.py`. Run heavy jobs serially with
`taskset -c 0 nice -n 10`; Ghidra's configured heap is 768 MiB.

## Where to resume

All sizes are candidate/target unless noted. Only canonical exact results
belong in `config/matches.csv`.

| Owner | Current evidence and next useful step |
| --- | --- |
| Enemy extension ECL `0x00417FF0` | **18,688/18,784B**; frame `0x450/0x470`. `0x105` shares the HP-store tail and has all four call offsets; physical order and stack slot still differ. `0x204` has all five getter offsets. The live free-list provider matches its 45B body, but the restart in `0x265` still inlines. The 374B dialog retirement owner, 28B packet constructor and 11B hook pass. The adjacent box query `0x004179C0` passes **613B / 14 fields**. The retirement peer `0x00417800` is **440/440B** privately, with 11 ordinary differences. `.analysis/enemy-extension-opcodes/NEXT.md` |
| Curve laser initialization `0x0042F100` | **1,564/1,570B** in the maintained live factory link, 28 fields and 19 callsites, but only six matching field positions/types. Compare the private `head-and-tick` result and continue the head-record/timer and sample-loop schedules. `.analysis/enemy-extension-opcodes/laser-factory/curve-owner/vm-tuning-canonical/measure.log` |
| Curve frame `0x0042F7F0`, selector `0x004304F0`, EX `0x004308D0` | **1,519/1,411B**, **116/118B**, and **2,036/1,976B**. Keep the adjacent-record EX load; work on the node-setup live ranges and private sampler ABI. The slot-8 box-split draft is **953/1,065B** with the real type-2 construction path, not yet in the vtable. See `live-update/lookahead-canonical/replay.log` and `live-update/split-direct.log` under the curve owner. |
| ANM interpreter `0x00459D90` | **13,768/13,604B**, 434/436 fields. The real allocator (200B) and reuse reset (345B) now match both independently and in this mixed-profile link. The child-spawn draft is **274/266B**; resolve the registration ABIs. The affected exact units passed scoped replay; see `.analysis/enemy-extension-opcodes/anm-allocate-live/reset-scoped-cold.log`. Continue in `.analysis/anm-interpreter-dispatch/allocate-runtime/`. |
| Generic ECL runner `0x0046E100` | **7,109/7,453B**, 180/180 fields but mismatched layout. `CallSub` is **698/677B**; keep the independently exact async allocator ABI. The shared scalar provider `0x0040CCF0` has a **333/332B** private trial; unify its ANM, ECL and bullet callers before promotion. `.analysis/ecl-run-continuation/NEXT.md` |
| Bullet EX `0x00409A90` and frame `0x00408640` | Canonical EX **3,808/3,680B**, 84/85; private live scalar-reset context **3,804B**. Private frame **1,812/1,804B**, 63/63. Delay edge is exact independently. Move-to has a 409B private zero-diff trial, but the genuine title-registration link emits 383B. Do not force an address escape to accept it. `.analysis/bullet-ex-dispatch/NEXT.md`, `.analysis/owner-44e9a0/NEXT.md` |
| Title frame `0x00445770` and Music Room `0x0044E9A0` | **1,180/1,180B**, 97/97 fields but only 23 matching offset/type pairs; Music Room **2,356/2,480B**, 86/87. The 10B title callback is exact. Latest cold results: `.analysis/owner-44e9a0/title-entry/bgm-canonical.log`. |
| Title replay-save mode `0x0044DF00` | Private **1,400/1,480B**, 71/75 fields. Preview factory `0x004410F0` **196/177B**; existing replay destructor view `0x00440E80` **373/373B**, 37/38 fields, nonexact. Continue the genuine replay lifetime and input-read paths. `.analysis/owner-44e9a0/replay-select/NEXT.md` |

For title work, check the retained receipt first (no compile):

```bash
scripts/repo-python scripts/compare-linked-function.py --unit title-frame-callback
```

After changing title inputs, replay that exact adapter and build the two
frontiers separately. `compare-linked-function.py --unit NAME` emits JSON by
default; it does not take `--json`. `replay-exact-units.py --source` selects
primary exact owners, not every consumer. Check `config/match-units.toml` and
linked receipts for support/header consumers, and cold-replay the affected
scope only. See [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for other frontiers and
historical diagnostics; its dated measurements are not current receipts. For
older focused replay selectors, see `git show 35eb735:docs/RE_HANDOFF.md`.

## Storage and local evidence

The handoff cleanup removed **475** generated `.obj`, `.exe`, `.map`, and
`.pdb` files from `build/wip/`, reclaiming about **47.5 MiB** allocated.
Experiment sources, logs, disassembly, JSON, recipes, and `.analysis/archive/`
were retained. The latest replay-save context and the three WIP directories
needed for the combined bullet/Music Room trial were retained. A private
recipe that references a removed object must rebuild that producer; old
receipts or JSON alone cannot certify missing code. The cleanup manifest and
canonical-cache hashes are in `.analysis/owner-44e9a0/replay-select/handoff/`.

The canonical `build/match/` and `build/match-linked/` caches were unchanged.
For caches missing before this cleanup, inspect `.analysis/archive/` or
rebuild the specific unit. The target, `.tools/` (including the isolated
Wine prefix), `ghidra-project/`,
`.analysis/factory-runtime/`, and pre-existing dirty/untracked work were not
removed. Never run `git clean -fdx`.

`.analysis/`, generated builds, and private archives are ignored by Git. A
handoff to another checkout needs its own authorized target/toolchain and a
separate transfer of any required local drafts. Do not commit private inputs
or binary analysis artifacts. Update progress only when ledgers change; prose
and storage cleanup require diff review, not compiler or analyzer replay.
