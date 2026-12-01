# Local SiLU Q20 lookup-table specification

This specification defines a repository-authored method for generating a
**local build input**. The resulting header is generated data and is not
committed or distributed by this repository. It is not a model artifact,
fixture, prediction, or claim that a particular historical generated header
may be redistributed.

The reference implementation is
[`scripts/generate-silu-lut-q20.py`](../scripts/generate-silu-lut-q20.py).
It has no inputs other than its own constants and Python's standard library.

## Mathematical definition

For each integer `n` from `-2048` through `2048`, inclusive, sample

```text
x = n / 256
silu(x) = x / (1 + exp(-x))
q20(n) = round(silu(x) * 2^20)
```

The resulting table has 4,097 signed 32-bit entries. Thus:

| Property | Value |
|---|---:|
| Q format scale | `2^20 = 1,048,576` |
| domain | `[-8, +8]` |
| sample step | `1/256` |
| sample rule | both endpoints included; ascending `n` |
| clipping | no extra clipping is applied when constructing the table |
| rounding rule | Python `round()`: nearest, ties to even |

A consumer needing a value outside this domain must define its own explicit
clamp or interpolation policy. This generator deliberately does neither.

## Output contract

By default the generator writes the ignored path
`build/generated/silu_lut_q20.h`. It emits a C header containing the constants
above and `static const int32_t silu_lut_q20[4097]`. The header is a
convenience build product; it is not part of the repository's public source
or artifact inventory.

```sh
python3 scripts/generate-silu-lut-q20.py
# optionally choose another local path:
python3 scripts/generate-silu-lut-q20.py --output /tmp/silu_lut_q20.h
```

## Reproducibility boundary

The method is specified, but this repository does **not** claim exact-byte
portability across Python implementations, Python versions, C libraries, or
platform math libraries. `math.exp()` is implementation-provided and the
specification intentionally does not freeze a libm implementation or a
correctly-rounded exponential algorithm. A consumer requiring byte identity
must record its Python implementation/version, platform, and output hash (or
supply a separately reviewed deterministic numerical implementation).
