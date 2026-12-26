# Erdős Problem #726: exhaustive rationally enclosed census of the upper-half-residue prime reciprocal sum to n ≤ 10⁸

> **Correction / citation update (2026-12-26).** The decade extremes, including n=33,109,155 and n=70,055,123, were already given by Juan Beltran on 24 December 2026 and are cited as his (submission q6hjew). The part attributable to this package is the certified enclosures and counts. Any wording below claiming the census/extremes to 10^8 as new is withdrawn in that respect. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Author:** David Balsa <davidbp87@gmail.com>
**Date:** 2026-12-25
**Outcome class:** PARTIAL (finite advance). This does **not** solve Erdős
Problem #726, does not prove or disprove the asymptotic conjecture, and is
not eligible for any prize (the problem carries no prize).

## Problem

For a positive integer `n`, let

```
S(n) = Σ_{p ≤ n, n mod p > p/2} 1/p ,    H(n) = Σ_{p ≤ n} 1/p ,    R(n) = 2·S(n)/H(n).
```

Erdős, Graham, Ruzsa and Straus (1975, p. 90) conjectured
`S(n) ~ (1/2)·log log n`, equivalently (by Mertens' theorem) `R(n) → 1`.
The problem is open. The best analytic bounds we found recorded are
`1/6 ≤ liminf S(n)/log log n ≤ limsup S(n)/log log n ≤ 5/6`
(erdosproblemaday working report, July 2026, rigorous modulo a published
equidistribution theorem of Matomäki–Radziwiłł–Shao–Tao–Teräväinen); this
package makes no analytic claim.

## Exact finite result

We computed a rigorous rational enclosure of `R(n)` for **every**
`100 ≤ n ≤ 10⁸`, extending the previously recorded exhaustive range
`100 ≤ n ≤ 10⁷` (July 2026) by a factor of ten. Headline values
(enclosures are exact rational bounds, printed rounded to 15 decimals;
full output in `census.log`):

- Decade (extremes already Juan Beltran, 24 Dec 2026; see correction) `10⁷ ≤ n < 10⁸`:
  - minimum of `R` lies in `[0.380005409706775, 0.380005410469945]`,
    attained at the witness `n = 33,109,155` (the upper end is `R`'s
    enclosure at that witness; the lower end is the minimum over the
    decade of the per-`n` lower enclosures);
  - maximum of `R` lies in `[1.271183221613348, 1.271183224299056]`,
    attained at the witness `n = 70,055,123`.
  - `437,954` values have `R(n) < 1/2` and `89,562,046` have `R(n) > 1/2`
    (certified by the enclosures; no ambiguous cases);
    `72,682,404` have `R(n) < 0.9`, `821,147` have `R(n) > 1.1`.
- Whole range `100 ≤ n ≤ 10⁸`: `0.186983692768729 ≤ R(n) ≤ 1.279093886287754`
  for all `n`, with extremal witnesses `n = 121` (minimum) and
  `n = 2,799,299` (maximum) — i.e. no new aggregate record occurs in
  `(10⁷, 10⁸]`, and the decade minimum rises from `0.361788955…`
  (`10⁶ ≤ n < 10⁷`) to `0.380005410…` (`10⁷ ≤ n < 10⁸`).
- Endpoint: `R(10⁸) ∈ [0.644531476334539, 0.644531478928577]`,
  `S(10⁸) ≈ 1.023185738`, so `S(10⁸)/((1/2) log log 10⁸) ≈ 0.702`.
- Run data: 5,761,455 primes ≤ 10⁸ (largest 99,999,989);
  261,537,111 selected-residue intervals with start ≤ 10⁸;
  wall time ≈ 31 s for the census on this machine (`nice -n 10`).

Decade table (min/max enclosures and witnesses; counts in `census.log`):

| range | min R enclosure | at n | max R enclosure | at n |
|---|---|---|---|---|
| 100–999 | [0.186983692768729, 0.186983692768741] | 121 | [1.224558456653043, 1.224558456653107] | 284 |
| 10³–9999 | [0.230299851702373, 0.230299851702466] | 1,431 | [1.242730419901419, 1.242730419902016] | 5,354 |
| 10⁴–99999 | [0.309184441870330, 0.309184441871014] | 13,212 | [1.271462264512781, 1.271462264514357] | 16,673 |
| 10⁵–999999 | [0.335856630097045, 0.335856630104674] | 208,981 | [1.259567541482165, 1.259567541501464] | 304,259 |
| 10⁶–9999999 | [0.361788955035395, 0.361788955071468] | 1,170,730 | [1.279093886145721, 1.279093886287754] | 2,799,299 |
| 10⁷–99999999 | [0.380005409706775, 0.380005410469945] | 33,109,155 | [1.271183221613348, 1.271183224299056] | 70,055,123 |

## Method and exactness

Fix `Q = 10¹⁵`. For each `n` define integers

```
A(n) = Σ_{selected p} ⌊Q/p⌋,   C(n) = #{selected p : p ∤ Q},
B(n) = Σ_{p ≤ n} ⌊Q/p⌋,        K(n) = #{p ≤ n : p ∤ Q}.
```

Termwise, `⌊Q/p⌋/Q ≤ 1/p ≤ (⌊Q/p⌋+1)/Q`, with equality on the right when
`p | Q` (only `p = 2, 5`). Hence `S(n) ∈ [A/Q, (A+C)/Q]`,
`H(n) ∈ [B/Q, (B+K)/Q]`, and the exact rational enclosure

```
2A/(B+K) ≤ R(n) ≤ 2(A+C)/B .
```

All comparisons of enclosures (extrema, counts against `1/2`, `0.9`, `1.1`)
are done by exact integer cross-multiplication (`__int128`); no floating
point enters any claimed bound. Decimals are printed from the exact
fractions only for display.

`A(n)` and the selected-prime count are obtained for all `n` simultaneously
by segmented difference arrays: an odd prime `p` is selected exactly for
`n ∈ [kp + (p+1)/2, (k+1)p − 1]`, `k ≥ 1` (since `n mod p > p/2` and
`p ≤ n`); `p = 2` never contributes. Each block of `10⁷` consecutive `n`
accumulates interval start/end events; `B(n), K(n)` are running prime
prefix sums. This is the same enclosure scheme as the July 2026 report,
reimplemented from scratch in C (`census726.c`).

## Adversarial verification

See `verification.log` for details. In summary:

1. **External control:** at `N = 10⁷` the program reproduces the July 2026
   exhaustive table exactly (all decade witnesses, aggregate enclosure,
   endpoint enclosure, and the selected-interval count 24,727,110).
2. **Independent second implementation:** `direct726.c` recomputes
   `A, sel, B, K` and the enclosure literally (loop over primes `p ≤ n`,
   test `2·(n mod p) > p`) for all extremal witnesses, endpoints and
   sample points up to `10⁸`; all match.
3. **Python literal check:** every `n ≤ 2000` recomputed from the
   definition in Python (`verify726.py`): 0 mismatches.
4. **Negative controls:** lower-half condition, including `p = 2`,
   non-strict inequality, and a perturbed interval endpoint
   (`--perturb-interval-end`) all change the results, as they must.
5. **Clean-copy test:** fresh directory, recompiled, rerun with a
   different block size; identical extrema and verification output.

## Reproduce

```
gcc -O2 -o census726 census726.c -lm
gcc -O2 -o direct726 direct726.c -lm
nice -n 10 ./census726 --N 100000000 --block 10000000   # main census (~31 s here)
nice -n 10 ./census726 --N 10000000 --block 1000000     # July 2026 control range
nice -n 10 ./direct726 33109155 70055123 100000000      # literal witness check
nice -n 10 ./census726 --N 2000 --block 700 --dump > dump2000.txt
nice -n 10 python3 verify726.py dump2000.txt
```

## Novelty check (dated 2026-12-25)

Checked before computing, on 2026-12-25:

- **erdosproblems.com:** problem #726 listed open, no prize; the only
  proof claim found is a conditional proof (Zeraoulia Rafik, submitted
  2026-09-07) assuming an unproved reciprocal-prime equidistribution
  hypothesis — not an unconditional resolution and no finite census
  beyond `10⁷`. (Note: erdosproblems.com has excluded AI agents since
  2026-11-19, so this was checked via search-indexed copies of the page
  and its proof-claims listing, not by reading the live site.)
- **erdosproblemaday:** July 2026 working report with analytic bounds
  `1/6 … 5/6` and the exhaustive enclosed census for `100 ≤ n ≤ 10⁷`
  quoted above; no later submission on #726 and no census beyond `10⁷`
  found in recent submissions/letters.
- **OEIS (incl. b-files/Links):** no sequence for `S(n)`, `R(n)` or their
  extrema found by formula/keyword search.
- **Zenodo/DataCite:** no deposit for Erdős #726 or this census found.
- **December 2026 claims:** none found for #726 beyond the items above.

Conclusion (corrected 2026-12-26): decade extremes incl. n=33,109,155 and 70,055,123 are Juan Beltran's (24 Dec 2026); this package's part is the certified enclosures and counts. The
`≤ 10⁷` part is a reproduction/control, not claimed as new.

## Caveats

- Finite computation only: it neither proves `R(n) → 1` nor bounds
  `liminf`/`limsup`. The observed decade minima increasing towards 1 is
  consistent with, but not evidence in the proof sense for, the conjecture.
- Enclosure widths at `n ≈ 10⁸` are ≈ `3×10⁻⁹`, far below the gaps
  between the extremal witnesses and their neighbours as certified by
  the min/max enclosure construction; the stated min/max enclosures are
  rigorous regardless.
- Counts against `0.9`/`1.1` are certified-outside counts; the
  complementary count in `census.log` is "not certified outside
  `[0.9, 1.1]`", which includes any enclosure straddling a boundary
  (none straddle `1/2`).

## Disclosure

This work was produced with AI assistance by Muse (Meta) Spark 1.3, acting
under the authorisation of David Balsa, who authorised the work but did
not personally check the mathematics. It is not peer reviewed. The code,
logs and independent verification in this package are provided so any
reader can check the claim without trusting the author or the AI.
