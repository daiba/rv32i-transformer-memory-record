# Clean-room static model-view contract

## Status and purpose

This contract defines the in-memory boundary between a future clean-room
Transformer forward core and a separately constructed immutable model view. It
is not a BNQ1 specification, serializer, parser, artifact extractor, or
weight dump. No model bytes, offsets, tensor payloads, tokenizer data, or
historical fixture values are published here.

The contract is intended for the trusted-static-view profile: an independently
authorized holder verifies the hash-pinned artifact at build/test time, then
constructs a typed immutable view outside the target forward path. It does not
add runtime malformed-artifact rejection, and it does not replace exp-059's
runtime-parser boundary.

## Construction boundary

A view constructor is build/test-side code, not part of the target core. It
has two permitted inputs:

1. an independently authored static model description, or
2. a locally authorized artifact after an external identity/structural check.

Its output is a typed collection of pointers, lengths, shape metadata, and
encoding-profile identifiers. The target core receives that collection only
after successful construction. It must not parse arbitrary bytes, infer tensor
boundaries, or trust unchecked offsets at runtime.

A constructor that reads a restricted artifact, and every artifact-derived
view it produces, remains local and excluded from this repository.

## Configuration invariants

A static view declares at least the following unsigned dimensions:

```text
vocab_size, dim, hidden_dim, n_layers, n_heads, n_kv_heads,
max_artifact_context, runtime_context_capacity
```

A profile constructor must reject zero dimensions and must establish:

- `dim % n_heads == 0`;
- `n_heads % n_kv_heads == 0`;
- `runtime_context_capacity == 16` for the selected F1 profile;
- every tensor length equals the product implied by its declared shape, with
  multiplication overflow checked before allocation or pointer arithmetic;
- every pointer is non-null, correctly aligned for its declared element type,
  and refers to immutable storage for the whole inference lifetime; and
- every numerical and projection encoding profile is recognized by the
  receiving core.

`max_artifact_context` is metadata only. It must not allocate, address, or
otherwise increase runtime K/V cache capacity beyond 16.

## Semantic tensor groups

The view identifies tensors by semantic role, not by a serialized order or
byte offset. A layer `l` has distinct groups for:

```text
attention RMS scale
Q, K, V, and output projections
FFN RMS scale
FFN input/gate/output projections
```

The model has distinct groups for:

```text
token embedding
final RMS scale
classifier projection
```

Each group records logical input/output dimensions, element or projection
encoding, pointer, and byte length. A projection descriptor must not expose a
private artifact offset as its public identity. Tensor layout, packing,
ternary encoding, and dequantization behavior are separate contracts and must
be selected explicitly by an encoding-profile identifier.

The forward core may assume this semantic grouping and the validated shapes;
it must not rely on adjacent placement of groups in memory.

## K/V cache mapping

The view declares the per-position K/V dimension and element width. A future
core maps cache values semantically as:

```text
layer × accepted position × K/V head/value dimension × {K, V}
```

For the selected resource profile, the declared mapping must total exactly:

```text
8 layers × 16 positions × 64 dimensions × 2 × 4 bytes = 65,536 bytes
```

The core owns no model weights and the view owns no mutable cache. A caller
must provide non-aliasing state/cache storage to the state initializer.

## Numerical and projection profiles

The view declares at least:

- a numerical profile (currently `cr_q20_v1` is the public synthetic profile);
- an activation/LUT profile, including its domain policy;
- a projection encoding profile; and
- a classifier-score representation.

The historical `baseline_q20` label alone is not a sufficient public
specification for any of these. A future claim of equivalence requires an
explicit, independently reviewed profile plus Tier-A validation; it cannot be
inferred from matching dimension names or a matching artifact hash.

## Forward-core obligations

With a successfully constructed view, a future clean-room core must:

- process one direct token ID causally at a time;
- access only weights and metadata reachable through the typed view;
- retain only the declared K/V entries required for later positions;
- preserve the transaction semantics in the
  [model-core API contract](clean-room-model-core-api.md); and
- report unsupported numerical/projection profiles rather than silently
  interpreting unknown data.

A generic static view is not evidence that it can execute the selected U1
artifact. That requires a local constructor, a cleared implementation, and
private Tier-A validation.
