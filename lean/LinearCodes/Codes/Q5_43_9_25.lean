import Codes.Basic

/-!
# The [43,9,25] linear code over GF(5)

Generator matrix copied verbatim from `q5_43_9_25_r2w3.txt`
(first line `9 43`, then 9 rows of 43 entries in 0..4).
-/

open Matrix

namespace Codes.Q5_43_9_25

/-- Generator matrix of the [43,9,25] code over `ZMod 5`. -/
def G : Matrix (Fin 9) (Fin 43) (ZMod 5) :=
  !![4, 1, 0, 0, 0, 0, 0, 0, 4, 3, 2, 0, 4, 0, 1, 1, 1, 3, 1, 2, 0, 3, 0, 0, 1, 0, 3, 1, 4, 2, 1, 3, 4, 1, 1, 0, 2, 4, 0, 3, 0, 0, 0;
    0, 4, 1, 0, 0, 0, 0, 0, 1, 4, 3, 2, 0, 4, 0, 1, 0, 1, 3, 1, 2, 0, 3, 0, 3, 1, 0, 3, 1, 4, 2, 1, 3, 4, 1, 1, 0, 2, 4, 0, 0, 0, 0;
    0, 0, 4, 1, 0, 0, 0, 0, 1, 1, 4, 3, 2, 0, 4, 0, 0, 0, 1, 3, 1, 2, 0, 3, 1, 3, 1, 0, 3, 1, 4, 2, 0, 3, 4, 1, 1, 0, 2, 4, 0, 0, 0;
    0, 0, 0, 4, 1, 0, 0, 0, 0, 1, 1, 4, 3, 2, 0, 4, 3, 0, 0, 1, 3, 1, 2, 0, 2, 1, 3, 1, 0, 3, 1, 4, 4, 0, 3, 4, 1, 1, 0, 2, 0, 0, 0;
    0, 0, 0, 0, 4, 1, 0, 0, 4, 0, 1, 1, 4, 3, 2, 0, 0, 3, 0, 0, 1, 3, 1, 2, 4, 2, 1, 3, 1, 0, 3, 1, 2, 4, 0, 3, 4, 1, 1, 0, 0, 0, 0;
    0, 0, 0, 0, 0, 4, 1, 0, 0, 4, 0, 1, 1, 4, 3, 2, 2, 0, 3, 0, 0, 1, 3, 1, 1, 4, 2, 1, 3, 1, 0, 3, 0, 2, 4, 0, 3, 4, 1, 1, 0, 0, 0;
    0, 0, 0, 0, 0, 0, 4, 1, 2, 0, 4, 0, 1, 1, 4, 3, 1, 2, 0, 3, 0, 0, 1, 3, 3, 1, 4, 2, 1, 3, 1, 0, 1, 0, 2, 4, 0, 3, 4, 1, 0, 0, 0;
    1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3;
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 4]

/-- The same matrix stored as an array of natural numbers, for fast compiled evaluation.
(Evaluating `!![...]` literals goes through `Fin.cons` chains, which is very slow.) -/
def Gdata : Array (Array ℕ) :=
  #[
    #[4, 1, 0, 0, 0, 0, 0, 0, 4, 3, 2, 0, 4, 0, 1, 1, 1, 3, 1, 2, 0, 3, 0, 0, 1, 0, 3, 1, 4, 2, 1, 3, 4, 1, 1, 0, 2, 4, 0, 3, 0, 0, 0],
    #[0, 4, 1, 0, 0, 0, 0, 0, 1, 4, 3, 2, 0, 4, 0, 1, 0, 1, 3, 1, 2, 0, 3, 0, 3, 1, 0, 3, 1, 4, 2, 1, 3, 4, 1, 1, 0, 2, 4, 0, 0, 0, 0],
    #[0, 0, 4, 1, 0, 0, 0, 0, 1, 1, 4, 3, 2, 0, 4, 0, 0, 0, 1, 3, 1, 2, 0, 3, 1, 3, 1, 0, 3, 1, 4, 2, 0, 3, 4, 1, 1, 0, 2, 4, 0, 0, 0],
    #[0, 0, 0, 4, 1, 0, 0, 0, 0, 1, 1, 4, 3, 2, 0, 4, 3, 0, 0, 1, 3, 1, 2, 0, 2, 1, 3, 1, 0, 3, 1, 4, 4, 0, 3, 4, 1, 1, 0, 2, 0, 0, 0],
    #[0, 0, 0, 0, 4, 1, 0, 0, 4, 0, 1, 1, 4, 3, 2, 0, 0, 3, 0, 0, 1, 3, 1, 2, 4, 2, 1, 3, 1, 0, 3, 1, 2, 4, 0, 3, 4, 1, 1, 0, 0, 0, 0],
    #[0, 0, 0, 0, 0, 4, 1, 0, 0, 4, 0, 1, 1, 4, 3, 2, 2, 0, 3, 0, 0, 1, 3, 1, 1, 4, 2, 1, 3, 1, 0, 3, 0, 2, 4, 0, 3, 4, 1, 1, 0, 0, 0],
    #[0, 0, 0, 0, 0, 0, 4, 1, 2, 0, 4, 0, 1, 1, 4, 3, 1, 2, 0, 3, 0, 0, 1, 3, 3, 1, 4, 2, 1, 3, 1, 0, 1, 0, 2, 4, 0, 3, 4, 1, 0, 0, 0],
    #[1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3],
    #[1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 4]]

/-- The array copy agrees with `G` (checked by the kernel, no `native_decide`). -/
theorem G_eq_ofData : G = Codes.ofData 9 43 Gdata := by decide +kernel

/-- Exhaustive check over all 5^9 messages (compiled evaluation). -/
theorem check_Gdata : Codes.checkNat Gdata 9 43 25 = true := by native_decide

/-- **Minimum distance ≥ 25**: every nonzero message gives a codeword of Hamming weight ≥ 25. -/
theorem minWeight_ge : ∀ u : Fin 9 → ZMod 5, u ≠ 0 →
    25 ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card :=
  G_eq_ofData ▸ Codes.minDist_of_checkNat Gdata 9 43 25 check_Gdata

/-- An explicit message attaining weight exactly 25. -/
def u₀ : Fin 9 → ZMod 5 := ![0, 0, 0, 0, 1, 2, 3, 0, 0]

/-- **Minimum distance ≤ 25**: the witness `u₀` is nonzero and its codeword has weight exactly 25. -/
theorem witness : u₀ ≠ 0 ∧ (Finset.univ.filter fun j => (u₀ ᵥ* G) j ≠ 0).card = 25 := by
  decide +kernel

/-- The minimum distance is exactly 25, stated with Mathlib's `hammingNorm`. -/
theorem minDist_eq :
    (∀ u : Fin 9 → ZMod 5, u ≠ 0 → 25 ≤ hammingNorm (u ᵥ* G)) ∧
      ∃ u : Fin 9 → ZMod 5, u ≠ 0 ∧ hammingNorm (u ᵥ* G) = 25 :=
  ⟨minWeight_ge, u₀, witness.1, witness.2⟩

/-- The encoding map is injective (no nonzero message gives the zero word). -/
theorem vecMul_injective : Function.Injective G.vecMul :=
  Codes.vecMul_injective_of_minDist G 25 (by norm_num) minWeight_ge

/-- The generator matrix has full rank 9, i.e. the code has dimension 9. -/
theorem rank_G : G.rank = 9 :=
  Codes.rank_of_minDist G 25 (by norm_num) minWeight_ge

end Codes.Q5_43_9_25

#print axioms Codes.Q5_43_9_25.minWeight_ge
#print axioms Codes.Q5_43_9_25.witness
#print axioms Codes.Q5_43_9_25.minDist_eq
#print axioms Codes.Q5_43_9_25.rank_G
