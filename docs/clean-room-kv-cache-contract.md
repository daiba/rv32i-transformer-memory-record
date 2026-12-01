# Clean-room K/V cache contract

`cr_kv_cache_v1` owns caller-provided Q20 storage with layout
`layer × position × {K,V} × kv_dim`. Capacity is exactly 16 positions. The
initializer requires the exact computed word count; reset clears all entries;
append copies one K/V pair only after all bounds checks succeed. A failed call
does not modify cache storage. `clear_entry` zeros one uncommitted entry; it is
for rollback only when the caller guarantees that position was not previously
committed. This is synthetic state infrastructure, not an
artifact layout or selected-workload validation.
