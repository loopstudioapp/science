import Codes.Basic

/-!
# The [33,8,19] linear code over GF(5)

Generator matrix copied verbatim from `q5_33_8_19_w2.txt`
(first line `8 33`, then 8 rows of 33 entries in 0..4).
-/

open Matrix

namespace Codes.Q5_33_8_19

/-- Generator matrix of the [33,8,19] code over `ZMod 5`. -/
def G : Matrix (Fin 8) (Fin 33) (ZMod 5) :=
  !![1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1, 0, 1, 1, 2, 2, 3, 4, 2, 2, 4, 0, 0, 3, 2, 1, 2, 4, 1, 1, 3, 0, 1;
    0, 1, 0, 0, 0, 0, 0, 0, 2, 2, 0, 1, 0, 1, 1, 2, 3, 3, 4, 2, 2, 4, 0, 0, 0, 2, 1, 2, 4, 1, 1, 3, 4;
    0, 0, 1, 0, 0, 0, 0, 0, 2, 2, 2, 0, 1, 0, 1, 1, 0, 3, 3, 4, 2, 2, 4, 0, 3, 0, 2, 1, 2, 4, 1, 1, 1;
    0, 0, 0, 1, 0, 0, 0, 0, 1, 2, 2, 2, 0, 1, 0, 1, 0, 0, 3, 3, 4, 2, 2, 4, 1, 3, 0, 2, 1, 2, 4, 1, 4;
    0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 2, 2, 2, 0, 1, 0, 4, 0, 0, 3, 3, 4, 2, 2, 1, 1, 3, 0, 2, 1, 2, 4, 1;
    0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 2, 2, 2, 0, 1, 2, 4, 0, 0, 3, 3, 4, 2, 4, 1, 1, 3, 0, 2, 1, 2, 4;
    0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 2, 2, 2, 0, 2, 2, 4, 0, 0, 3, 3, 4, 2, 4, 1, 1, 3, 0, 2, 1, 1;
    0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 2, 2, 2, 4, 2, 2, 4, 0, 0, 3, 3, 1, 2, 4, 1, 1, 3, 0, 2, 4]

/-- The same matrix stored as an array of natural numbers, for fast compiled evaluation.
(Evaluating `!![...]` literals goes through `Fin.cons` chains, which is very slow.) -/
def Gdata : Array (Array ℕ) :=
  #[
    #[1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1, 0, 1, 1, 2, 2, 3, 4, 2, 2, 4, 0, 0, 3, 2, 1, 2, 4, 1, 1, 3, 0, 1],
    #[0, 1, 0, 0, 0, 0, 0, 0, 2, 2, 0, 1, 0, 1, 1, 2, 3, 3, 4, 2, 2, 4, 0, 0, 0, 2, 1, 2, 4, 1, 1, 3, 4],
    #[0, 0, 1, 0, 0, 0, 0, 0, 2, 2, 2, 0, 1, 0, 1, 1, 0, 3, 3, 4, 2, 2, 4, 0, 3, 0, 2, 1, 2, 4, 1, 1, 1],
    #[0, 0, 0, 1, 0, 0, 0, 0, 1, 2, 2, 2, 0, 1, 0, 1, 0, 0, 3, 3, 4, 2, 2, 4, 1, 3, 0, 2, 1, 2, 4, 1, 4],
    #[0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 2, 2, 2, 0, 1, 0, 4, 0, 0, 3, 3, 4, 2, 2, 1, 1, 3, 0, 2, 1, 2, 4, 1],
    #[0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 2, 2, 2, 0, 1, 2, 4, 0, 0, 3, 3, 4, 2, 4, 1, 1, 3, 0, 2, 1, 2, 4],
    #[0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 2, 2, 2, 0, 2, 2, 4, 0, 0, 3, 3, 4, 2, 4, 1, 1, 3, 0, 2, 1, 1],
    #[0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 1, 2, 2, 2, 4, 2, 2, 4, 0, 0, 3, 3, 1, 2, 4, 1, 1, 3, 0, 2, 4]]

/-- The array copy agrees with `G` (checked by the kernel, no `native_decide`). -/
theorem G_eq_ofData : G = Codes.ofData 8 33 Gdata := by decide +kernel

/-- Exhaustive check over all 5^8 messages (compiled evaluation). -/
theorem check_Gdata : Codes.checkNat Gdata 8 33 19 = true := by native_decide

/-- **Minimum distance ≥ 19**: every nonzero message gives a codeword of Hamming weight ≥ 19. -/
theorem minWeight_ge : ∀ u : Fin 8 → ZMod 5, u ≠ 0 →
    19 ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card :=
  G_eq_ofData ▸ Codes.minDist_of_checkNat Gdata 8 33 19 check_Gdata

/-- An explicit message attaining weight exactly 19. -/
def u₀ : Fin 8 → ZMod 5 := ![0, 0, 0, 0, 1, 0, 2, 3]

/-- **Minimum distance ≤ 19**: the witness `u₀` is nonzero and its codeword has weight exactly 19. -/
theorem witness : u₀ ≠ 0 ∧ (Finset.univ.filter fun j => (u₀ ᵥ* G) j ≠ 0).card = 19 := by
  decide +kernel

/-- The minimum distance is exactly 19, stated with Mathlib's `hammingNorm`. -/
theorem minDist_eq :
    (∀ u : Fin 8 → ZMod 5, u ≠ 0 → 19 ≤ hammingNorm (u ᵥ* G)) ∧
      ∃ u : Fin 8 → ZMod 5, u ≠ 0 ∧ hammingNorm (u ᵥ* G) = 19 :=
  ⟨minWeight_ge, u₀, witness.1, witness.2⟩

/-- The encoding map is injective (no nonzero message gives the zero word). -/
theorem vecMul_injective : Function.Injective G.vecMul :=
  Codes.vecMul_injective_of_minDist G 19 (by norm_num) minWeight_ge

/-- The generator matrix has full rank 8, i.e. the code has dimension 8. -/
theorem rank_G : G.rank = 8 :=
  Codes.rank_of_minDist G 19 (by norm_num) minWeight_ge

end Codes.Q5_33_8_19

#print axioms Codes.Q5_33_8_19.minWeight_ge
#print axioms Codes.Q5_33_8_19.witness
#print axioms Codes.Q5_33_8_19.minDist_eq
#print axioms Codes.Q5_33_8_19.rank_G
