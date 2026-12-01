# Clean-room model-core public contract

## Status and purpose

This is a design contract for a future repository-authored model core. No
model-core implementation is included at this status. In particular, this
contract does **not** clear, reproduce, or supersede the pending
`src/model.c` / `include/model.h` candidates recorded in the
[source audit](source-audit.md).

The purpose is to make an independently authored implementation reviewable
without distributing the fixed model artifact, generated fixtures, or source
with unresolved provenance. It is deliberately an execution and state
contract, not a BNQ1 file-format specification.

## Clean-room boundary

An implementer must write the core from this contract and separately published
repository-authored interfaces only. They must not copy, translate, or use as
a coding template the pending internal model-core files, BNRV source, generated
fixtures/predictions, or disassembled target binaries. Review must record the
inputs consulted and the implementation's own Git history.

A test may use a holder's independently authorized artifact locally, but that
artifact, its derived outputs, and test fixture data must not enter this
repository. For a strict independent-author workflow, the implementer and the
holder of private output fixtures should be separated.

## Fixed workload boundary

The target contract is the selected F1 incremental-causal workload:

- input is one direct token ID per successful step; text/tokenizer decoding,
  sampling, and batch execution are out of scope;
- arithmetic is deterministic `baseline_q20`; its primitive operations must be
  supplied by independently audited or newly authored numerical components;
- target is RV32I/ILP32 bare metal; no M/F/D/C ISA extensions are required;
- causal context capacity is exactly 16 accepted positions after reset;
- maximum artifact context 512 is metadata and does not enlarge the runtime
  cache capacity;
- model bytes are an immutable XIP/read-only input and are accounted
  separately from Program ROM;
- the selected exp-060 boundary validates the pinned artifact at build/test
  time, then permits a trusted static view. It is not a target-runtime
  malformed-artifact parser.

This contract does not publish the artifact layout, weight bytes, vocabulary
payload, or a model configuration that would allow reconstructing them.

## Required state and operation semantics

A future core API must expose an explicit instance state and an explicit
immutable model view. It must support at least:

1. initialize/reset state to position zero with no retained K/V entries;
2. attempt one incremental causal step for a direct token ID;
3. return either success with deterministic output scores/selected token, or a
   classified failure; and
4. expose the accepted-position count for diagnostic testing.

The state owns the K/V cache; callers must not provide aliasing transient
workspace for it. For the fixed workload its accounting is:

```text
8 layers × 16 positions × 64 K/V dimensions × 2 (K and V) × 4 bytes
= 65,536 bytes
```

Workspace may be reused only when its values cannot be read by a later causal
step. A conforming implementation must account workspace, K/V cache,
control/diagnostics, stack, Program ROM, and Model ROM separately.

## Failure and transaction semantics

- A token ID outside the model view's declared accepted range fails.
- A step attempted after 16 accepted positions fails with capacity overflow.
- A failed step must not change the accepted-position count, K/V cache, or
  observable output state.
- Reset followed by the same accepted direct-ID sequence must be deterministic
  under the same implementation, toolchain, model view, and numerical
  primitives.

Exact agreement with the historical 32-step fixture remains a Tier-A private
artifact validation, not a public test vector.

## Validation and claim boundary

Public validation may use synthetic independently authored model views and
unit tests for transaction, reset, capacity, arithmetic, and RV32I build
properties. Such tests establish implementation behavior only; they cannot
validate the selected historical model outputs.

A future clean-room core must not reuse the selected exp-060 resource figures
without a separately documented build, artifact identity check, target audit,
and measurement. The existing result record remains a record of exp-060, not
a resource guarantee for a new implementation.
