# Clean-room Q20 FFN contract

`cr_q20_ffn_v1` composes the independently authored Q20-dense projection and
SiLU lookup components into a synthetic gated feed-forward network. It is not
a description of the selected model's FFN weights, ternary projections, or
historical fixed-point behavior.

## Computation

For Q20 input vector `x`, input/gate projections `W1`/`W3`, output projection
`W2`, and hidden dimension `h`:

```text
u = W1 * x                 # Q20-dense projection
v = W3 * x                 # Q20-dense projection
a[i] = silu_lut_v1(u[i])
h[i] = saturate_i32(trunc_zero(a[i] * v[i] / 2^20))
y = W2 * h                 # Q20-dense projection
```

`W1` and `W3` have shape `input_dim × h`; `W2` has shape `h × input_dim`.
The projection storage and traversal rules are those of
[`cr_q20_dense_v1`](clean-room-q20-dense-projection-contract.md). SiLU lookup
and domain clamping follow
[`cr_q20_silu_lut_v1`](clean-room-q20-silu-activation-contract.md).

## Workspace and failure boundary

The caller supplies two non-overlapping hidden Q20 workspaces of exactly `h`
elements. The implementation may leave these workspaces modified on an error,
but must not modify the output vector unless all three projections validate and
complete successfully. Input, output, workspace, and weight storage must not
overlap.

This component reports invalid arguments, incompatible projection dimensions,
or a nested projection failure. It does not accept a projection encoding other
than the Q20-dense synthetic profile. It does not include bias, dropout,
residual addition, or artifact parsing.

A passing synthetic test establishes only composition of these public profiles;
it is not selected-artifact inference evidence.
