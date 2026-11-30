# AGENTS.md

## Purpose

This repository is the public research record for the project:

> Running a small Transformer on RV32I only — how far can memory be reduced?

It publishes reproducible claims, resource accounting, source code whose
provenance is cleared, and documentation. It is not a distribution channel for
model artifacts or upstream material with uncertain redistribution rights.

Primary language is Japanese. Use English for code, identifiers, hashes,
licenses, and specification names.

## Publication boundary

Do **not** commit or copy into this repository:

- BNQ1 artifacts, checkpoints, raw exports, tokenizer files, datasets, or
  generated prediction/fixture data;
- `resource/BNRV/`, its contents, or other upstream material unless an
  explicit provenance and license review authorizes the exact files;
- build output, ELF/object/map files, virtual environments, or Hippo state;
- secrets, access tokens, credentials, or private URLs.

For unavailable artifacts, publish only acquisition prerequisites, exact
SHA-256 and byte size, relevant metadata, verification commands, and the
expected audit result. Never imply that a hash makes redistribution permitted.

## Licensing and provenance

- Apply MIT only to repository-authored code and scripts.
- Apply CC BY 4.0 only to repository-authored documentation, reports,
  figures, and resource tables.
- Do not sublicense, relabel, or imply ownership of third-party material.
- Every copied or derived source file requires a provenance record before it is
  added. Record origin path/revision, authoring evidence where available,
  transformation, and license status.
- Files with unknown or incompatible redistribution terms remain excluded;
  document their role and retrieval/audit boundary instead.

`NOTICE.md` and `THIRD_PARTY.md` are authoritative publication-boundary
records and must be updated with any approved third-party inclusion.

## Claim discipline

Keep the following boundaries explicit in public text:

- Selected U1 configuration: exp-060 trusted static view, closed in exp-061.
- Workload: fixed hash-pinned artifact, direct token IDs, incremental causal
  context capacity 16, deterministic baseline-Q20 semantics, RV32I/ILP32 bare
  metal.
- Artifact maximum context (512) is not implementation cache capacity (16).
- XIP Model ROM, Program ROM, mutable workspace, K/V cache, and stack are
  accounted separately.
- exp-060 has a trusted-artifact build/test boundary; it does not provide
  runtime malformed-artifact rejection. exp-059 remains the runtime-parser
  alternative.
- Do not claim a lower bound, general model capability, physical area/energy,
  hardware cycles, or general context/tokenizer/generation support.

## Working method

Before copying source or publishing a claim:

1. inspect the originating tracked file and its Git history;
2. classify it as authored, upstream derivative, generated, artifact, or
   documentation;
3. record provenance and license status;
4. copy only material cleared for publication;
5. verify that no prohibited files enter the Git index.

Preserve the source repositories. Do not reset, clean, or alter their
untracked user files. Make small, reviewable commits in this repository only.
