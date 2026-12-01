# Clean-room Q20 attention-block contract

`cr_q20_attention_block_v1` composes the synthetic Q/K/V cache-attention path
with a Q20-dense attention output projection and saturating residual add. If
the post-attention projection fails, it clears the newly appended uncommitted
K/V entry and preserves output. It has no RMSNorm, rotary, attention scaling,
FFN, or selected-artifact compatibility claim.
