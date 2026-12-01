# Clean-room Q20-dense projection contract

`cr_q20_dense_v1` is the first executable projection profile for the
[clean-room static model-view contract](clean-room-static-model-view-contract.md).
It is repository-authored synthetic infrastructure, not a description of the
selected model's ternary weight encoding.

## Representation

A projection is a row-major Q20 matrix with:

```text
input_dim  = number of input vector elements
output_dim = number of output vector elements
weight[o][i] = matrix element at row o, column i
```

The descriptor's `data` pointer refers to `output_dim * input_dim` consecutive
signed 32-bit Q20 values. The expected byte length is that product multiplied
by four. Input and output vectors are signed 32-bit Q20 values.

The profile identifier is `CR_MODEL_VIEW_DENSE_Q20_V1`. The static-view
validator checks descriptor shape, pointer alignment, and byte length; it
cannot prove the allocation extent behind a pointer.

## Computation

For each output `o`, the result is:

```text
acc = sum(i = 0 .. input_dim - 1, trunc_zero(weight[o][i] * input[i] / 2^20))
output[o] = saturate_i32(acc)
```

Inputs are processed in ascending index order and outputs in ascending row
order. The product division and final saturation follow
[`cr_q20_v1`](clean-room-q20-primitive-contract.md). Saturation is applied
only after all terms for one output have been accumulated.

To permit an `int64_t` reference accumulator without overflow, this profile
limits `input_dim` to 4,096. Larger projection dimensions require another
profile/implementation with a separately reviewed accumulator strategy.

## Error and aliasing behavior

The operation rejects null pointers, a projection descriptor with another
encoding profile, invalid descriptor dimensions/byte length, or
`input_dim > 4096`. On rejection it must not modify the output vector.

Input, output, and matrix storage must not overlap. Overlap is an invalid
caller configuration; a future API that needs in-place operation must define
an explicit scratch/transaction policy.

This contract does not define ternary packing, bias, quantization conversion,
SIMD acceleration, or any private artifact mapping. Passing its tests does not
establish selected-artifact compatibility.
