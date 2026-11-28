# Lean 4 verification of four GF(5) record codes

Machine-checked in Lean 4 + Mathlib:

| File | Code | Source generator matrix |
|---|---|---|
| `Codes/Q5_33_8_19.lean` | [33,8,19] over `ZMod 5` | `results/001-linear-codes/generators/q5_33_8_19_w2.txt` |
| `Codes/Q5_46_9_27.lean` | [46,9,27] over `ZMod 5` | `results/001-linear-codes/generators/q5_46_9_27_w3.txt` |
| `Codes/Q5_80_9_52.lean` | [80,9,52] over `ZMod 5` | `results/001-linear-codes/generators/q5_80_9_52_w3.txt` (built 2026-11-27, 12.5 min; same axioms pattern; generated with mklean.py) |
| `Codes/Q5_43_9_25.lean` | [43,9,25] over `ZMod 5` | `results/001-linear-codes/generators/q5_43_9_25_r2w3.txt` (built 2026-11-28, 16 min wall / 7 min CPU; same axioms pattern; mklean.py; log build_output_43_9_25.txt) |

The matrix `G` in each file is the `!![...]` literal copied verbatim from the source file
(cross-checked entry by entry against the `.txt` files by a script).

## Main theorems (namespace `Codes.Q5_33_8_19`; the other file is the same with 9, 46, 27)

```lean
def G : Matrix (Fin 8) (Fin 33) (ZMod 5) := !![...]

-- minimum distance ≥ 19 (exhaustive over all 5^8 messages)
theorem minWeight_ge : ∀ u : Fin 8 → ZMod 5, u ≠ 0 →
    19 ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card

def u₀ : Fin 8 → ZMod 5 := ![0, 0, 0, 0, 1, 0, 2, 3]
-- minimum distance ≤ 19 (explicit witness, kernel-checked, no native_decide)
theorem witness : u₀ ≠ 0 ∧ (Finset.univ.filter fun j => (u₀ ᵥ* G) j ≠ 0).card = 19

-- combined, using Mathlib's hammingNorm
theorem minDist_eq :
    (∀ u : Fin 8 → ZMod 5, u ≠ 0 → 19 ≤ hammingNorm (u ᵥ* G)) ∧
      ∃ u : Fin 8 → ZMod 5, u ≠ 0 ∧ hammingNorm (u ᵥ* G) = 19

theorem vecMul_injective : Function.Injective G.vecMul
theorem rank_G : G.rank = 8
```

For `Codes.Q5_46_9_27`: `G : Matrix (Fin 9) (Fin 46) (ZMod 5)`, bound 27,
witness `u₀ = ![0, 0, 0, 0, 1, 2, 3, 2, 0]`, `rank_G : G.rank = 9`.

## How the exhaustive part is proved

`Codes/Basic.lean` (generic, no `native_decide`):

* `decode k i : Fin k → ZMod 5` — base-5 digits of `i`.
* `checkNat data k n d : Bool` — loops over all `i < 5^k`, `i ≠ 0`, and checks that the
  codeword of `decode k i` (computed with plain `ℕ` arithmetic mod 5 on an
  `Array (Array ℕ)` copy of the matrix) has at least `d` nonzero coordinates.
* `minDist_of_checkNat` (proved): `checkNat data k n d = true →
  ∀ u ≠ 0, d ≤ #{j | (u ᵥ* ofData k n data) j ≠ 0}`.
  Completeness of the enumeration uses Mathlib's `finFunctionFinEquiv`
  (`(Fin k → Fin 5) ≃ Fin (5^k)`); the ℕ-vs-`ZMod 5` bridge is `wt_eq_wtNat`.
* `vecMul_injective_of_minDist`, `rank_of_minDist` (proved): min weight `d > 0` ⇒
  injective encoding ⇒ rows linearly independent ⇒ `G.rank = k`.

Per code file:

* `G_eq_ofData : G = Codes.ofData k n Gdata` — by `decide +kernel` (kernel, no native code).
* `check_Gdata : Codes.checkNat Gdata k n d = true` — the **only** `native_decide`.
* `witness` — by `decide +kernel`.

## Build

Toolchain `leanprover/lean4:v4.37.0-rc1`, Mathlib rev `b108da25f50641d5449257791381d6d9fa8b67c2`
(pinned in `lakefile.toml` / `lake-manifest.json`).

```sh
lake exe cache get        # prebuilt Mathlib oleans; do not build Mathlib from source
lake build Codes
```

Build time (Lean files only, 4-core machine shared with other jobs, 2 Lean processes):
`Codes.Basic` 3.3 s, `Codes.Q5_33_8_19` 73 s, `Codes.Q5_46_9_27` 490 s;
whole `lake build Codes` 8 min 27 s wall clock.

## `#print axioms` output (printed during the build)

```
'Codes.Q5_33_8_19.minWeight_ge' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_33_8_19.check_Gdata._native.native_decide.ax_1_1]
'Codes.Q5_33_8_19.witness' depends on axioms: [propext, Classical.choice, Quot.sound]
'Codes.Q5_33_8_19.minDist_eq' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_33_8_19.check_Gdata._native.native_decide.ax_1_1]
'Codes.Q5_33_8_19.rank_G' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_33_8_19.check_Gdata._native.native_decide.ax_1_1]

'Codes.Q5_46_9_27.minWeight_ge' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_46_9_27.check_Gdata._native.native_decide.ax_1_1]
'Codes.Q5_46_9_27.witness' depends on axioms: [propext, Classical.choice, Quot.sound]
'Codes.Q5_46_9_27.minDist_eq' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_46_9_27.check_Gdata._native.native_decide.ax_1_1]
'Codes.Q5_46_9_27.rank_G' depends on axioms: [propext, Classical.choice, Quot.sound,
 Codes.Q5_46_9_27.check_Gdata._native.native_decide.ax_1_1]
```

`propext`, `Classical.choice`, `Quot.sound` are Lean's standard axioms. The extra axiom
`..._native.native_decide.ax_1_1` is how this Lean version records a `native_decide` call:
it asserts `Codes.checkNat Gdata k n d = true` on the strength of evaluating it with the
compiler/interpreter, which is trusted code outside the kernel. It is used only by
`check_Gdata`, so it covers just the exhaustive loop. The witness (upper bound) and the
`G = ofData Gdata` link are checked by the kernel alone. No `sorry`.
