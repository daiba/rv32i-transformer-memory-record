# Clean-room Q20 embedding lookup

`cr_q20_embedding_lookup` copies one direct-token row from a typed Q20 embedding
tensor after validating shape, byte count, and token range. A rejected token
leaves output unchanged. It contains no tokenizer or artifact-derived table.
