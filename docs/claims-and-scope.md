# Claims, scope, and evidence boundary

## Claim supported by the selected configuration

For the hash-pinned U1 artifact, the selected exp-060 implementation executes
the specified F1 incremental causal workload on RV32I/ILP32 bare metal with
context capacity 16 and deterministic Q20 semantics. Its measured accounting
under the stated XIP model-storage boundary is:

- Program ROM: 44,612 B;
- Model ROM: 728,116 B;
- mutable `.bss`: 71,124 B;
- persistent K/V cache: 65,536 B; and
- stack reservation/high-water: 2,048 / 776 B.

The result retained exact host-derived fixture agreement for 32 incremental
steps across two resettable direct-ID cases, plus invalid-token and
capacity-overflow no-mutation checks. The target audit recorded `rv32i2p1`, no
undefined symbols, and no M/F/D/C instructions.

## Accounting boundary

Program ROM excludes the full model artifact. Model ROM is counted separately
as a complete XIP/read-only BNQ1 artifact. Mutable workspace, persistent K/V,
control/diagnostics, stack reservation, stack observation, guard, and linker
alignment are not conflated. In particular:

```text
71,124 B = 5,568 B workspace + 65,536 B K/V cache + 4 B position + 16 B diagnostics
```

## Comparison that is supported

| Configuration | Program ROM | Model ROM | mutable `.bss` |
|---|---:|---:|---:|
| exp-059 runtime parser | 46,100 B | 728,116 B | 71,124 B |
| exp-060 trusted static view | 44,612 B | 728,116 B | 71,124 B |
| Delta (selected − parser) | -1,488 B | 0 B | 0 B |

The selected static view removes runtime BNQ1 parsing/structural validation
from the target and replaces it with a hash-verified build/test boundary.
This is a ROM trade-off, not an interchangeability claim.

## Claims explicitly not made

- a theoretical or universal minimum;
- support for contexts beyond 16, sliding windows, position wrap, external
  cache, tokenizer/text decoding, sampling, or interactive generation;
- runtime rejection of corrupt or substituted artifacts by exp-060;
- hardware cycles, frequency, throughput, energy, area, or timing closure;
- general language capability or general intelligence.

The fixed U0 evaluation recorded a quality-gate pass for this artifact, but it
is separate evidence and does not turn this resource measurement into a
capability or physical-minimum result.

## Primary internal records

The public summary is derived from the following reviewed internal records:
exp-057 (U0 protocol repair/evaluation), exp-058 (target conformance),
exp-059 (runtime-parser F1 baseline), exp-060 (trusted static view), and
exp-061 (closure). Their artifact payloads and generated detail remain
excluded.
