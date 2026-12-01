# Clean-room Q20 FFN block contract

`cr_q20_ffn_block_v1` composes synthetic RMSNorm, gated Q20 FFN, and a
saturating residual add. RMSNorm/FFN failure leaves final output unchanged;
caller workspaces may change. It contains no model-specific scale/weight,
artifact layout, or selected-workload compatibility claim.
