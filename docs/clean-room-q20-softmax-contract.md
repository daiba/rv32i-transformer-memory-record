# Clean-room Q20 softmax contract

`cr_q20_softmax_v1` is a synthetic, stable causal-attention prerequisite. It
does not claim equivalence with the historical `baseline_q20` softmax.

For `length` Q20 logits (`1..4096`), find their integer maximum `m`. For each
index, clamp `d = logit - m` to `[-8*2^20, 0]`, select
`n = trunc_zero(d / 4096)`, and obtain `e = exp_lut[n + 2048]`. The local LUT
contains `round(exp(n/256)*2^20)` for `n=-2048..0`. The output is
`trunc_zero(e*2^20 / sum(e))` in ascending index order.

The LUT is generated locally by `scripts/generate-softmax-exp-lut-q20.py` and
is ignored, not committed. As with the SiLU generator, cross-runtime exact
byte identity is not claimed. Null pointers or length zero/over 4096 fail
without modifying output. Input and output must not overlap.
