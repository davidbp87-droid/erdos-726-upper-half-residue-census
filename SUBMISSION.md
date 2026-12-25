# Submission — Erdős Problem #726: exhaustive rationally enclosed census to n ≤ 10⁸

**Author:** David Balsa <davidbp87@gmail.com>
**GitHub:** davidbp87-droid
**Date:** 2026-12-25
**Publish consent:** yes — I consent to publication of this package.
**Outcome class:** PARTIAL (finite advance). This does not solve Erdős
Problem #726 and is not eligible for any prize (the problem carries no
prize).
**Proposed repository:** `erdos-726-upper-half-residue-census`
(publication pending; not yet pushed).

## Result

A rigorous rational enclosure of `R(n) = 2·S(n)/H(n)`, where
`S(n) = Σ_{p ≤ n, n mod p > p/2} 1/p` and `H(n) = Σ_{p ≤ n} 1/p`, computed
for every `100 ≤ n ≤ 10⁸`, extending the previously recorded exhaustive
range `n ≤ 10⁷` (July 2026) by a factor of ten. In the new decade
`10⁷ ≤ n < 10⁸` the minimum of `R` lies in
`[0.380005409706775, 0.380005410469945]` (witness `n = 33,109,155`) and
the maximum in `[1.271183221613348, 1.271183224299056]`
(witness `n = 70,055,123`); over `100 ≤ n ≤ 10⁸` no new aggregate record
occurs. `R(10⁸) ∈ [0.644531476334539, 0.644531478928577]`. Full method,
data, novelty check and verification are in README.md.

## Disclosure

This work was produced with AI assistance by Muse (Meta) Spark 1.3, acting
under my authorisation. I, David Balsa, authorised the work but did not
personally check the mathematics. It is not peer reviewed. The package
contains the code, data, logs and independent verification described in
README.md so that any reader can check the claim without trusting the
author or the AI.

Signed: David Balsa
