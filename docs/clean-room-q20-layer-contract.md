# Clean-room Q20 synthetic layer

`cr_q20_layer_v1` composes the synthetic attention and FFN halves with two
RMSNorm stages. A FFN failure clears the just-appended uncommitted K/V entry.
It is a tiny dense, no-RoPE, unit-attention-scaling assembly only; it does not
implement selected-model dimensions, ternary projections, artifact layout, or
historical compatibility.
