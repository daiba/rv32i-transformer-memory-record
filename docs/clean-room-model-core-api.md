# Clean-room model-core API contract

## Status

This document refines the [clean-room model-core contract](clean-room-model-core-contract.md)
into an API boundary for a future repository-authored C implementation. It is
not source code and does not disclose an artifact layout, weights, token IDs,
or historical fixture outputs.

`cr_q20_v1` below refers to the
[clean-room Q20 primitive contract](clean-room-q20-primitive-contract.md). A
core using different numerical semantics must expose a different profile name.

## Ownership and construction

A conforming API has three explicit objects:

```text
cr_model_view   immutable model/configuration view; caller retains ownership
cr_model_state  mutable per-sequence state, including K/V cache
cr_step_result  caller-provided output/diagnostic storage
```

`cr_model_view` is constructed only by trusted build/test-side code. The
selected exp-060 profile does not require target-runtime parsing or rejection
of malformed serialized artifacts. It may contain pointers into a read-only
XIP model image, but must never retain pointers to mutable caller workspace.

`cr_model_state` is initialized with caller-owned, non-aliasing workspace and
K/V cache storage. A model view is immutable after successful state
initialization. A state instance serves one sequence and is not thread-safe.

## Required operations

A future C header must provide equivalents of these operations; exact type and
field names may differ only if the semantic contract is preserved.

```text
status model_state_init(state, model_view, storage)
status model_state_reset(state)
status model_step(state, token_id, result)
uint32_t model_accepted_positions(state)
```

`model_state_init` validates public configuration invariants that do not
require parsing model bytes: non-null required storage, capacity equal to 16
for this profile, sufficient non-aliasing K/V storage, and a supported
numerical-profile identifier. It must leave `state` uninitialized on failure.

`model_state_reset` clears accepted sequence state and makes the state
observationally equivalent to a newly initialized state with the same view and
storage. It must set the accepted position to zero and invalidate prior output.

`model_step` receives exactly one direct token ID. On success it advances the
accepted position by one, writes all persistent K/V values required by that
position, and writes deterministic output scores or an argmax result to
`result`. Its internally selected output form must declare vocabulary length
and score representation when an implementation is proposed.

`model_accepted_positions` returns only committed successful positions.

## Status values

The public API must distinguish at least:

| Status | Meaning |
|---|---|
| `OK` | one step committed successfully |
| `INVALID_ARGUMENT` | null/invalid API argument or invalid state transition |
| `TOKEN_OUT_OF_RANGE` | token ID is outside the view's declared range |
| `CAPACITY_EXHAUSTED` | already accepted 16 positions; no new step can commit |
| `NUMERICAL_FAILURE` | a documented fallible numerical operation failed, such as division by zero |
| `UNSUPPORTED_PROFILE` | view/configuration requests unsupported dimensions or numerical profile |

An implementation may add diagnostic statuses, but it must not collapse token
or capacity failures into success.

## Transaction requirement

Except for an explicit successful step, `model_step` is transactional:

- `accepted_positions` is unchanged;
- K/V cache contents are unchanged;
- caller-visible output/diagnostic storage is unchanged; and
- a retry after correcting only the rejected input sees the same state as if
  the failed call had not occurred.

Implementations should preflight all known failure conditions before modifying
persistent state. If computation itself can fail after writes begin, it must
write to private scratch and commit only after success, or restore every
modified persistent location.

## Fixed-profile resource invariants

For the selected workload profile, a successful state uses a separate,
persistent cache of exactly:

```text
8 layers × 16 positions × 64 K/V dimensions × 2 × 4 bytes = 65,536 bytes
```

No workspace aliasing with this cache is permitted. The API must expose enough
configuration or compile-time assertions for a test to reject incompatible
storage before inference begins. Contexts other than 16, batch mode, sliding
windows, position wrapping, tokenizer processing, and generation/sampling are
outside this API profile.

## Public versus private validation

Public synthetic tests validate initialization, reset, token rejection,
capacity rejection, and failure atomicity using a newly authored synthetic
view. They do not demonstrate agreement with the selected U1 artifact.

An authorized artifact holder may perform Tier-A validation locally against the
hash-pinned artifact and private 32-step fixture. Such inputs and results are
not public test assets and must not be committed.
