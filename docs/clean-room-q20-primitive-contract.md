# Clean-room Q20 primitive contract

## Status and compatibility boundary

This is a repository-authored contract for new clean-room numerical
components. It defines one deterministic integer arithmetic profile, called
`cr_q20_v1`. It does **not** establish that this profile is byte- or
output-equivalent to the historical private `baseline_q20` implementation.
That equivalence, if sought, requires an independently authorized Tier-A
artifact validation and a separately reviewed comparison procedure.

The contract is intentionally sufficient for public synthetic tests. It does
not disclose private fixtures, generated lookup-data, model bytes, or an
artifact layout.

## Representation and ranges

A Q20 value is a signed two's-complement `int32_t` representing the real value
`stored / 2^20`. The unit is `1,048,576`. Intermediate values are mathematical
integers unless an operation below states saturation.

```text
INT32_MIN = -2,147,483,648
INT32_MAX =  2,147,483,647
```

All operations must be specified without signed-overflow behavior. A target
implementation may use `int64_t`, explicit multiword arithmetic, or another
method with identical results. RV32I builds must account for any compiler
helper routines that the chosen method introduces.

## Scalar operations

| Operation | Result |
|---|---|
| `sat_i32(z)` | `INT32_MIN` when `z < INT32_MIN`; `INT32_MAX` when `z > INT32_MAX`; otherwise `z` |
| `add(a, b)` | `sat_i32(a + b)` |
| `sub(a, b)` | `sat_i32(a - b)` |
| `neg(a)` | `INT32_MAX` for `a == INT32_MIN`; otherwise `-a` |
| `mul(a, b)` | `sat_i32(trunc_zero((a * b) / 2^20))` |
| `div(a, b)` | failure when `b == 0`; otherwise `sat_i32(trunc_zero((a * 2^20) / b))` |

`trunc_zero` means truncation toward zero, not floor for negative values. A
divide-by-zero failure must not modify any caller-visible destination or state.

No implicit narrowing, implementation-defined signed right shift, or
floating-point operation is permitted in a conforming primitive.

## Vector and reduction operations

- Elementwise vector operations apply the corresponding scalar operation to
  each element in ascending index order.
- A dot product initializes an unbounded mathematical accumulator to zero,
  adds each `trunc_zero((a[i] * b[i]) / 2^20)` in ascending index order, then
  applies `sat_i32` once to the final sum.
- A reduction must name its iteration order. Parallel reduction or a different
  saturation point is a different contract version.

## LUT operations

The local [SiLU LUT specification](silu-lut-q20-specification.md) defines
samples but deliberately defines neither interpolation nor out-of-domain
behavior. A consumer of `cr_q20_v1` must use the following nearest-grid
lookup rule:

1. Clamp a Q20 input `x` to `[-8 * 2^20, +8 * 2^20]`.
2. Select `n = clamp(trunc_zero(x / 4096), -2048, 2048)`.
3. Return entry `n + 2048` from the locally generated table.

The rule intentionally truncates toward zero; it does not round to nearest.
A different lookup or interpolation rule must use a new contract identifier.

No softmax, reciprocal-square-root, RoPE trigonometric table, packed-ternary
encoding, or artifact decoding contract is defined here. Each is a separate
reviewable component rather than an implicit behavior of `cr_q20_v1`.

## Conformance examples

These examples are normative integer results:

| Expression | Result |
|---|---:|
| `add(INT32_MAX, 1)` | `INT32_MAX` |
| `sub(INT32_MIN, 1)` | `INT32_MIN` |
| `neg(INT32_MIN)` | `INT32_MAX` |
| `mul(1, 1)` | `0` |
| `mul(1, 2^20)` | `1` |
| `mul(-1, 2^20)` | `-1` |
| `div(1, 2^20)` | `1` |
| `div(-1, 2^20)` | `-1` |

A public test suite may add further synthetic vectors derived directly from
these rules. It must not use historical model-output fixtures as a substitute
for this specification.
