# Clean-room synthetic Transformer-layer contract

## Status

This is the assembly contract before a repository-authored layer implementation.
It composes only the public synthetic profiles already in this repository. It
is not an implementation of the selected U1 artifact or its historical
`baseline_q20` semantics.

## One incremental layer step

For a typed Q20-dense synthetic view and one accepted position:

1. RMSNorm the incoming activation with `cr_q20_rmsnorm_v1`.
2. Apply Q/K/V Q20-dense projections.
3. Apply caller-supplied rotary coefficients to Q and K pairs, if the view
   selects the rotary-pair profile.
4. Append K/V to the explicit layer K/V cache at the proposed position.
5. Apply no-RoPE causal attention over positions `0..proposed_position`.
6. Apply attention output projection and add it to the incoming activation
   with Q20 saturation.
7. RMSNorm the residual, run `cr_q20_ffn_v1`, and add its output as the final
   residual.

The synthetic profile must explicitly state any attention scaling. The current
causal-attention component has no such scaling, so this initial assembly
profile uses scale factor one. That is a synthetic choice, not an inference
that the selected workload uses it.

## Transaction rule

All fallible shape/profile/token/capacity checks occur before a K/V append.
If a later computation can fail, the implementation must use private scratch
or restore cache/state before returning failure. A successful layer step alone
may commit K/V at its position. Cache capacity is 16, and a caller commits the
global accepted position only after every layer succeeds.

## Required synthetic view extensions

A future layer view must declare: dimensions; Q/K/V/output and FFN projections;
two RMS scales; numerical/activation/projection profile identifiers; optional
rotary coefficient provider; and workspace sizes. It must not expose BNQ1
offsets or assume adjacent artifact placement.

## Validation boundary

Tests use a tiny newly authored dense view, e.g. one layer and small vectors,
to verify reset, causality, cache append, capacity failure, and transaction
behavior. They publish neither a selected-artifact weight nor an output
fixture. A completed synthetic layer does not justify exp-060 ROM/RAM/output
claims; those require a separate local constructor, ternary profile, and
Tier-A validation.
