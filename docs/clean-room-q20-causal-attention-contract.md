# Clean-room Q20 causal-attention contract

`cr_q20_causal_attention_v1` is a synthetic attention component with no RoPE,
projection, artifact layout, or selected-model compatibility claim. Given one
Q20 query, contiguous prior/current K/V entries, and an explicit accepted
position count `1..16`, it computes Q20 dot-product scores, applies
`cr_q20_softmax_v1`, then forms the Q20 weighted V sum. K/V are laid out as
`position × dim` in ascending causal position order.

`dim` is `1..4096`. Input, K/V, workspaces, and output must not overlap. On
argument failure the output is unchanged; score/probability workspaces may be
changed. Dot products and weighted sums use signed 64-bit intermediates and
saturate only at their final Q20 output.

The component also accepts `cr_kv_cache_v1` plus a layer index, reading the
same causal K/V sequence through the public cache API. This adapter does not
change the no-RoPE or synthetic-profile boundary.
