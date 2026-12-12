# Confirmed Position Detection

> Part of [Pendry Sort](../) and my [portfolio](https://github.com/Spendry/portfolio). Moved here from its own repo on 2026-12-12; that repo, [confirmed-position-detection](https://github.com/Spendry/confirmed-position-detection), is archived and keeps the commit history.

An O(n) certificate for which elements of an array already sit in their final sorted position, provable without sorting. An element is certified done when it is both a prefix maximum (larger than or equal to everything on its left) and a suffix minimum (smaller than or equal to everything on its right). Two linear passes find the shortest window that still needs sorting; everything outside it is confirmed correct.

**Read the paper: [paper.md](paper.md)** &nbsp;·&nbsp; **Reference code: [confirmed_position.c](confirmed_position.c)**

## Reconstructed, and honest about two things

This repo is a reconstruction: the original standalone write-up was lost, and this rebuilds the algorithm and its reasoning from the implementation that survived as the front end of [Sieve Sort](../algorithms/sieve_sort.c).

And the core technique is not new. The two-pass prefix-max / suffix-min window is the standard linear solution to the "shortest unsorted continuous subarray" problem, and the paper says so plainly. What this framing adds is treating those two passes as a certificate, a cheap provable statement of how much of an array is already finished, and using it as the routing front end of a sort so a nearly sorted input pays almost nothing.

## Run it

```
gcc -DCPD_DEMO -O2 -o cpd confirmed_position.c && ./cpd
```

```
dirty middle:      window [2, 5], 5 of 9 positions confirmed in final place
sorted:            already sorted: all 9 positions confirmed
displaced head:    window [0, 4], 0 of 5 positions confirmed in final place
swap:              window [0, 1], 0 of 2 positions confirmed in final place
```

## Credit and license

Concept and algorithm: S. Pendry, reconstructed with Claude (Anthropic) from the surviving Sieve Sort code. Text [CC BY 4.0](../LICENSE-TEXT), code [Apache 2.0](../LICENSE).
