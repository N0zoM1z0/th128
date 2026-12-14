# TH128 reconstruction handoff

Resume the original Japanese TH12.8 v1.00a with **VC10 RTM**. Read
[AGENTS.md](../AGENTS.md), [workflow](RE_WORKFLOW.md), and [Oracles](ORACLES.md).
[Generated progress](PROGRESS.md) and [`matches.csv`](../config/matches.csv)
are authoritative. The function inventory is provisional; the reconstructed
Windows product has not been linked or runtime-validated. The sizes below
are **candidate / target** in the named primary recipe. A matching window,
support-owned copy, or private relink is not an accepted exact function.

## Resume safely

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/verify-toolchain.py --check
```

Use only ignored `resources/th128.exe` (SHA-256 `ba515750ece845b56640fe440592fc39ebb7bdd1ed87c541b67a19b148e767d4`).
Keep the [TH128-local Wine prefix and Ghidra project](SHARED_TOOLS.md) isolated;
run heavy jobs serially. Stage explicit paths and preserve the unrelated
`probes/ecl-vm-run-context.cpp` edit and untracked `src/` and `probes/`
drafts. The maintained ECL caller is `probes/ecl-run-caller-context.cpp`.
Do not apply the old transfer patches in `.analysis/handoff-2026-12-13-transfer/`
over this worktree. Recent checkpoints are local; do not assume they were pushed.

Compare first with the current receipt; rebuild only if the selected family
is missing/stale or the executable inputs changed. To resume the current
`EnemyExtensionData::Dispatch` work:

```bash
scripts/repo-python scripts/compare-linked-function.py --unit enemy-extension-dispatch
# If missing or stale, build just this context and repeat the comparison:
scripts/repo-python scripts/build-match-unit.py --unit enemy-extension-dispatch
```

For source changes, compare the whole affected owner (including tables and
fields) and known exact consumers of changed inputs. On `replay-exact-units.py`,
`--source` selects primary owners only; name support/header consumers with
`--unit`. Omitting both selectors requests all exact units. An extent/field
failure after a valid receipt is a codegen diagnostic; a stale receipt is
not. The linked comparator emits JSON on completion without `--json`.

## Priority frontiers

### `AnmVm::Update` (`anm-vm-update-frame`, `0x00459D90`)

Cold owner: **13,604/13,604 B**, **330/460** positioned fields and
**82/116 + 4/4** positioned switch entries. Both mirror arms match their
**49 B** bodies after rebasing. The geometry-count read in opcode 101
restores the later entry positions and the **1,868 B / 51-field** window
`+0x0F05..+0x1651`. The earlier 738 B, 3,562 B and 1,283 B windows and
late geometry retain parity. The strict field gate still rejects Update.
`ZunTimer::Add`, called by rewind and hold, is separately exact without
`volatile`; the complete Update candidate is unchanged.
[Cold Update evidence](KNOWLEDGE_BASE.md#anms-mirror-snapshot-restores-both-49-byte-arms-and-a-positioned-plateau) ·
[Timer recovery](KNOWLEDGE_BASE.md#binary32-input-references-recover-zuntimeradd-without-volatile).

Next solve rewind/hold placement: opcode 75 starts at candidate `+0x538`,
target `+0xE66`; completion `-1/2` starts at `+0x5D7/+0x5DE` instead of
`+0x538/+0x53F`. All six fields and four edges of the 159 B rewind chain
pair after rebasing, leaving four cursor-register bytes. Moving the hold
inside the switch or giving completion its own exit does not move it.
The 1,501 B plateau containing opcode 102 is still 159 B late. The paired
widths of `113` (one byte long) and `67` (one byte short) are the next
localized layout constraint; keep opcode 101's 87 B width and the arc tail
while solving them.
[Rewind controls](../.analysis/anm-update-g231/entry-parity.log) ·
[Case widths](../.analysis/anm-update-g231/cold-cases.log) ·
[Rebased plateaus](KNOWLEDGE_BASE.md#branch-local-resource-binding-closes-the-displaced-anm-opcode-102).

### `EnemyExtensionData::Dispatch` (`enemy-extension-dispatch`, `0x00417FF0`)

**18,784/18,784 B**, **425/838** fields and **75/155** main destinations
positioned. The main and nested tables are included. The 3,931 B volley
region is 16 B early; 162 fields pair rebased. Two higher-rank stack
operands in `0x1B4` remain after accounting for the branch edges. Sharing
with `0x115`/`0x116` can recover the home but folds the `0x11B` getters;
sharing the fallback with `0x1C8` X also regresses neighboring laser peers.
Solve the earlier steering/orbit widths and receiver lifetimes rather than
padding the volley region. In `0x25A`, keep the 244 B moving suffix; its
`REP MOVSD` is 11 B late. In `0x103`, preserve the prefix and finalizer;
the layer/slot-pointer lifetime is wrong across the getter. The heading
`0x130` now matches **227 B / nine fields** at `+0x1477`; the shared
fixed-origin calculation keeps both laser peers positioned. The cold
`0x134` arm pairs **251 B / nine fields** two bytes early; the card loop
and `0x104` remain unchanged. `0x131` now pairs **545/547 B / 18 fields**
with only the two-byte inter-setter EAX reload absent. The radial
`0x135/137` arm similarly pairs **460/464 B / 14 fields** with only its
two inter-setter reloads absent, and still enters two bytes early. Recover
those reloads without changing the independently matching setter bodies.
A private lane-template instantiation does this and positions six motion
arms with the cone limit applied in place. Before adopting it, recover
the pan/effect/card widths that move the common return 16 B late and keep
the curve Y add order. Ordinary free setters keep the old caller.
[Heading and laser proof](KNOWLEDGE_BASE.md#a-fresh-vm-receiver-closes-the-heading-arm-without-losing-laser-x-order) ·
[Orbit proof](KNOWLEDGE_BASE.md#the-orbit-center-arm-matches-after-rebasing-with-the-spawn-and-card-paths-intact) ·
[Polar proof](KNOWLEDGE_BASE.md#one-receiver-reload-remains-in-the-preceding-polar-arm) ·
[Radial proof](KNOWLEDGE_BASE.md#the-radial-arm-matches-apart-from-both-setter-reloads) ·
[Template setter controls](KNOWLEDGE_BASE.md#template-setters-restore-all-nine-dispatch-receiver-reloads) ·
[Volley placement](KNOWLEDGE_BASE.md#dispatchs-volley-region-is-uniformly-sixteen-bytes-early) ·
[Motion receiver widths](KNOWLEDGE_BASE.md#orbit-and-cone-widths-depend-on-the-same-missing-setter-reload) ·
[Line packet controls](KNOWLEDGE_BASE.md#the-line-depth-field-is-positioned-without-losing-any-laser-peer).

The decoder/rank loop of `0x1A6` matches **134 B / six fields** in place
at `+0x3430`, despite its arm entering seven bytes early. The name input to
`CardInfActions::Start` is the first remaining local mismatch. In the
separate `card-start` recipe, **1,492/1,496 B**, **12/63** positioned;
`5085e30` restores duration before stage read. Keep the 24 B duration,
202 B bonus and rebased 157 B route windows while fixing the frame/save
and tracked-position manager-load order.
[Dispatch card loop](../.analysis/enemy-dispatch-g228/card-plateau-proof.log) ·
[Card Start](KNOWLEDGE_BASE.md#card-activation-publishes-the-duration-before-selecting-the-bonus).

The real drop dispatch has an exact **53 B wrapper** and **32 B ellipse
leaf**. `enemy-drop-emit` differs only in the `0x20` versus `0x24` frame
(**431 B / 25 fields**); do not pad it. The mature-bullet callback is
**293 B / three fields / ten differences** in the secondary death link,
not the 319 B primary Dispatch body.
[Drop evidence](KNOWLEDGE_BASE.md#the-dispatch-caller-and-real-rng-close-the-drop-wrapper) ·
[Callback evidence](../.analysis/bullet-ex-g222/mature-drop-pair.log).

### Other large owners and dependencies

| Primary unit | Last measured | Next constraint |
| --- | --- | --- |
| `ecl-run-main` | **7,141/7,453 B**, 3/180 positioned | Incoming `0x12C` vs local `0x130` alignment. Solve 54/59/61 push sharing without joining 42/70; preserve scheduler, async graph and opcode 86 Y round / unchanged 72. |
| `gui-dialog-execute-script` | **6,208/6,204 B**, 142/322 positioned | Solve portrait factory ABI and placement before speaker; keep choice, speaker, wait and rich-text tails and fourth blank. Separate `anm-resource-create-vm`: 364 B, first 331 B match, unlock/pop order unresolved. Menu wrapper regresses exact replay-end. |
| `enemy-frame-update` | **4,596/4,609 B**, 65/135 positioned | Fix receiver lifetime near `+0x086B`, mesh scratch and attachment Y. Keep the `0x54` frame, both heading rounds before lookup, and recovered parent X read order. |
| `bullet-ex-process-commands` | **3,680/3,680 B**, 85/85 positioned, **9 ordinary differences** | Five aim receiver bytes and four saved Y/Z load bytes. ECX alone loses the pre-aim stack reservation. Preserve pool context, 332 B volley, 436 B move, 487 B rebind and `0x3E4` frame. |
| `laser-line-commands` | **1,743/1,734 B**, 11/23 positioned | `46db454` restores common `0x200` latch. Keep 50 B tail and cancel mask while recovering switch type lifetime, animation rebind schedule and volley packet. |
| `ending-script-run` | **1,696/1,696 B**, 50/88 positioned | Opcode 3 reloads the first VM slot after drawing. All previous entries and the fractional tick tail survive the timer update; recover the five displaced text fields without moving the wait arms. |

[ECL Y round and push graph](KNOWLEDGE_BASE.md#binding-ecl-opcode-86s-y-temporary-preserves-opcode-72) ·
[Dialogue tails](KNOWLEDGE_BASE.md#the-second-rich-text-width-controls-the-position-and-clear-tails) ·
[Factory ABI](KNOWLEDGE_BASE.md#the-dialogue-factory-abi-explains-most-of-the-positional-loss-not-exactness) ·
[Frame heading](KNOWLEDGE_BASE.md#a-by-value-heading-publisher-keeps-the-targets-two-float-rounds) ·
[EX rebind](KNOWLEDGE_BASE.md#a-wide-rebind-snapshot-closes-the-full-0x200-ex-arm) ·
[Line latch](KNOWLEDGE_BASE.md#line-laser-rebind-uses-the-common-cursor-test).

Use the [source map](ARCHITECTURE.md) and [knowledge base](KNOWLEDGE_BASE.md)
for detailed findings and rejected alternatives. The longer previous handoff
is in Git at `c667984:docs/RE_HANDOFF.md`.

## Storage and recovery

The Dec 14 local cleanup moved **2,930** generated files from retired
`build/wip/` cohorts to a checked zstd archive, reclaiming **536.2 MiB**.
It left source snapshots, MAPs, logs, named baselines, receipt families,
recent `g220`–`g230` experiments and canonical `build/match*` in place.
The target, compiler, Wine prefix, Ghidra project and drafts were not touched.
**Never use `git clean -fdx`.**

From the repo root, verify the local archive and restore only the needed path
or family. A MAP alone is not a replayable linked build. Do not overwrite
fresh files with recovered copies.

```bash
bundle=.analysis/handoff-2026-12-14
archive=.analysis/archive/retired-wip-g140-g219-2026-12-14.tar.zst
sha256sum -c "$bundle/wip.sha256"
rg 'enemy-dispatch-g209/' "$bundle/wip-members.txt"
# tar -I zstd -xf "$archive" --keep-old-files -- PATH...
```

For older archives of `g141`–`g154`, use
`.analysis/handoff-2026-12-13-transfer/{archive.sha256,archive-members.txt,tuple-members.txt}`
and `.analysis/archive/retired-dispatch-{wip,tuples}-g141-g154.tar.zst`.
Some older historical bundles are absent locally. Missing artifacts are not
failed comparisons. Git does not transfer private logs/archives, binaries,
tools, analyzer state or uncommitted work; provision or transfer those
separately through the approved private route.
