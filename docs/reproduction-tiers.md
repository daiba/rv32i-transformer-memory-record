# Reproduction tiers without artifact redistribution

The selected workload is identified by a fixed artifact hash. Reproduction is
therefore tiered; a public clone alone cannot recreate the exact experiment.

## Tier A — exact artifact audit and target validation

For an independently authorized holder of the exact U1 BNQ1 artifact:

1. verify SHA-256 `b41d52b5ebabb645a0b741e757356266b24cacb2f05cc08fc5772774c23efd14`;
2. verify byte size `728116` and recorded BNQ1 metadata;
3. build the reviewed RV32I target with the recorded toolchain/flags;
4. verify `rv32i2p1`, no undefined symbols, no M/F/D/C instructions, and the
   stated section accounting;
5. run the recorded direct-ID fixture and compare exact argmax results.

Expected selected result: 32/32 per-step agreement, capacity/transactional
failure behavior, Program ROM 44,612 B, Model ROM 728,116 B, and mutable
`.bss` 71,124 B under the recorded boundary.

## Tier B — public-method review without the artifact

A reviewer can inspect workload contracts, accounting equations, artifact
metadata, audit criteria, and report hashes without receiving any restricted
payload. This tier validates the claim structure and detects category
confusion; it does not validate model outputs.

## Tier C — independent asset acquisition and rerun

A reproducer must independently obtain every upstream source, model input,
tokenizer, dataset, and toolchain with the necessary permissions, then record
its own provenance. A newly exported artifact is a new candidate unless it
matches the exact Tier-A hash.

The project specifically records that the available CPU re-export is
byte-different from the selected historical raw export. Tier C must not claim
byte-identical reproduction merely because it uses the same checkpoint.

## Non-goals

No tier grants a license to, distributes, or provides a retrieval location for
restricted artifacts. QEMU wall time is not a hardware-cycle, energy,
throughput, or physical-area result.
