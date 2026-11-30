# Publication provenance inventory

Status date: 2026-11-30. This is a publication-screening record, not legal
advice and not a grant of rights in excluded material.

## Source repositories inspected

| Repository | Revision inspected | Observation |
|---|---|---|
| `01_project` | `1a28e8f6c025d7929d6d4fddc8a7849dcbdecfdb` | Imported deterministic `baseline_q20` implementation baseline; Git history shows one listed author. |
| `02_transformer-minimum` | `afc6aec4d9d3c19c4435458f81afece70707d047` | Research/measurement repository; Git history shows one listed author. |
| BNRV working clone | `81a498f9dabd4e9cf6ca10e424d0e6ad106dfb3e` | `HKUSTGZ-MICS-LYU/BNRV`; no explicit license file identified by the initial checkout scan. |

Sole-author Git history is evidence of project authorship, but it does not by
itself clear material that could have been copied from another work.

## Classification

| Class | Examples in source repositories | Public status |
|---|---|---|
| Repository-authored documentation | Contracts, accounting rules, experiment manifests/reports, project design notes | Candidate. Publish only selected, reviewed records; license CC BY 4.0. |
| Project-authored implementation, imported/modified across internal repositories | `src/`, `include/`, `scripts/`, `tools/`, `tests/` in 01/02 | **Pending per-file provenance audit.** Do not copy yet. Several files implement or describe BNRV-compatible semantics. |
| Upstream derivative / copied input | `resource/BNRV/`; exp-031 `inputs/configurator.py` and `LLAMA2C_LICENSE`; training config inputs and upstream patches | Excluded. |
| Generated output | `build/`, ELF/object/map files, `__pycache__/`, generated fixture headers/JSON, result JSON and traces | Excluded by default. A result may be restated as an authored table with method and hash. |
| Model/data artifacts | BNQ1, checkpoints, historical raw export, tokenizer, TinyStories/WikiText-2 payloads | Excluded. Hashes, byte sizes, metadata, and audit expectations only. |

## Initial source-delta observation

Relative to `01_project`, `02_transformer-minimum` modifies core files such as
`model.c`, `classifier.c`, `rmsnorm.c`, `start.S`, and associated headers, and
adds F0/F1/U1 entry points and artifact-verification scripts. This establishes
that a future public source subset cannot be treated as a blind copy of either
repository. It does **not** yet establish redistribution clearance for each
file.

## Required audit before source inclusion

For each proposed file: record origin path/revision, Git authorship/history,
comparison against BNRV or any other reference used, third-party notices,
transformation, and final inclusion decision. In particular, reject or rewrite
any code copied from unlicensed BNRV sources. Keep the audit record adjacent to
the public source subset.
