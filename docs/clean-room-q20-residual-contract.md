# Clean-room Q20 projection/residual contract

`cr_q20_project_add_v1` applies a Q20-dense projection into caller workspace,
then saturating-adds it to a same-length residual vector. A projection failure
leaves output unchanged; workspace may change. Caller supplies non-overlapping
vectors and matching projection/residual dimensions. This synthetic component
has no model-specific output projection or artifact compatibility claim.
