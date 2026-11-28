# Iteration helpers (diagnostic only)

Small helpers used for the OpusWave01..22 batches. None of them grants exact
credit: only `scripts/compare-linked-function.py` on a banked unit does. Run
everything from the repository root. Wine builds take the shared lock
`.analysis/wine-build.lock`, so only one VC10 build runs at a time.

| Script | Purpose |
| --- | --- |
| `wip.py NAME SRC PROBE[,SUPPORT...] ENTRY@N [--prof "..."] [--sprof "src/X.cpp=flags"] SYMSUB:0xADDR:SIZE ...` | Cold-link `build/wip/NAME` and diff each owner against the target (`--nobuild`, `--full`, `--regnorm`, `--limit`). Branch/call targets and absolute addresses are normalised; `normdiff 0` means only relocated fields differ. |
| `mkunit.py NAME SRC SUPPORTS ENTRY@N "PROFILE" [--sprof=...] UNIT:SYMSUB:0xADDR:SIZE:Name [--data OFF:SIZE] ...` | Pre-check a `build/wip/NAME` build (fields replaced with target values) and print `match-units.toml` stanzas for the exact owners (`output_dir = build/match-linked/NAME`). Prints `EXACT`/`DIFF` to stderr. |
| `bank.sh TU` | Append `.analysis/pending/TU.toml`, record sources from `.analysis/pending/TU.tsv` (`unit<TAB>module<TAB>convention<TAB>signature<TAB>notes`), build the canonical context, run the strict comparator and record exact rows. Then run `progress.py`, `validate-tracking.py` and commit. |
| `casm.sh ADDR...` | Compact annotated target disassembly (callee names, `[exact]` marks), cached in `.analysis/decomp/`. |
| `cl.sh SRC OUT.obj FLAGS...` + `objdis.py OBJ [SUBSTR]` | Fast (~3 s) non-LTCG COFF experiments for expression/branch shape. LTCG may still change registers. |
| `backlog.py` | Write `.analysis/backlog.tsv` (non-exact authored functions with call/FPU/EH/switch counts). |
| `easy2.py LO HI` | Backlog functions whose authored callees are all exact, with the callee source files. |
| `ctx.py` | Groups the backlog by the set of exact-callee source files, i.e. which existing context to extend. |
| `dumpasm.py [ADDR...]` | Regenerate `.analysis/decomp/*.asm` (all backlog when no address is given). |

Bulk Ghidra decompilation for the whole backlog (≈1 min, one Ghidra run):

```bash
scripts/repo-python scripts/wip/backlog.py
mkdir -p .analysis/decomp
cut -f1 .analysis/backlog.tsv | awk '{printf "0x%08X\n", strtonum($1)}' > .analysis/decomp/addrs.txt
scripts/repo-python scripts/ghidra.py decompile .analysis/decomp/all.c $(cat .analysis/decomp/addrs.txt)
```
