# Clean-room Q20 RMSNorm contract

`cr_q20_rmsnorm_v1` is a repository-authored synthetic numerical profile for a
future clean-room forward core. It is not a statement of the historical
private `baseline_q20` RMSNorm implementation or selected-artifact behavior.

## Inputs and bounds

The operation receives `length` signed Q20 input values and `length` signed
Q20 scale values. `length` is in `[1, 4096]`. Every input and scale absolute
value must be at most `2^24`; values outside that range are rejected before
any output write.

This explicit range keeps the signed-64-bit reference accumulator safe:
`4096 * (2^24)^2 = 2^60`.

Input, scale, and output storage must not overlap. A caller requiring
in-place normalization needs a distinct scratch-buffer contract.

## Integer computation

Let `x[i]` and `g[i]` be Q20 stored integers. The following integer sequence
is normative:

```text
sum_q40  = sum(i = 0 .. length - 1, x[i] * x[i])
mean_q40 = trunc_zero(sum_q40 / length)
root     = floor_sqrt(mean_q40 + 1)
inv_q20  = trunc_zero(2^40 / root)
normal[i] = trunc_zero(x[i] * inv_q20 / 2^20)
y[i]      = saturate_i32(trunc_zero(normal[i] * g[i] / 2^20))
```

`floor_sqrt(z)` is the greatest nonnegative integer whose square is at most
`z`. The additive `1` is an integer Q40 epsilon; it prevents a zero divisor.
All traversal is ascending index order. Products and the sum use signed
64-bit mathematical intermediates under the stated bounds. Final output alone
is saturated to `int32_t`.

## Errors and boundary

Null/misaligned pointers, a scale descriptor that is not an `length × 1` Q20
tensor of exactly `length * 4` bytes, zero/oversized length, or out-of-range
input/scale values are errors. On error, the output vector is unchanged.

This profile defines neither model tensor layout, ternary projections, RoPE,
softmax, nor selected-artifact equivalence. It is only an independently
auditable RMSNorm component for synthetic views.
