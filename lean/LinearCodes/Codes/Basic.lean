import Mathlib

/-!
# Exhaustive minimum-distance checker for linear codes over `ZMod 5`

`Codes.check G d` is a computable Boolean that runs over all natural numbers
`i < 5 ^ k`, decodes `i` into a message `u : Fin k → ZMod 5` via its base-5 digits,
and checks that every nonzero message gives a codeword `u ᵥ* G` of Hamming weight `≥ d`.

The soundness lemma `Codes.minDist_of_check` turns `check G d = true` into the clean
statement `∀ u ≠ 0, d ≤ #{j | (u ᵥ* G) j ≠ 0}`.

For speed, the code files run `Codes.checkNat`, the same loop computed with plain
natural-number arithmetic on an `Array (Array ℕ)` copy of the matrix (only core
`Nat`/`List`/`Array` functions, which run natively). `Codes.loop_eq_loopNat` proves the
two checkers agree, and `Codes.minDist_of_checkNat` is the resulting soundness lemma.
Only the Boolean `checkNat data k n d = true` is established by `native_decide`.
-/

open Matrix

namespace Codes

/-- Hamming weight: number of nonzero coordinates. (Definitionally `hammingNorm`.) -/
def wt {n : ℕ} (c : Fin n → ZMod 5) : ℕ :=
  (Finset.univ.filter fun j => c j ≠ 0).card

/-- The message whose `j`-th coordinate is the `j`-th base-5 digit of `i`. -/
def decode (k i : ℕ) : Fin k → ZMod 5 :=
  fun j => ((i / 5 ^ (j : ℕ) % 5 : ℕ) : ZMod 5)

/-- `loop G d N = true` iff every index `0 < i < N` decodes to a message whose codeword
has weight `≥ d`. Tail recursive. -/
def loop {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ) : ℕ → Bool
  | 0 => true
  | m + 1 => (m == 0 || decide (d ≤ wt (decode k m ᵥ* G))) && loop G d m

/-- The exhaustive checker over all `5 ^ k` messages. -/
def check {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ) : Bool :=
  loop G d (5 ^ k)

theorem loop_spec {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ) :
    ∀ N, loop G d N = true → ∀ i < N, i ≠ 0 → d ≤ wt (decode k i ᵥ* G) := by
  intro N
  induction N with
  | zero => intro _ i hi; omega
  | succ m ih =>
    intro h i hi hi0
    simp only [loop, Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq,
      decide_eq_true_eq] at h
    obtain ⟨h1, h2⟩ := h
    rcases Nat.lt_succ_iff_lt_or_eq.mp hi with hlt | rfl
    · exact ih h2 i hlt hi0
    · rcases h1 with h0 | h1
      · exact absurd h0 hi0
      · exact h1

/-- Every message is the decoding of its base-5 index. -/
theorem decode_index {k : ℕ} (u : Fin k → ZMod 5) :
    decode k (finFunctionFinEquiv (m := 5) (n := k) u : ℕ) = u := by
  -- `ZMod 5` is definitionally `Fin 5`, and `ZMod.val` is `Fin.val` there.
  let u' : Fin k → Fin 5 := u
  funext j
  have h := finFunctionFinEquiv_symm_apply_val (m := 5) (n := k)
    (finFunctionFinEquiv u') j
  have e : finFunctionFinEquiv.symm (finFunctionFinEquiv u') = u' :=
    Equiv.symm_apply_apply _ _
  rw [e] at h
  have h' : (u j).val = (finFunctionFinEquiv (m := 5) (n := k) u : ℕ) / 5 ^ (j : ℕ) % 5 := h
  simp only [decode, ← h', ZMod.natCast_zmod_val]

/-- Soundness of the checker. -/
theorem minDist_of_check {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ)
    (h : check G d = true) :
    ∀ u : Fin k → ZMod 5, u ≠ 0 → d ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card := by
  intro u hu
  set i : ℕ := (finFunctionFinEquiv (m := 5) (n := k) u : ℕ) with hi
  have hlt : i < 5 ^ k := (finFunctionFinEquiv (m := 5) (n := k) u).isLt
  have hdec : decode k i = u := decode_index u
  have hi0 : i ≠ 0 := by
    intro h0
    apply hu
    rw [← hdec, h0]
    funext j
    simp [decode]
  have := loop_spec G d (5 ^ k) h i hlt hi0
  rw [hdec] at this
  exact this

/-- If all nonzero messages give nonzero codewords then `vecMul` is injective. -/
theorem vecMul_injective_of_minDist {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ)
    (hd : 0 < d)
    (h : ∀ u : Fin k → ZMod 5, u ≠ 0 → d ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card) :
    Function.Injective G.vecMul := by
  intro u v huv
  by_contra hne
  have hsub : u - v ≠ 0 := sub_ne_zero.mpr hne
  have h1 := h (u - v) hsub
  have h0 : (u - v) ᵥ* G = 0 := by
    rw [Matrix.sub_vecMul]
    exact sub_eq_zero.mpr huv
  rw [h0] at h1
  simp at h1
  omega

instance : Fact (Nat.Prime 5) := ⟨by norm_num⟩

/-- Full row rank from the minimum-distance bound. -/
theorem rank_of_minDist {k n : ℕ} (G : Matrix (Fin k) (Fin n) (ZMod 5)) (d : ℕ)
    (hd : 0 < d)
    (h : ∀ u : Fin k → ZMod 5, u ≠ 0 → d ≤ (Finset.univ.filter fun j => (u ᵥ* G) j ≠ 0).card) :
    G.rank = k := by
  have hli : LinearIndependent (ZMod 5) G.row :=
    Matrix.vecMul_injective_iff.mp (vecMul_injective_of_minDist G d hd h)
  rw [hli.rank_matrix, Fintype.card_fin]

/-! ## Fast checker using only core `Nat`/`List`/`Array` functions -/


/-- Matrix with entries read from an array of naturals. -/
def ofData (k n : ℕ) (data : Array (Array ℕ)) : Matrix (Fin k) (Fin n) (ZMod 5) :=
  Matrix.of fun i j => (((data[i.val]!)[j.val]! : ℕ) : ZMod 5)

/-- Coordinate `j` of the codeword of message index `i`, computed in `ℕ` (core functions only). -/
def coordNat (data : Array (Array ℕ)) (k i j : ℕ) : ℕ :=
  ((List.range k).map fun l => i / 5 ^ l % 5 * (data[l]!)[j]!).sum % 5

def wtNat (data : Array (Array ℕ)) (k n i : ℕ) : ℕ :=
  (List.range n).countP fun j => coordNat data k i j != 0

theorem sum_range_eq_list (k : ℕ) (f : ℕ → ℕ) :
    ∑ l ∈ Finset.range k, f l = ((List.range k).map f).sum := by
  rfl

theorem card_filter_range_eq_countP (n : ℕ) (p : ℕ → Bool) :
    ((Finset.range n).filter fun j => p j = true).card = (List.range n).countP p := by
  simp [Finset.card, Finset.filter_val, Finset.range_val, Multiset.range, List.countP_eq_length_filter]

theorem wt_eq_wtNat (k n : ℕ) (data : Array (Array ℕ)) (i : ℕ) :
    wt (decode k i ᵥ* ofData k n data) = wtNat data k n i := by
  have hc : ∀ j : Fin n, (decode k i ᵥ* ofData k n data) j
      = ((((List.range k).map fun l => i / 5 ^ l % 5 * (data[l]!)[j.val]!).sum : ℕ) : ZMod 5) := by
    intro j
    rw [← sum_range_eq_list]
    simp only [vecMul, dotProduct, decode, ofData, Matrix.of_apply]
    push_cast
    exact Fin.sum_univ_eq_sum_range (fun l => ((i / 5 ^ l % 5 : ℕ) : ZMod 5) * (((data[l]!)[j.val]! : ℕ) : ZMod 5)) k
  have hz : ∀ j : Fin n, (decode k i ᵥ* ofData k n data) j ≠ 0 ↔ (coordNat data k i j != 0) = true := by
    intro j
    rw [hc j, ne_eq, ZMod.natCast_eq_zero_iff, Nat.dvd_iff_mod_eq_zero]
    simp [coordNat]
  unfold wt wtNat
  rw [← card_filter_range_eq_countP]
  simp_rw [hz]
  rw [Finset.card_filter, Finset.card_filter]
  exact Fin.sum_univ_eq_sum_range (fun j => if (coordNat data k i j != 0) = true then 1 else 0) n

/-- Fast exhaustive loop over message indices `0 < i < N`. Tail recursive. -/
def loopNat (data : Array (Array ℕ)) (k n d : ℕ) : ℕ → Bool
  | 0 => true
  | m + 1 => (m == 0 || decide (d ≤ wtNat data k n m)) && loopNat data k n d m

/-- Fast exhaustive checker over all `5 ^ k` messages. -/
def checkNat (data : Array (Array ℕ)) (k n d : ℕ) : Bool :=
  loopNat data k n d (5 ^ k)

theorem loop_eq_loopNat (data : Array (Array ℕ)) (k n d : ℕ) :
    ∀ N, loop (ofData k n data) d N = loopNat data k n d N := by
  intro N
  induction N with
  | zero => rfl
  | succ m ih => simp only [loop, loopNat, wt_eq_wtNat, ih]

/-- Soundness of the fast checker. -/
theorem minDist_of_checkNat (data : Array (Array ℕ)) (k n d : ℕ)
    (h : checkNat data k n d = true) :
    ∀ u : Fin k → ZMod 5, u ≠ 0 →
      d ≤ (Finset.univ.filter fun j => (u ᵥ* ofData k n data) j ≠ 0).card :=
  minDist_of_check (ofData k n data) d (by rw [check, loop_eq_loopNat]; exact h)

end Codes
