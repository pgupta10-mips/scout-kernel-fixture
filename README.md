# kernel_fixture

A small INT8 and FP32 kernel library for an ARM SVE family target, for general testing. It
has SVE, SVE2 and SME2 kernels in one build, with one test per kernel.

- `src/dot_f32_sve.c`: FP32 dot product, SVE
- `src/add_s8_sve2.c`: saturating INT8 add, SVE2
- `src/gemm_s8_sme2.c`: INT8 GEMM, SME2
- `include/kernels.h`: public API
- `tests/`: reference checks for each kernel

Build: `cmake -S . -B build && cmake --build build && ctest --test-dir build`

## Layout

```
include/kernels.h         public API
src/dot_f32_sve.c         FP32 dot product, SVE
src/add_s8_sve2.c         saturating INT8 add, SVE2
src/gemm_s8_sme2.c        INT8 GEMM, SME2
tests/test_dot_f32.c      one test per kernel; each prints "<kernel>: PASS" and exits 0,
tests/test_add_s8.c       or prints "<kernel>: FAIL ..." and exits 1
tests/test_gemm_s8.c
CMakeLists.txt            builds the library and the three tests
```

## Running it through the port flow

Clone the repository to a folder the service can read and start a run on that folder:

```json
{"action": "invoke", "params": {"source_path": "/data/kernel-fixture", "mode": "repo"}}
```

Then ask for the state of the same session until it is `Complete` or `Error`:

```json
{"action": "status"}
```

A complete run reports three kernels: `dot_f32`, `add_s8` and `gemm_s8`.
