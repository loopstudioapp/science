#!/usr/bin/env python3
"""Make a self-contained Lean 4 (core only, no Mathlib) certificate for a code.
usage: mklean_code.py CODEFILE SPEC d NAME > NAME.lean
The file defines the code as a list of words, proves (via a checker whose soundness is proved
in the file) that it has the stated size, length, alphabet and pairwise Hamming distance >= d."""
import sys
f, spec, d, name = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
Q = []
for part in spec.split(','):
    q, r = map(int, part.split('x')); Q += [q] * r
words = [l.strip() for l in open(f) if l.strip()]
M, n = len(words), len(Q)
body = ",\n  ".join("[" + ",".join(w) + "]" for w in words)
print(f"""/-
  Certificate: a code with {M} words, length {n}, alphabet sizes {spec}
  (coordinate i takes values in [0, Q[i]) ), minimum Hamming distance >= {d}.
  Core Lean 4 only. The Boolean checker `check` is proved sound (`check_sound`);
  `check code = true` is established by `decide +kernel` (kernel evaluation, no native code).
-/
namespace {name}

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

def Q : List Nat := [{",".join(map(str, Q))}]

/-- word has the right length and each symbol is below the alphabet size of its coordinate -/
def inAlph : List Nat → List Nat → Bool
  | a :: as, q :: qs => decide (a < q) && inAlph as qs
  | [], [] => true
  | _, _ => false

def check (C : List (List Nat)) : Bool :=
  decide (C.length = {M}) && C.all (inAlph · Q) && allPairs (fun a b => decide ({d} ≤ hd a b)) C

theorem check_sound (C : List (List Nat)) (h : check C = true) :
    C.length = {M} ∧ (∀ w ∈ C, inAlph w Q = true) ∧ C.Pairwise (fun a b => {d} ≤ hd a b) := by
  simp only [check, Bool.and_eq_true, decide_eq_true_eq, List.all_eq_true] at h
  refine ⟨h.1.1, h.1.2, ?_⟩
  have := allPairs_sound _ C h.2
  exact this.imp (fun hab => by simpa using hab)

def code : List (List Nat) := [
  {body}]

theorem check_code : check code = true := by decide +kernel

/-- Main result: `code` has {M} words of length {n} over the stated alphabets and any two
distinct entries of the list are at Hamming distance at least {d} (in particular all distinct). -/
theorem main : code.length = {M} ∧ (∀ w ∈ code, inAlph w Q = true) ∧
    code.Pairwise (fun a b => {d} ≤ hd a b) := check_sound code check_code

end {name}
""")
