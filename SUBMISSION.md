# Submission — Erdős Problem #726: exhaustive rationally enclosed census to n ≤ 10⁸

> **Correction / citation update (2026-12-26).** The decade extremes, including n=33,109,155 and n=70,055,123, were already given by Juan Beltran on 24 December 2026 and are cited as his (submission q6hjew). The part attributable to this package is the certified enclosures and counts. Any wording below claiming the census/extremes to 10^8 as new is withdrawn in that respect. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Author:** David Balsa <davidbp87@gmail.com>
**GitHub:** davidbp87-droid
**Date:** 2026-12-25
**Publish consent:** yes — I consent to publication of this package.
**Outcome class:** PARTIAL (finite advance). This does not solve Erdős
Problem #726 and is not eligible for any prize (the problem carries no
prize).
**Repository:** https://github.com/davidbp87-droid/erdos-726-upper-half-residue-census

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
