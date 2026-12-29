# Iteration helpers (diagnostic only)

Day-to-day build, diff and banking helpers. Acceptance rules are in
[AGENTS.md](../../AGENTS.md); current work is in the
[handoff](../../docs/RE_HANDOFF.md). Run commands from the repository root. Normalized diffs and printed `EXACT`
labels are candidate observations, not canonical exact credit.

`wip.py` and `bank.sh` also take their older `.analysis/wine-build.lock`.
The compiler/Ghidra frontends serialize heavy tools with
`.tools/heavy-tool.lock`; the older lock is not the shared runtime lock.
Keep Wine and Ghidra serial. Use a bounded, low-priority command for the
selected link when other workloads are active.

| Script | Scope and limitations |
| --- | --- |
| `wip.py NAME SRC PROBE[,SUPPORT...] ENTRY@N [--prof "..."] [--sprof "src/X.cpp=flags"] [--nsup SRC,...] SYMSUB:0xADDR:SIZE ...` | Builds `build/wip/NAME` and prints diagnostic diffs (`--nobuild`, `--full`, `--regnorm`, `--limit`). A zero normalized diff does not prove full ownership, field identity or literal payloads. |
| `mkunit.py NAME SRC SUPPORTS ENTRY@N "PROFILE" [--sprof=...] UNIT:SYMSUB:0xADDR:SIZE:Name [--data OFF:SIZE] ...` | Pre-checks a private build and prints candidate TOML stanzas. It does not create canonical receipt-backed acceptance or record a ledger claim. |
| `bank.sh TU` | Legacy pending-group importer. Mutates ledgers, builds the first unit's context, strictly compares the group, and records passing exact rows only if all comparisons pass. The group must share one context. It does not discover affected consumers, review boundaries/origins, regenerate progress, validate tracking, or commit. Use explicit canonical selectors for mixed contexts. |
| `align.py UNIT` | Rebuilds one unit with `whole.py` and prints the diff re-aligned by instruction, so one inserted instruction does not mark the whole tail different. Matching ignores stack offsets and branch targets. |
| `variants.py SPEC.py UNIT` | Tries `(file, old, new)` source edits one variant at a time and prints aligned match counts; reports `BUILD FAILED` instead of diffing stale objects. Edits in place and restores (also on SIGTERM, not SIGKILL). |
| `search.py SPEC.py [--seconds S]` | Searches spellings of one **virtual** method, about 14 per build: each variant is a derived class in its own namespace. Recombines the best ones. `--dump dim=i` shows one spelling's diff, `--apply dim=i` writes it into the source. The spec format is in its docstring. Run it in a work copy: it edits the source and the probe in place and restores them (not after SIGKILL). |
| `auditlinks.py` | Read-only cross-ledger audit of import names and symbols bound to multiple addresses. It does not prove that an individual binding is correct or replace the selected owner's strict comparison. |
| `replay-consumers.py SRC...` | Rebuilds and strictly compares every exact unit that compiles the given `.cpp` files, including as a support source. `--list` only names them. |
| `whole.py` | Prefer `--unit NAME [--with/--without SRC]` to relink one diagnostic context from cached objects. `--dir DIR --diff UNIT --full` inspects an existing image; it does not verify freshness or grant exact credit. With no unit selector the script can link the entire source tree, which is not a routine check. `build/objcache` is rebuildable. |
| `sourceless.py` | Lists unclassified ledger rows with no source, implemented-name match, or match recipe. This subset is not an inventory-closure check. |
| `scan-unmapped.py [MIN_RATIO]` | Compares built images with the sourceless targets to find source that already covers one. Only sees what has been built. |
| `refs.py ADDR...` | Quick callers and data references (vtable slots). Not attested analysis. |
| `mapsrc.py TSV` | Records source mappings without exact credit. Columns: address, name, module, source file, convention, signature, notes (tab-separated). |
| `official.sh UNIT...` | Builds the first unit's context, then strictly compares each unit. |
| `casm.sh ADDR...` | Cached compact target disassembly under `.analysis/decomp/`; diagnostic only. Current ownership/reference analysis uses attested `ghidra.py` queries. |
| `cl.sh SRC OUT.obj FLAGS...` + `objdis.py OBJ [SUBSTR]` | Normal-COFF source-shape experiments. Do not remove `/GL` from an LTCG owner to fit this diagnostic. |
| `backlog.py` | Produces provisional non-exact authored-candidate metrics in `.analysis/backlog.tsv`. Inventory is not exact evidence. |
| `easy2.py LO HI`, `ctx.py` | Candidate grouping based on backlog/callee information. Does not establish ABI, ownership or exactness. |
| `dumpasm.py [ADDR...]` | Produces private diagnostic dumps; no-address mode covers the whole backlog and is not a routine reconstruction step. |

Prefer bounded target inspection and named canonical builds/comparisons. For
example, this reviews the full physical pool-update span, including its internal
alignment bytes:

```bash
scripts/repo-python scripts/ghidra.py query \
  .analysis/pool-update-review.txt review_span 0x00408D50 0x00408E68
```

`review_span` takes an inclusive end address. Use each accepted unit's complete
recipe, primary PDB/COFF ownership and exhaustive field comparison. Preserve
all directly affected header/support consumers. Regenerate progress only when
relevant ledgers change, review the diff, and make the checkpoint explicitly.
Commit messages are plain English summaries (see AGENTS.md).

Banking a new exact unit: `mkunit.py ... > .analysis/pending/TU.toml`, write
`.analysis/pending/TU.tsv` (`unit, module, convention, signature, notes`,
tab-separated), then `bank.sh TU`. The unit's source must be the primary
object that owns the function. `mkdir -p .analysis/pending` first.
