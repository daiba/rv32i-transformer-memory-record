# Result record: U1 F1/context-16 closure

## Identity

- Closure: exp-061
- Selected candidate: exp-060 trusted static model view
- Runtime-parser comparator: exp-059
- Workload contract: `F1-incremental-causal-context-16 / baseline_q20`
- Artifact identity: `b41d52b5ebabb645a0b741e757356266b24cacb2f05cc08fc5772774c23efd14`
- Artifact size: 728,116 B

## Validation record

The selected candidate recorded passing results for its target fixture,
guarded-stack variant, host tests, and baseline tests. It agreed at all 32
host-derived direct-ID incremental positions, and validated reset
reproducibility, invalid-token rejection, 16-position capacity behavior, and
transactional failure behavior.

Its target ISA/dependency audit recorded `rv32i2p1`, no undefined symbols, no
M/F/D/C instructions, and no linked `model_parse_bnq1`.

## Resource record

| Class | Value | Notes |
|---|---:|---|
| `.text` | 11,380 B | selected target |
| non-model `.rodata` | 33,232 B | metadata, LUTs, fixture, strings |
| Program ROM | 44,612 B | sum of preceding categories |
| Model ROM | 728,116 B | full XIP BNQ1 |
| transient workspace | 5,568 B | current-token activation/scratch |
| persistent K/V cache | 65,536 B | contract-required state |
| control + diagnostics | 20 B | position + diagnostics |
| mutable `.bss` | 71,124 B | exact sum above |
| stack guard | 16 B | incidental guarded-target resource |
| stack reservation | 2,048 B | deployable guarded target |
| stack high-water | 776 B | fixed fixture/toolchain observation |

## Interpretation constraint

The 65,536-B K/V cache dominates mutable state. Under the fixed contract, each
layer/position/KV value may be read by later causal steps, so it is not
available for workspace aliasing. Reducing it requires a separately named
workload or accounting boundary such as context reduction, eviction,
compression, recomputation, or external memory.
