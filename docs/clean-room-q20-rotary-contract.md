# Clean-room Q20 rotary-pair contract

`cr_q20_rotary_pair_v1` applies caller-supplied Q20 cosine/sine coefficients to
adjacent vector pairs: `y0=x0*c-x1*s`, `y1=x0*s+x1*c`, with each product
truncated after division by `2^20` and the final sum saturated to `int32_t`.
It deliberately defines no RoPE frequency schedule, position mapping, or
artifact-derived coefficient table. Those must be separately authored and
validated before this component can serve a model-specific RoPE path.

Pairs are processed in ascending order. Null pointers or zero pair count fail
without modifying output; input and output must not overlap.
