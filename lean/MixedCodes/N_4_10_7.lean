/-
  Certificate: a code with 89 words, length 14, alphabet sizes 2x4,3x10
  (coordinate i takes values in [0, Q[i]) ), minimum Hamming distance >= 7.
  Core Lean 4 only. The Boolean checker `check` is proved sound (`check_sound`);
  `check code = true` is established by `decide +kernel` (kernel evaluation, no native code).
-/
namespace N_4_10_7

/-- Hamming distance of two words (number of positions where they differ). -/
def hd : List Nat → List Nat → Nat
  | a :: as, b :: bs => (if a = b then 0 else 1) + hd as bs
  | _, _ => 0

/-- `allPairs P l` checks `P x y` for every pair `x` before `y` in `l`. -/
def allPairs (P : List Nat → List Nat → Bool) : List (List Nat) → Bool
  | [] => true
  | x :: xs => xs.all (P x) && allPairs P xs

theorem allPairs_sound (P : List Nat → List Nat → Bool) :
    ∀ l, allPairs P l = true → l.Pairwise (fun a b => P a b = true)
  | [], _ => List.Pairwise.nil
  | x :: xs, h => by
    simp only [allPairs, Bool.and_eq_true, List.all_eq_true] at h
    exact List.Pairwise.cons (fun b hb => h.1 b hb) (allPairs_sound P xs h.2)

def Q : List Nat := [2,2,2,2,3,3,3,3,3,3,3,3,3,3]

/-- word has the right length and each symbol is below the alphabet size of its coordinate -/
def inAlph : List Nat → List Nat → Bool
  | a :: as, q :: qs => decide (a < q) && inAlph as qs
  | [], [] => true
  | _, _ => false

def check (C : List (List Nat)) : Bool :=
  decide (C.length = 89) && C.all (inAlph · Q) && allPairs (fun a b => decide (7 ≤ hd a b)) C

theorem check_sound (C : List (List Nat)) (h : check C = true) :
    C.length = 89 ∧ (∀ w ∈ C, inAlph w Q = true) ∧ C.Pairwise (fun a b => 7 ≤ hd a b) := by
  simp only [check, Bool.and_eq_true, decide_eq_true_eq, List.all_eq_true] at h
  refine ⟨h.1.1, h.1.2, ?_⟩
  have := allPairs_sound _ C h.2
  exact this.imp (fun hab => by simpa using hab)

def code : List (List Nat) := [
  [1,0,1,1,2,0,1,1,0,0,0,0,0,0],
  [0,1,0,0,1,0,2,0,0,2,1,0,0,0],
  [0,0,1,0,2,0,2,2,1,1,0,1,0,0],
  [1,1,0,1,1,2,0,1,0,0,2,1,0,0],
  [1,1,0,1,1,0,1,2,2,1,1,2,0,0],
  [0,0,1,0,2,1,0,0,0,2,2,2,0,0],
  [0,0,1,0,0,1,2,2,2,0,2,0,1,0],
  [1,0,1,1,0,1,0,1,0,1,1,2,1,0],
  [1,1,0,1,0,2,1,2,1,2,2,0,2,0],
  [0,1,0,0,0,2,0,0,0,1,0,1,2,0],
  [1,0,1,1,0,2,0,2,1,0,1,0,0,1],
  [0,1,0,0,0,0,2,1,2,1,2,1,0,1],
  [0,0,1,0,1,0,0,0,1,1,2,0,1,1],
  [0,1,0,0,1,1,1,2,0,1,2,0,2,1],
  [0,0,1,0,0,0,0,2,0,0,0,2,2,1],
  [0,1,0,0,0,1,0,2,2,2,0,0,0,2],
  [1,0,1,1,0,0,1,0,1,1,2,2,0,2],
  [1,0,1,1,2,2,2,2,0,1,2,0,1,2],
  [1,1,0,1,0,0,0,2,0,2,1,1,1,2],
  [1,1,0,1,2,0,0,1,2,1,2,0,2,2],
  [1,0,0,0,0,0,0,2,0,1,2,0,0,0],
  [1,1,1,1,0,1,2,1,1,2,0,1,0,0],
  [0,1,1,0,0,2,1,0,2,0,1,2,0,0],
  [0,1,0,1,2,1,1,2,0,0,0,1,1,0],
  [0,1,0,1,2,2,2,0,2,1,2,2,1,0],
  [0,0,1,1,1,1,1,1,1,1,2,1,2,0],
  [0,0,1,1,1,2,2,2,0,2,1,2,2,0],
  [0,1,1,0,2,2,1,1,1,2,2,0,0,1],
  [0,0,1,1,2,0,0,1,2,2,1,1,0,1],
  [1,1,1,1,1,0,1,0,0,1,0,1,1,1],
  [0,1,0,1,0,1,0,1,1,2,2,2,1,1],
  [0,1,0,1,2,0,2,2,1,0,1,0,2,1],
  [1,1,1,1,2,1,0,0,0,2,1,0,2,1],
  [1,1,1,1,0,2,2,2,2,1,0,2,2,1],
  [1,1,1,1,1,1,2,0,2,0,2,0,0,2],
  [0,1,0,1,1,0,0,0,1,0,0,2,0,2],
  [0,1,1,0,1,2,0,1,0,0,0,0,1,2],
  [0,0,1,1,1,0,1,2,2,2,0,0,1,2],
  [0,1,1,0,0,1,1,2,1,1,1,1,1,2],
  [0,0,1,1,0,2,0,0,2,0,2,1,2,2],
  [0,1,1,0,2,0,2,1,0,1,1,2,2,2],
  [0,0,0,0,0,1,0,1,1,0,1,1,0,0],
  [1,1,0,0,2,1,1,0,1,1,2,1,0,0],
  [1,0,0,1,0,2,0,0,2,2,0,2,0,0],
  [1,0,1,0,1,2,2,1,2,1,2,2,0,0],
  [1,0,1,0,0,2,1,2,0,2,0,1,1,0],
  [0,0,0,0,1,0,1,1,0,1,0,2,1,0],
  [1,0,0,1,2,0,2,0,0,1,1,1,2,0],
  [1,1,0,0,0,1,2,2,0,0,1,2,2,0],
  [1,0,0,1,1,0,2,1,1,2,2,0,0,1],
  [1,1,0,0,2,0,0,1,0,2,0,2,0,1],
  [0,0,0,0,2,2,0,2,0,2,1,0,1,1],
  [1,1,0,0,0,2,0,0,2,0,2,0,1,1],
  [1,0,0,1,0,1,1,2,2,1,2,1,1,1],
  [1,0,1,0,2,0,1,2,2,1,1,0,2,1],
  [0,0,0,0,2,0,1,0,2,0,2,0,0,2],
  [1,0,1,0,1,0,0,0,0,0,1,1,0,2],
  [1,1,0,0,1,0,2,2,1,1,0,0,1,2],
  [1,0,0,1,1,1,0,2,0,0,0,0,2,2],
  [1,0,1,0,0,1,0,1,1,2,2,0,2,2],
  [0,0,0,0,0,2,2,2,1,1,2,2,2,2],
  [0,0,0,1,1,2,1,0,1,0,1,0,1,0],
  [1,1,1,0,1,1,1,1,2,2,1,0,1,0],
  [1,1,1,0,2,2,2,0,1,0,0,0,2,0],
  [0,0,0,1,2,1,2,1,2,2,0,0,2,0],
  [0,0,0,1,1,2,2,2,2,0,0,1,0,1],
  [1,1,1,0,1,1,1,2,1,0,0,2,0,1],
  [1,1,1,0,2,1,2,1,0,0,2,1,1,1],
  [1,1,1,0,0,0,2,0,1,2,1,2,1,1],
  [0,0,0,1,0,0,1,0,1,2,0,1,2,1],
  [1,1,1,0,1,2,0,1,1,1,1,1,2,1],
  [0,0,0,1,1,1,0,0,2,1,1,2,2,1],
  [0,0,0,1,2,2,1,1,0,0,2,2,2,1],
  [1,1,1,0,2,2,2,2,2,2,1,1,0,2],
  [0,0,0,1,2,1,1,2,1,2,1,2,0,2],
  [0,0,0,1,2,2,0,1,1,1,0,1,1,2],
  [0,0,0,1,1,1,2,0,0,2,2,1,1,2],
  [1,1,1,0,2,1,0,0,2,1,0,2,1,2],
  [0,0,0,1,0,0,2,1,2,0,1,2,1,2],
  [1,1,1,0,0,0,1,1,2,0,0,1,2,2],
  [1,1,1,0,1,2,1,0,0,2,2,2,2,2],
  [1,1,1,1,2,0,0,2,1,0,2,2,1,0],
  [0,1,1,0,1,0,0,2,2,2,2,1,2,0],
  [0,0,1,1,0,1,2,0,0,1,0,0,0,1],
  [0,1,0,1,0,2,1,1,0,1,1,0,0,2],
  [0,0,0,0,2,1,2,0,1,0,0,2,1,1],
  [1,1,0,0,1,1,2,0,2,2,0,1,2,1],
  [1,0,1,0,2,2,1,1,1,0,1,2,1,2],
  [1,0,0,1,1,2,1,1,2,2,1,1,2,2]]

theorem check_code : check code = true := by decide +kernel

/-- Main result: `code` has 89 words of length 14 over the stated alphabets and any two
distinct entries of the list are at Hamming distance at least 7 (in particular all distinct). -/
theorem main : code.length = 89 ∧ (∀ w ∈ code, inAlph w Q = true) ∧
    code.Pairwise (fun a b => 7 ≤ hd a b) := check_sound code check_code

end N_4_10_7

#print axioms N_4_10_7.main
