# Clean-room Q20 Q/K/V attention path

This synthetic component composes Q/K/V Q20-dense projections, a prior-initialized
K/V cache, and cache-backed causal attention for one layer/position. Q/K/V
output dimensions must equal cache `kv_dim`; caller position is `0..15`.
It has no rotary coefficients, attention output projection, residual, or
transaction rollback after a successful cache append. Those remain layer-level
responsibilities under the synthetic Transformer-layer contract.
