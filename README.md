# RV32I Transformer Minimum

RV32I だけで固定小型 Transformer workload を実行する際、実装側のメモリを
どこまで削減できるかを記録する研究リポジトリです。

本リポジトリが公開するのは、**claim、workload contract、resource accounting、
provenance、再現手順**です。モデル artifact、checkpoint、raw export、tokenizer、
dataset、および `BNRV` clone は配布しません。

## Selected result

Selected configuration: `u1_exp049_selected_historical_q20_f1_context16_trusted_static_view`
(exp-060; closure exp-061).

| Resource class | Bytes | Boundary |
|---|---:|---|
| Program ROM | 44,612 | `.text` + non-model `.rodata` |
| Model ROM | 728,116 | complete fixed BNQ1, XIP/read-only |
| mutable `.bss` | 71,124 | 5,568 workspace + 65,536 K/V + 20 control/diagnostics |
| K/V cache | 65,536 | 8 layers × 16 positions × 64 KV dimensions × K/V × 4 B |
| stack reservation | 2,048 | guarded target reservation |
| observed stack high-water | 776 | fixed fixture/toolchain observation |

The fixed U1 BNQ1 identity is SHA-256
`b41d52b5ebabb645a0b741e757356266b24cacb2f05cc08fc5772774c23efd14`,
728,116 bytes. The hash identifies the workload artifact; it is **not** a
right to obtain or redistribute it.

## Scope and limits

- Workload: direct token IDs; deterministic `baseline_q20` semantics;
  complete incremental causal forward; implementation context capacity 16;
  RV32I/ILP32/bare metal.
- The artifact declares maximum context 512, which is distinct from the
  implementation cache capacity 16.
- The selected exp-060 build verifies a pinned artifact before build/test, then
  uses a trusted static view. It does not provide target-runtime malformed
  artifact rejection.
- exp-059 remains a valid runtime-parser alternative (Program ROM 46,100 B)
  when target-side BNQ1 structural validation is required.
- This is not a lower bound, general language-capability result, tokenizer or
  generation implementation, cycle/throughput/energy result, or physical-area
  claim.

See [claims and scope](docs/claims-and-scope.md), the
[publication inventory](docs/provenance-inventory.md), the
[file-level source audit](docs/source-audit.md), the
[artifact-free reproduction tiers](docs/reproduction-tiers.md), the local
[SiLU LUT specification](docs/silu-lut-q20-specification.md), the
[clean-room Q20 primitive contract](docs/clean-room-q20-primitive-contract.md),
the [clean-room model-core/API contracts](docs/clean-room-model-core-contract.md),
the [clean-room static model-view contract](docs/clean-room-static-model-view-contract.md),
the [synthetic Transformer-layer assembly contract](docs/clean-room-synthetic-transformer-layer-contract.md),
and the [synthetic model-runner contract](docs/clean-room-synthetic-model-runner-contract.md),
the [Q20-dense classifier contract](docs/clean-room-q20-classifier-contract.md).

## Public synthetic Q20 check

The repository-authored `cr_q20_v1` reference implementation and its synthetic
host test do not need a model artifact or fixture:

```sh
make test-q20
make test-synthetic-model
make test-static-model-view
make test-q20-dense-projection
make test-q20-rmsnorm
make test-q20-silu
make test-q20-ffn
make test-q20-softmax
make test-q20-causal-attention
make test-q20-rotary
make test-kv-cache
make test-q20-qkv-attention
make test-q20-residual
make test-q20-attention-block
make test-q20-ffn-block
make test-q20-layer
make test-q20-embedding
make test-q20-classifier
make test-synthetic-runner
make test-q20-rv32
make test-q20-dense-projection-rv32
make test-q20-layer-rv32
make test-synthetic-model-rv32
make test-synthetic-runner-rv32
```

`test-static-model-view` validates a small synthetic typed tensor view without
an artifact. `test-q20-dense-projection` validates the separately defined
Q20-dense synthetic profile; it is not the selected ternary projection
encoding. `test-q20-rmsnorm` validates a separately specified synthetic
integer RMSNorm profile. `test-q20-silu` locally generates an ignored SiLU
LUT header before validating the specified lookup rule. `test-q20-ffn` composes
only the synthetic Q20-dense and SiLU components. `test-q20-softmax` locally generates its ignored exp LUT. `test-q20-causal-attention` validates a synthetic no-RoPE causal attention component. `test-q20-rotary` validates a caller-coefficient rotary primitive, not an artifact-derived RoPE schedule. The last four commands cross-compile the synthetic checks for `rv32i`/`ilp32`
and run them on QEMU `virt`; they need `riscv64-unknown-elf-gcc` and
`qemu-system-riscv32`. The second command checks the clean-room API's synthetic state machine:
initialization, reset, invalid token, capacity, and failure-atomicity
behavior. `test-q20-classifier` checks Q20-dense scores and the lowest-token-ID
tie break. `test-synthetic-runner` performs a tiny authored Q20-dense,
two-token/one-layer end-to-end synthetic step; it has caller-owned workspace
and K/V cache, and checks reset, transaction rollback, and capacity behavior.
Neither command performs inference on the selected workload. A passing result
is not a reproduction of the selected U1 workload or evidence of historical
`baseline_q20` equivalence.

## Licensing

Repository-authored code/scripts are [MIT](LICENSE). Repository-authored
documentation/tables/figures are [CC BY 4.0](LICENSES/CC-BY-4.0.txt). These
licenses apply only to material for which this repository has authority to
grant them. See [NOTICE.md](NOTICE.md) and [THIRD_PARTY.md](THIRD_PARTY.md).
