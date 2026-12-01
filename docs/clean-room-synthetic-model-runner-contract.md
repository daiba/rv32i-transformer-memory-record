# Clean-room synthetic model-runner contract

The public end-to-end reference is a tiny Q20-dense synthetic model, not the
selected U1 artifact. A runner owns immutable typed model view plus mutable
sequence state and exposes `reset` and one-token `step`.

A step performs: direct token-range validation; Q20 token embedding lookup;
ordered application of configured synthetic layers; final Q20 classifier
projection; and deterministic argmax with lowest-index tie break. It commits
accepted position only after every layer and classifier operation succeeds.
Token rejection, capacity exhaustion at 16, and any component failure leave
position, K/V cache, and caller-visible output unchanged.

The synthetic view declares vocabulary size, dimension, layer count, embedding,
classifier, and all per-layer typed descriptors. It has no tokenizer, sampling,
text decoder, BNQ1 offsets, ternary encoding, artifact bytes, or historical
fixture. Public host/RV32I tests use a tiny authored view and validate reset,
determinism, token/capacity failure atomicity, and argmax tie behavior.
