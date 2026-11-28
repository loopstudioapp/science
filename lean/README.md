# Lean formalizations

Two small Lean 4 projects certify some of the codes in this repository.

| Project | Results | Statement | Toolchain |
|---|---|---|---|
| [`LinearCodes/`](LinearCodes/) | [33,8,19]₅, [46,9,27]₅, [80,9,52]₅, [43,9,25]₅ (family [001](../results/001-linear-codes/)) | The generator matrix (copied verbatim from the `.txt` file) has rank k and every nonzero codeword has Hamming weight ≥ d, with a witness of weight exactly d | Lean 4 + Mathlib, see `lean-toolchain` and `lake-manifest.json` |
| [`MixedCodes/`](MixedCodes/) | N(5,9,7) ≥ 78, N(4,10,7) ≥ 89, N(5,8,7) ≥ 40 (family [003](../results/003-mixed-binary-ternary-codes/)) | A Boolean checker is proved sound, and `check code = true` is proved by `decide +kernel` | core Lean 4 only |

`LinearCodes/unbuilt/Q5_91_11_56.lean` was generated for [91,11,56]₅ but has not been built, because the build needs several CPU hours. The remaining codes in families 001 and 002 have no Lean proof yet. They are verified by two independent exhaustive programs.

## Building

```sh
cd lean/LinearCodes
lake exe cache get   # Mathlib cache
lake build           # about 10-20 minutes per GF(5) code
```

```sh
cd lean/MixedCodes
lean N_5_9_7.lean    # a few seconds each; prints nothing on success
```

Build logs from our runs are in `LinearCodes/build_output*.txt`. No proof uses `sorry`.

**Trust note.** The exhaustive part of the `LinearCodes` proofs, that is, a Boolean check over all 5^k messages, is established by `native_decide`. So those theorems also depend on the auxiliary axiom `..._native.native_decide.ax_...` and trust the Lean compiler, as `#print axioms` shows in the build logs. The witness of weight exactly d, and the agreement between the array copy and the matrix `G`, are kernel-checked. The `MixedCodes` certificates use `decide +kernel` and depend only on `propext` and `Quot.sound`.
