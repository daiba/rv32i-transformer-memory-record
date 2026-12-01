# Clean-room Q20 dense classifier

`cr_q20_classifier_v1` applies the public `cr_q20_dense_project` operation to
one Q20 activation vector and a Q20-dense classifier matrix.  It writes one
score for each output row and selects the result using `cr_q20_argmax_lowest`.

Argmax is deterministic: it returns the smallest token ID among all maximum
scores.  A score strictly greater than the current maximum replaces it; an
equal score does not.  Invalid arguments and failed dense-projection validation
leave the token-ID output unchanged.

This component supports only the synthetic Q20-dense profile.  It contains no
artifact classifier tensor, ternary encoding, tokenizer, fixture, or claim of
selected-workload equivalence.
