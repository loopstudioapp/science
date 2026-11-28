import Codes.Basic

/-!
# The [46,9,27] linear code over GF(5)

Generator matrix copied verbatim from `q5_46_9_27_w3.txt`
(first line `9 46`, then 9 rows of 46 entries in 0..4).
-/

open Matrix

namespace Codes.Q5_46_9_27

/-- Generator matrix of the [46,9,27] code over `ZMod 5`. -/
def G : Matrix (Fin 9) (Fin 46) (ZMod 5) :=
  !![4, 1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 3, 0, 2, 1, 3, 0, 4, 1, 4, 1, 3, 1, 4, 3, 3, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 2, 0, 0;
    0, 4, 1, 0, 0, 0, 0, 0, 0, 4, 2, 0, 3, 0, 2, 1, 3, 0, 0, 1, 4, 1, 3, 1, 4, 3, 3, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 2, 0;
    0, 0, 4, 1, 0, 0, 0, 0, 0, 0, 4, 2, 0, 3, 0, 2, 1, 3, 3, 0, 1, 4, 1, 3, 1, 4, 3, 2, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 0;
    0, 0, 0, 4, 1, 0, 0, 0, 0, 3, 0, 4, 2, 0, 3, 0, 2, 1, 3, 3, 0, 1, 4, 1, 3, 1, 4, 3, 2, 0, 1, 0, 2, 3, 3, 1, 1, 2, 0, 2, 1, 1, 1, 3, 4, 0;
    0, 0, 0, 0, 4, 1, 0, 0, 0, 1, 3, 0, 4, 2, 0, 3, 0, 2, 4, 3, 3, 0, 1, 4, 1, 3, 1, 1, 3, 2, 0, 1, 0, 2, 3, 3, 4, 1, 2, 0, 2, 1, 1, 1, 3, 0;
    0, 0, 0, 0, 0, 4, 1, 0, 0, 2, 1, 3, 0, 4, 2, 0, 3, 0, 1, 4, 3, 3, 0, 1, 4, 1, 3, 3, 1, 3, 2, 0, 1, 0, 2, 3, 3, 4, 1, 2, 0, 2, 1, 1, 1, 0;
    0, 0, 0, 0, 0, 0, 4, 1, 0, 0, 2, 1, 3, 0, 4, 2, 0, 3, 3, 1, 4, 3, 3, 0, 1, 4, 1, 3, 3, 1, 3, 2, 0, 1, 0, 2, 1, 3, 4, 1, 2, 0, 2, 1, 1, 0;
    0, 0, 0, 0, 0, 0, 0, 4, 1, 3, 0, 2, 1, 3, 0, 4, 2, 0, 1, 3, 1, 4, 3, 3, 0, 1, 4, 2, 3, 3, 1, 3, 2, 0, 1, 0, 1, 1, 3, 4, 1, 2, 0, 2, 1, 0;
    1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1]

/-- The same matrix stored as an array of natural numbers, for fast compiled evaluation.
(Evaluating `!![...]` literals goes through `Fin.cons` chains, which is very slow.) -/
def Gdata : Array (Array ℕ) :=
  #[
    #[4, 1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 3, 0, 2, 1, 3, 0, 4, 1, 4, 1, 3, 1, 4, 3, 3, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 2, 0, 0],
    #[0, 4, 1, 0, 0, 0, 0, 0, 0, 4, 2, 0, 3, 0, 2, 1, 3, 0, 0, 1, 4, 1, 3, 1, 4, 3, 3, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 2, 0],
    #[0, 0, 4, 1, 0, 0, 0, 0, 0, 0, 4, 2, 0, 3, 0, 2, 1, 3, 3, 0, 1, 4, 1, 3, 1, 4, 3, 2, 0, 1, 0, 2, 3, 3, 1, 3, 2, 0, 2, 1, 1, 1, 3, 4, 1, 0],
    #[0, 0, 0, 4, 1, 0, 0, 0, 0, 3, 0, 4, 2, 0, 3, 0, 2, 1, 3, 3, 0, 1, 4, 1, 3, 1, 4, 3, 2, 0, 1, 0, 2, 3, 3, 1, 1, 2, 0, 2, 1, 1, 1, 3, 4, 0],
    #[0, 0, 0, 0, 4, 1, 0, 0, 0, 1, 3, 0, 4, 2, 0, 3, 0, 2, 4, 3, 3, 0, 1, 4, 1, 3, 1, 1, 3, 2, 0, 1, 0, 2, 3, 3, 4, 1, 2, 0, 2, 1, 1, 1, 3, 0],
    #[0, 0, 0, 0, 0, 4, 1, 0, 0, 2, 1, 3, 0, 4, 2, 0, 3, 0, 1, 4, 3, 3, 0, 1, 4, 1, 3, 3, 1, 3, 2, 0, 1, 0, 2, 3, 3, 4, 1, 2, 0, 2, 1, 1, 1, 0],
    #[0, 0, 0, 0, 0, 0, 4, 1, 0, 0, 2, 1, 3, 0, 4, 2, 0, 3, 3, 1, 4, 3, 3, 0, 1, 4, 1, 3, 3, 1, 3, 2, 0, 1, 0, 2, 1, 3, 4, 1, 2, 0, 2, 1, 1, 0],
    #[0, 0, 0, 0, 0, 0, 0, 4, 1, 3, 0, 2, 1, 3, 0, 4, 2, 0, 1, 3, 1, 4, 3, 3, 0, 1, 4, 2, 3, 3, 1, 3, 2, 0, 1, 0, 1, 1, 3, 4, 1, 2, 0, 2, 1, 0],
    #[1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3, 3, 3, 3, 1]]

/-- The array copy agrees with `G` (checked by the kernel, no `native_decide`). -/
theorem G_eq_ofData : G = Codes.ofData 9 46 Gdata := by decide +kernel

/-- Exhaustive check over all 5^9 messages (compiled evaluation). -/
theorem check_Gdata : Codes.checkNat Gdata 9 46 27 = true := by native_decide

/-- **Minimum distance ≥ 27**: every nonzero message gives a codeword of Hamming weight ≥ 27. -/
theorem minWeight_ge : ∀ u : Fin 9 → ZMod 5, u ≠ 0 →
    27 ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card :=
  G_eq_ofData ▸ Codes.minDist_of_checkNat Gdata 9 46 27 check_Gdata

/-- An explicit message attaining weight exactly 27. -/
def u₀ : Fin 9 → ZMod 5 := ![0, 0, 0, 0, 1, 2, 3, 2, 0]

/-- **Minimum distance ≤ 27**: the witness `u₀` is nonzero and its codeword has weight exactly 27. -/
theorem witness : u₀ ≠ 0 ∧ (Finset.univ.filter fun j => (u₀ ᵥ* G) j ≠ 0).card = 27 := by
  decide +kernel

/-- The minimum distance is exactly 27, stated with Mathlib's `hammingNorm`. -/
theorem minDist_eq :
    (∀ u : Fin 9 → ZMod 5, u ≠ 0 → 27 ≤ hammingNorm (u ᵥ* G)) ∧
      ∃ u : Fin 9 → ZMod 5, u ≠ 0 ∧ hammingNorm (u ᵥ* G) = 27 :=
  ⟨minWeight_ge, u₀, witness.1, witness.2⟩

/-- The encoding map is injective (no nonzero message gives the zero word). -/
theorem vecMul_injective : Function.Injective G.vecMul :=
  Codes.vecMul_injective_of_minDist G 27 (by norm_num) minWeight_ge

/-- The generator matrix has full rank 9, i.e. the code has dimension 9. -/
theorem rank_G : G.rank = 9 :=
  Codes.rank_of_minDist G 27 (by norm_num) minWeight_ge

end Codes.Q5_46_9_27

#print axioms Codes.Q5_46_9_27.minWeight_ge
#print axioms Codes.Q5_46_9_27.witness
#print axioms Codes.Q5_46_9_27.minDist_eq
#print axioms Codes.Q5_46_9_27.rank_G
