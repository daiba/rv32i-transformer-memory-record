# Source inclusion audit

This register records a file-level screening decision before any implementation
source is copied into this repository. It is a provenance record, not legal
advice or a grant of rights in excluded material.

## Decision labels

- **Eligible, not included**: the reviewed evidence does not identify an
  excluded upstream source dependency in the file. Inclusion still requires a
  separate review of the exact copied bytes.
- **Pending**: do not copy the file. More provenance, comparison, or license
  evidence is required.
- **Excluded**: do not copy the file under the present publication boundary.

A Git author/history record is authorship evidence, not by itself proof that a
file is free of third-party material.

## SA-001 — U1 trusted-artifact verifier

| Field | Record |
|---|---|
| Candidate | `scripts/verify-u1-static-model-artifact.py` |
| Origin repository/revision | `02_transformer-minimum` at `afc6aec4d9d3c19c4435458f81afece70707d047` |
| Introduction revision | `8871d99028a6d29a0c374d8b466236c60941133f` (`experiments: add U1 trusted static view candidate`) |
| Git history observed | Introduced as a 43-line new file; its path history has the listed project author only. |
| Classification | Project-authored Python verification utility; it does not contain the artifact payload. |
| Transformation proposed | None. If included later, copy verbatim with an adjacent provenance record and MIT notice. |
| Dependencies | Python standard library only: `hashlib`, `struct`, `sys`, and `pathlib`. No dependency code is bundled. |
| Upstream comparison | The audited BNRV checkout (`81a498f9dabd4e9cf6ca10e424d0e6ad106dfb3e`) contains no file or identifier matching this verifier in the initial search. This is not a license finding for BNRV and does not clear any BNRV source. |
| Third-party/license finding | No third-party source text or notice was found in this candidate. BNRV remains excluded because its checkout has no identified explicit license. |
| Decision | **Eligible, not included.** The decision is limited to this verifier; it does not clear the BNQ1 artifact, the model implementation, generated fixtures, or any other source file. |

The verifier's fixed hash, byte count, and structural metadata identify the
excluded workload artifact. They are published as audit metadata only and do
not provide a right to obtain or redistribute that artifact.

## SA-002 — model interface and execution core

| Field | `src/model.c` | `include/model.h` |
|---|---|---|
| Origin repository/revision | `02_transformer-minimum` at `afc6aec4d9d3c19c4435458f81afece70707d047` | Same |
| Introduction evidence | Added as 532 lines in root revision `29065f21758cb38f91ae8cfc24440039fab49950`; later changed for F0/F1/U1 candidates, including `8871d99028a6d29a0c374d8b466236c60941133f`. | Added as 154 lines in the same root revision; later changed for F0/F1/U1 candidates, including `8871d99028a6d29a0c374d8b466236c60941133f`. |
| Internal relationship | Current bytes differ from the inspected `01_project` revision. `01_project` history traces its related implementation to `ea3589cb6d69af8f46f7246bcd108d33c8875236` and later authored changes. | Current bytes differ from the inspected `01_project` revision. Its related `01_project` history begins at the same parser/workspace phase and later authored changes. |
| Upstream comparison | The BNRV checkout contains `runbit.c` and `riscv/run.c`, which implement Transformer forward traversal using a different floating-point/raw-artifact program structure. This candidate implements a BNQ1 parser, fixed-point workspace, and trusted static view; no matching BNQ1 verifier/parser file was found. Functional concepts (Transformer forward, RMSNorm, attention, ternary projections) nevertheless overlap. | The interface defines BNQ1 layout, workspace, and forward APIs absent as matching headers in the inspected BNRV tree. Its terminology and workload semantics overlap with BNRV. |
| Third-party/license finding | BNRV has no explicit license identified in the audited checkout. A functional difference is not sufficient to establish independent authorship or redistribution clearance. | Same. |
| Decision | **Pending. Do not copy.** Require a function-level comparison record against BNRV and any other consulted reference, plus an authorship review or clean-room rewrite decision. | **Pending. Do not copy.** Require the same evidence and a compatible decision for the implementation it exposes. |

## SA-003 — fixed-point and attention primitives

| Field | `src/fixed_point.c`, `include/fixed_point.h` | `src/attention.c`, `include/attention.h` |
|---|---|---|
| Origin repository/revision | `02_transformer-minimum` at `afc6aec4d9d3c19c4435458f81afece70707d047`; each path was added in its root revision. | Same. |
| Internal origin evidence | Exact current bytes also occur in `01_project`: source at `2e638082fce88461a50c921bb9b33c6339bf70d0`, header at `1a28e8f6c025d7929d6d4fddc8a7849dcbdecfdb`. Their full path histories list the project author only. | Exact current bytes also occur in `01_project` at `2e638082fce88461a50c921bb9b33c6339bf70d0`. Their full path histories list the project author only. |
| Upstream comparison | Compared with the unlicensed BNRV `runbit.c`. This implementation is a Q20, saturating, shift/add integer arithmetic design with explicit two-word products; BNRV uses a different floating-point implementation. The comparison found no shared nontrivial source line (24 or more characters); this is supporting evidence, not a proof of non-derivation. | Compared with the unlicensed BNRV `runbit.c`. This implementation uses Q20 arithmetic, project-local cache/layout interfaces, and explicit RV32I helper avoidance; BNRV has a different floating-point forward structure. The same line-comparison diagnostic found no shared nontrivial source line. |
| Third-party/license finding | No third-party notice or source text is present in the files. BNRV terminology and the ternary model format remain references only; BNRV source itself remains excluded. | Same. |
| Decision | **Eligible, not included.** The decision covers these four exact files only. Any dependent LUT, vector, model, or artifact file needs its own audit. | **Eligible, not included.** The decision covers these four exact files only. Any dependent softmax, normalization, model, or artifact file needs its own audit. |

## SA-004 — remaining numerical primitives

All entries below were compared with the unlicensed BNRV `runbit.c`. The
comparison found no shared nontrivial source line (24 or more characters).
That is supporting evidence only; BNRV remains excluded and its absent license
is not cured by this result.

| Candidate pair | Origin and authorship evidence | Dependency / finding | Decision |
|---|---|---|---|
| `src/rmsnorm.c`, `include/rmsnorm.h` | Present in the `02_transformer-minimum` root revision and changed in `3d5f6dd67ee6654b686a0792937c8965568945e1`; related `01_project` paths began in `45922e313bc0bd7f9e2f4a2b1a1c8446bcfa168b`. Observed path histories name the project author only. | Q20 integer RMSNorm differs structurally from BNRV's floating-point implementation. | **Eligible, not included.** |
| `src/ffn.c`, `include/ffn.h` | Present in the `02_transformer-minimum` root revision; exact current bytes occur in `01_project` source at `2e638082fce88461a50c921bb9b33c6339bf70d0` and header at `1a28e8f6c025d7929d6d4fddc8a7849dcbdecfdb`. | Depends on `silu_lut_q20.h`, a generated LUT. That generated file is separately excluded pending an authored-method/reproducibility decision. | **Eligible, not included.** This does not clear the LUT. |
| `src/classifier.c`, `include/classifier.h` | Present in the `02_transformer-minimum` root revision; changed for XIP and streaming candidates in `3d5f6dd67ee6654b686a0792937c8965568945e1` and `fead1bcf7b8ee68e78593f32cf46b03dcf7d676d`. | Q20/integer classifier with direct little-endian access; no third-party notice found. | **Eligible, not included.** |
| `src/rope.c`, `include/rope.h` | Present in the `02_transformer-minimum` root revision; exact current bytes occur in `01_project` at `45922e313bc0bd7f9e2f4a2b1a1c8446bcfa168b`. | Q20 rotation primitive; no third-party notice found. | **Eligible, not included.** |
| `src/softmax.c`, `include/softmax.h` | Present in the `02_transformer-minimum` root revision; exact current bytes occur in `01_project` at `f9033c40ccbf774fd064e553fac6343133718b87`. | Depends on `softmax_lut_q20.h`, a generated LUT, which is excluded pending a separate decision. | **Eligible, not included.** This does not clear the LUT. |
| `src/ternary.c`, `include/ternary.h` | Present in the `02_transformer-minimum` root revision; exact current bytes occur in `01_project` at `b60b183ec4288c7be6ae5d42fb0a505f63c97ade`. | Packed-ternary dot product; no third-party notice found. | **Eligible, not included.** |

## SA-005 — platform, entry point, and build boundary

| Candidate | Origin and comparison evidence | Decision |
|---|---|---|
| `src/start.S` | `02_transformer-minimum` root source, with later stack-measurement/guard changes. Its history names the project author only. Comparison with BNRV `riscv/start.S` found distinct startup structure and no shared nontrivial source line; BNRV's source remains excluded. | **Eligible, not included.** |
| `src/linker.ld`, `src/linker-f0-stack-2k.ld` | The former exactly occurs in `01_project` revision `ea3589cb6d69af8f46f7246bcd108d33c8875236`; the latter was introduced in `02_transformer-minimum` revision `fead1bcf7b8ee68e78593f32cf46b03dcf7d676d`. Both differ structurally from BNRV `riscv/app.ld`, with no shared nontrivial source line in the comparison. | **Eligible, not included.** |
| `src/qemu.c`, `include/qemu.h`, `src/uart.c`, `include/uart.h`, `scripts/run-qemu-test.sh` | Exact bytes occur in `01_project` revisions `8ed02d8db367b36a5fd3b6a3250430d0c7cabdf0`, `b60b183ec4288c7be6ae5d42fb0a505f63c97ade`, and `de094e50f3c945d047b694a5ffabe721bf5f1766` respectively. No matching BNRV platform source file was found. They target documented QEMU `virt` / UART device interfaces and do not bundle third-party code. | **Eligible, not included.** |
| `src/u1_f1_static_view_main.c` | Introduced for F1 and changed for exp-059/060; observed history names the project author only. No matching BNRV test-entry file was found. It depends on the pending model core and on `u1_f1_incremental_fixture.h`, a generated fixture header that is excluded. | **Eligible, not included.** The entry source does not clear its core or fixture dependencies. |
| Existing `Makefile` | Project-authored history exists, but this 923-line file enumerates excluded artifacts, generated fixtures, historical candidates, and unaudited tools. Publishing it verbatim would create a misleading and non-self-contained public build surface. | **Excluded from the initial public subset.** Write a minimal public build file only after the selected source/dependency set is cleared. |

## SA-006 — LUT generation boundary

| Candidate | Evidence and dependency boundary | Decision |
|---|---|---|
| `tests/host/phase7_softmax_vectors.py` | Standalone 7-line Python standard-library generator. Its exact bytes occur in `01_project` revision `f9033c40ccbf774fd064e553fac6343133718b87`; observed history names the project author only. No matching LUT generator was found in BNRV. It deterministically renders `softmax_lut_q20.h` from the stated Q20 `exp` formula. | **Eligible, not included.** The generated header remains excluded; a future public build may generate it locally from an audited copy or a clean standalone replacement. |
| `tests/host/phase8_ffn_vectors.py` | Exact bytes occur in `01_project`; its path history begins at `ed6b413e8ad4552a604110b01349cde20e7efa00` and includes `05972708343a7ebc1688c4219843401da6bc94de`. No matching BNRV generator was found. It renders both the SiLU LUT and excluded JSON/C golden fixtures, and imports `phase5_rmsnorm_vectors.py`, which has not yet been audited. | **Pending. Do not copy.** Prefer an independently small SiLU-only generator over publishing this mixed LUT/fixture generator. |
| `tests/vectors/softmax_lut_q20.h`, `tests/vectors/silu_lut_q20.h` | Marked generated in their headers and reproducible from the associated generators. They are lookup-data outputs, not authored hand-maintained source. | **Excluded.** Do not commit them; do not treat a deterministic hash as a redistribution right. |
| `scripts/generate-silu-lut-q20.py` | New repository-authored, standalone Python standard-library generator. It was designed from the published mathematical specification, emits only a local ignored C header, and neither reads nor emits fixtures, predictions, artifacts, or restricted inputs. | **Included.** Its generated output remains excluded from Git. The specification deliberately makes no cross-runtime exact-byte portability claim. |

## SA-007 — clean-room model-core contract

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-model-core-contract.md`, `docs/clean-room-q20-primitive-contract.md`, `docs/clean-room-model-core-api.md` |
| Classification | Repository-authored design/documentation contracts, created in this repository; they contain no implementation source or artifact layout. |
| Inputs and exclusions | Derived only from the already public workload/accounting boundary and standalone mathematical definitions. They do not reproduce the pending `src/model.c` / `include/model.h`, generated fixture values, artifact bytes, or BNRV source. |
| Transformation proposed | None. A future implementation must be independently authored from this contract and independently audited. |
| Decision | **Included as documentation.** This decision does not clear any model-core implementation. |

## SA-008 — clean-room Q20 reference subset

| Field | Record |
|---|---|
| Candidate | `include/cleanroom_q20.h`, `src/cleanroom_q20.c`, `tests/host/test_cleanroom_q20.c`, `tests/rv32/start.S`, `tests/rv32/linker.ld`, `tests/rv32/test_cleanroom_q20.c`, `Makefile` |
| Classification | New repository-authored Q20 reference implementation, synthetic host/RV32I-QEMU tests, and minimal build entry. |
| Inputs and exclusions | Implemented from `docs/clean-room-q20-primitive-contract.md` and documented QEMU `virt` test-device behavior. It contains no model artifact, artifact layout, fixture, prediction, copied numerical primitive, or third-party source. |
| Dependencies | C11 implementation with standard headers only; host test uses the host C compiler. The RV32I test requires `riscv64-unknown-elf-gcc`, `qemu-system-riscv32`, and locally links the toolchain's `libgcc` because the explicit `int64_t` arithmetic may require helpers. No generated LUT is required; toolchain runtime/build outputs are not included. |
| Decision | **Included.** It validates only `cr_q20_v1`; it makes no historical `baseline_q20` equivalence or selected-workload claim. |

## SA-009 — clean-room synthetic state-machine subset

| Field | Record |
|---|---|
| Candidate | `include/cleanroom_synthetic_model.h`, `src/cleanroom_synthetic_model.c`, `tests/host/test_cleanroom_synthetic_model.c`, `tests/rv32/test_cleanroom_synthetic_model.c` |
| Classification | New repository-authored synthetic model-view/state-machine implementation and host/RV32I-QEMU tests. |
| Inputs and exclusions | Implemented from the public clean-room API/state contract. It uses no artifact layout, weights, model forward traversal, fixture, prediction, existing model core, or BNRV source. |
| Behavior boundary | It fills synthetic K/V-sized state deterministically to test initialization, reset, direct-token range rejection, capacity 16, and failure atomicity. It is not a Transformer implementation and does not execute a model artifact. |
| Decision | **Included.** This subset is public contract-test infrastructure only; it makes no selected-workload output or resource claim. |

## SA-010 — clean-room static model-view contract

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-static-model-view-contract.md` |
| Classification | Repository-authored design/documentation contract for a typed immutable model view. |
| Inputs and exclusions | Derived from the already public trusted-static-view, context-16, and K/V accounting boundary. It specifies semantic tensor roles and validated typed pointers, but contains no BNQ1 layout, offset, artifact byte, tensor payload, fixture, internal model-core source, or BNRV source. |
| Decision | **Included as documentation.** It does not clear a constructor, parser, projection encoding, or Transformer forward implementation. |

## SA-011 — clean-room typed static-view validator

| Field | Record |
|---|---|
| Candidate | `include/cleanroom_static_model_view.h`, `src/cleanroom_static_model_view.c`, `tests/host/test_cleanroom_static_model_view.c`, `Makefile` |
| Classification | New repository-authored typed-view validator and synthetic host test. |
| Inputs and exclusions | Implemented from the public static model-view contract. It validates dimensions, typed tensor descriptors, Q20-dense byte lengths, context capacity, and recognized profiles only. It contains no artifact constructor/parser, offsets, tensor payload, existing model core, fixture, or BNRV source. |
| Behavior boundary | The sole accepted projection profile is the newly specified Q20-dense synthetic profile. This validator cannot validate or execute the selected ternary model artifact, and a successful synthetic validation makes no historical equivalence claim. |
| Decision | **Included.** It is clean-room contract infrastructure, not a Transformer forward implementation. |

## SA-012 — clean-room Q20-dense projection subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-dense-projection-contract.md`, `include/cleanroom_q20_dense_projection.h`, `src/cleanroom_q20_dense_projection.c`, `tests/host/test_cleanroom_q20_dense_projection.c`, `tests/rv32/test_cleanroom_q20_dense_projection.c`, `Makefile` |
| Classification | New repository-authored Q20-dense projection contract, reference component, and synthetic host/RV32I-QEMU tests. |
| Inputs and exclusions | Implemented from the new public Q20 contract and typed-view interface. It contains no ternary packing, model weight, artifact-derived layout, fixture, existing projection primitive, or BNRV source. |
| Behavior boundary | Supports only row-major Q20-dense matrices with at most 4,096 input elements and an `int64_t` reference accumulator. It deliberately does not implement or claim compatibility with the selected model's ternary projections. |
| Decision | **Included.** It is a reusable clean-room component, not selected-workload inference evidence. |

## SA-013 — clean-room Q20 RMSNorm subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-rmsnorm-contract.md`, `include/cleanroom_q20_rmsnorm.h`, `src/cleanroom_q20_rmsnorm.c`, `tests/host/test_cleanroom_q20_rmsnorm.c`, `Makefile` |
| Classification | New repository-authored integer RMSNorm contract, reference component, and synthetic host test. |
| Inputs and exclusions | Implemented from a newly specified Q20 integer method. It contains no artifact-derived scale values, model layout, fixture, existing RMSNorm primitive, or BNRV source. |
| Behavior boundary | Supports the explicit `cr_q20_rmsnorm_v1` input/scale range and a 4,096-element maximum to keep its signed-64-bit accumulator safe. It does not claim `baseline_q20` or selected-artifact equivalence. |
| Decision | **Included.** It is a clean-room numerical component, not selected-workload inference evidence. |

## SA-014 — clean-room Q20 SiLU activation subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-silu-activation-contract.md`, `include/cleanroom_q20_silu.h`, `src/cleanroom_q20_silu.c`, `tests/host/test_cleanroom_q20_silu.c`, `Makefile` |
| Classification | New repository-authored SiLU lookup contract, activation component, synthetic host test, and local-generation build rule. |
| Inputs and exclusions | The component consumes only the local ignored output of the included authored generator. It contains no committed LUT header, model artifact, fixture, prediction, existing activation source, or BNRV source. |
| Behavior boundary | The generator's Python/libm output is not claimed to be exact-byte portable across runtimes. The component validates lookup/clamping against whichever local table was generated; it does not claim selected-artifact equivalence. |
| Decision | **Included.** The generated LUT header remains excluded from Git. |

## SA-015 — clean-room Q20 FFN subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-ffn-contract.md`, `include/cleanroom_q20_ffn.h`, `src/cleanroom_q20_ffn.c`, `tests/host/test_cleanroom_q20_ffn.c`, `Makefile` |
| Classification | New repository-authored synthetic gated-FFN contract, composition component, and host test. |
| Inputs and exclusions | Composes only the included authored Q20-dense projection and local generated SiLU lookup interfaces. It contains no model weight, ternary encoding, artifact layout, fixture, prediction, existing FFN source, or BNRV source. |
| Behavior boundary | Supports the `cr_q20_ffn_v1` synthetic profile only. Its workspace/output transaction rule does not establish selected-model behavior or resource accounting. |
| Decision | **Included.** It is clean-room composition infrastructure, not selected-workload inference evidence. |

## SA-016 — clean-room Q20 softmax subset

| Field | Record |
|---|---|
| Candidate | `scripts/generate-softmax-exp-lut-q20.py`, `docs/clean-room-q20-softmax-contract.md`, `include/cleanroom_q20_softmax.h`, `src/cleanroom_q20_softmax.c`, `tests/host/test_cleanroom_q20_softmax.c`, `Makefile` |
| Classification | New repository-authored exp-LUT generator, synthetic softmax contract/component, host test, and local-generation build rule. |
| Inputs and exclusions | Contains no committed LUT, artifact, fixture, prediction, existing softmax source, or BNRV source. |
| Behavior boundary | The local Python/libm LUT output is not claimed exact-byte portable. This is a synthetic stable softmax profile, not `baseline_q20` or selected-artifact equivalence. |
| Decision | **Included.** Generated output remains excluded from Git. |

## SA-017 — clean-room Q20 causal-attention subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-causal-attention-contract.md`, `include/cleanroom_q20_causal_attention.h`, `src/cleanroom_q20_causal_attention.c`, `tests/host/test_cleanroom_q20_causal_attention.c`, `Makefile` |
| Classification | New repository-authored synthetic causal-attention component and host test. |
| Inputs and exclusions | Composes only the included synthetic Q20 softmax and K/V cache APIs. It contains no RoPE, model projection, K/V artifact layout, fixture, prediction, existing attention source, or BNRV source. |
| Behavior boundary | Supports no-RoPE contiguous K/V state with at most 16 positions and 4,096 dimensions. It is not selected-workload attention or artifact-equivalence evidence. |
| Decision | **Included.** It is clean-room synthetic infrastructure only. |

## SA-018 — clean-room Q20 rotary-pair subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-rotary-contract.md`, `include/cleanroom_q20_rotary.h`, `src/cleanroom_q20_rotary.c`, `tests/host/test_cleanroom_q20_rotary.c`, `Makefile` |
| Classification | New repository-authored Q20 rotary-pair primitive and synthetic host test. |
| Inputs and exclusions | Uses caller-provided coefficients only; it contains no RoPE frequency schedule, artifact-derived table, fixture, existing RoPE source, or BNRV source. |
| Decision | **Included.** It is not a selected-model RoPE implementation or equivalence claim. |

## SA-019 — clean-room K/V cache subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-kv-cache-contract.md`, `include/cleanroom_kv_cache.h`, `src/cleanroom_kv_cache.c`, `tests/host/test_cleanroom_kv_cache.c`, `Makefile` |
| Classification | New repository-authored synthetic K/V state contract, component, and host test. |
| Inputs and exclusions | Contains no artifact layout, model cache payload, fixture, existing cache source, or BNRV source. |
| Decision | **Included.** It is synthetic state infrastructure only. |

## SA-020 — clean-room synthetic Transformer-layer contract

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-synthetic-transformer-layer-contract.md` |
| Classification | Repository-authored assembly/design contract. |
| Inputs and exclusions | Composes only public synthetic component contracts. It has no artifact layout, weight, fixture, existing model core, or BNRV source. |
| Decision | **Included as documentation.** It does not clear a Transformer-layer implementation or selected-artifact compatibility. |

## SA-021 — clean-room Q/K/V attention path

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-qkv-attention-contract.md`, `include/cleanroom_q20_qkv_attention.h`, `src/cleanroom_q20_qkv_attention.c`, `tests/host/test_cleanroom_q20_qkv_attention.c`, `Makefile` |
| Classification | New repository-authored synthetic composition component and host test. |
| Inputs and exclusions | Composes only included dense projection, K/V cache, and synthetic attention APIs; no model weight, artifact layout, fixture, existing model core, or BNRV source. |
| Decision | **Included.** It is not a complete transactional Transformer layer or selected-workload inference. |

## SA-022 — clean-room Q20 projection/residual subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-residual-contract.md`, `include/cleanroom_q20_residual.h`, `src/cleanroom_q20_residual.c`, `tests/host/test_cleanroom_q20_residual.c`, `Makefile` |
| Classification | New repository-authored synthetic projection/residual component and host test. |
| Inputs and exclusions | Composes only included Q20-dense projection; no model weight, artifact layout, fixture, existing residual source, or BNRV source. |
| Decision | **Included.** It is not selected-workload inference evidence. |

## SA-023 — clean-room Q20 attention-block subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-attention-block-contract.md`, `include/cleanroom_q20_attention_block.h`, `src/cleanroom_q20_attention_block.c`, `tests/host/test_cleanroom_q20_attention_block.c`, `Makefile` |
| Classification | New repository-authored synthetic attention-block composition and host test. |
| Inputs and exclusions | Composes included synthetic components only; no artifact, model weight, fixture, existing model core, or BNRV source. |
| Decision | **Included.** Not a complete Transformer layer or selected-workload evidence. |

## SA-024 — clean-room Q20 FFN-block subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-ffn-block-contract.md`, `include/cleanroom_q20_ffn_block.h`, `src/cleanroom_q20_ffn_block.c`, `tests/host/test_cleanroom_q20_ffn_block.c`, `Makefile` |
| Classification | New repository-authored synthetic RMSNorm/FFN/residual composition and host test. |
| Inputs and exclusions | Composes included synthetic components only; no model scale/weight, artifact, fixture, existing model core, or BNRV source. |
| Decision | **Included.** Not selected-workload evidence. |

## SA-025 — clean-room Q20 synthetic-layer subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-layer-contract.md`, `include/cleanroom_q20_layer.h`, `src/cleanroom_q20_layer.c`, `tests/host/test_cleanroom_q20_layer.c`, `tests/rv32/test_cleanroom_q20_layer.c`, `Makefile` |
| Classification | New repository-authored synthetic layer composition and host/RV32I-QEMU tests. |
| Inputs and exclusions | Composes included synthetic components only; no artifact, model weight, fixture, existing model core, or BNRV source. |
| Decision | **Included.** Not selected-workload evidence. |

## SA-026 — clean-room synthetic model-runner contract

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-synthetic-model-runner-contract.md` |
| Classification | Repository-authored design contract. |
| Inputs and exclusions | Derived only from public synthetic component contracts; no artifact, tokenizer, fixture, existing model core, or BNRV source. |
| Decision | **Included as documentation.** Does not clear a selected-artifact runner. |

## SA-027 — clean-room Q20 embedding subset

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-embedding-contract.md`, `include/cleanroom_q20_embedding.h`, `src/cleanroom_q20_embedding.c`, `tests/host/test_cleanroom_q20_embedding.c`, `Makefile` |
| Classification | New repository-authored typed Q20 embedding lookup and host test. |
| Inputs and exclusions | No tokenizer, artifact-derived embedding, fixture, existing model core, or BNRV source. |
| Decision | **Included.** Synthetic runner infrastructure only. |

## Repository-history limitation

`01_project` and `02_transformer-minimum` have separate Git root histories;
their revisions cannot be compared as one ancestor/descendant range. Similar
paths, matching bytes, or a sole-author history therefore establish neither
file provenance nor redistribution clearance. Each future candidate must be
compared by content and by its own history.

## Next audit set

The remaining exp-060 dependencies (`attention`, normalization, FFN,
classifier, fixed-point, platform startup, linker, and fixture paths) are
**Pending**. They must be traced through both internal repositories and
compared against relevant upstream references before any source inclusion
decision.

## SA-028 — clean-room Q20 classifier and synthetic runner

| Field | Record |
|---|---|
| Candidate | `docs/clean-room-q20-classifier-contract.md`, `include/cleanroom_q20_classifier.h`, `src/cleanroom_q20_classifier.c`, `tests/host/test_cleanroom_q20_classifier.c`, `include/cleanroom_synthetic_runner.h`, `src/cleanroom_synthetic_runner.c`, `tests/host/test_cleanroom_synthetic_runner.c`, `tests/rv32/test_cleanroom_synthetic_runner.c`, and `Makefile` additions. |
| Classification | New repository-authored Q20-dense classifier/lowest-index argmax and synthetic end-to-end runner, contracts, tests, and build rules. |
| Inputs and exclusions | Composes only included typed embedding, Q20-dense projection, synthetic layer, K/V cache, and generated local LUT interfaces. It contains no artifact tensor, tokenizer, fixture/prediction data, BNQ1 layout, ternary encoding, existing model core, or BNRV source. |
| Behavior boundary | The classifier's equal-score rule selects the lowest token ID. The runner uses caller-owned workspace and cache, accepts only a shaped Q20-dense synthetic view, and rolls back newly appended per-layer K/V entries if a subsequent layer or classifier fails. Tests use a tiny authored two-token view only. |
| Decision | **Included.** This is synthetic clean-room infrastructure, not selected-workload inference, `baseline_q20` equivalence, or a general tokenizer/generation implementation. |
