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

The synthetic view declares vocabulary size, activation dimension, hidden and
K/V dimensions, layer count, embedding, classifier, and all per-layer typed
descriptors. `cr_synthetic_runner_workspace` makes each activation, attention,
FFN, score, and classifier-score buffer caller-owned; the runner has no hidden
allocation. The view explicitly declares the workspace profile plus activation,
hidden, and score buffer word counts; `cr_synthetic_runner_workspace` supplies
the corresponding pointers. Its caller-owned `cr_kv_cache` has one entry per
configured layer and a fixed capacity of 16 positions.

A runner initializer verifies the declared Q20-dense shapes before accepting
the view. A step validates token range and capacity before writing K/V state.
If a layer or classifier fails after a layer appended at the current position,
the runner clears that position for every layer and does not advance the global
position or overwrite the result object. The view has no tokenizer, sampling,
text decoder, BNQ1 offsets, ternary encoding, artifact bytes, or historical
fixture. Public host/RV32I tests use a tiny authored two-token/one-layer view
and validate reset, determinism, token/capacity failure atomicity, and argmax
tie behavior.
