# Confirmed Position Detection

**An O(n) certificate for which elements of an array are already sorted**

S. Pendry, with reconstruction assistance from Claude (Anthropic). 2026. Code Apache 2.0, text CC BY 4.0.

---

## A note on recovery, first

This is a reconstruction. The original standalone write-up was lost. What survives is the working implementation, which lives on as the window detector at the front of Sieve Sort in the Pendry Sort family, and this paper rebuilds the algorithm and its reasoning from that surviving code. Nothing here is presented as recovered from the original text; it is re-derived from the mechanism that outlived it, and the reference implementation in [confirmed_position.c](confirmed_position.c) is that mechanism cleaned into standalone form and checked against worked examples.

## The question

Given an unsorted array, which elements already sit in their final sorted position, and can you prove which ones in O(n) time without sorting anything?

Most sorts answer a coarser question, "is this sorted yet," with a single scan. This asks for more: not just whether the whole array is done, but exactly how much of it is, and where the unfinished part begins and ends.

## The certificate

An element sits in its final sorted position exactly when it is larger than or equal to everything on its left and smaller than or equal to everything on its right. Said in two directions: at its index it is both a prefix maximum, the largest value seen from the start, and a suffix minimum, the smallest value seen from the end. Neither fact alone is enough. Together they certify the position without any comparison to where the element "should" go, because an element that dominates its whole left and is dominated by its whole right has nowhere else it could land.

That is the whole idea. Two directional facts, combined, certify a position.

## The algorithm

The certificate becomes an algorithm with two linear passes.

**Forward pass, running maximum.** Walk left to right, holding the largest value seen so far. Any element below that running maximum has something larger before it, so it is out of place. The last such index is the right edge of the disordered region.

**Backward pass, running minimum.** Walk right to left, holding the smallest value seen so far. Any element above that running minimum has something smaller after it, so it is out of place. The first such index is the left edge.

Everything outside the window between those two edges is confirmed to be in its final sorted position. The window itself is the shortest contiguous subarray whose sorting sorts the entire array.

```c
/* Forward: right edge is the last index below the running max. */
long right = -1; int32_t rmax = a[0];
for (size_t i = 1; i < n; i++) {
    if (a[i] < rmax) right = (long)i;
    else rmax = a[i];
}
if (right < 0) return SORTED;            /* one pass was enough */

/* Backward: left edge is the first index above the running min. */
size_t left = 0; int32_t rmin = a[n-1];
for (long i = (long)n - 2; i >= 0; i--) {
    if (a[i] > rmin) left = (size_t)i;
    else rmin = a[i];
}
/* everything outside [left, right] is in final position */
```

**Complexity.** O(n) time, O(1) space. The certificate for "the array is already sorted" costs a single forward pass of n minus 1 comparisons and returns before the backward pass runs. The full window certificate, which elements are done and which are not, costs the second pass as well. So the cheapest question, is it sorted, is genuinely one pass; the richer question, how much of it is sorted, is two.

**Worked examples**, from the reference implementation:

| Input | Window | Confirmed |
|---|---|---|
| `1 2 6 4 5 3 7 8 9` | `[2, 5]` | 5 of 9 (the sorted head `1 2` and tail `7 8 9`) |
| `1 2 3 4 5 6 7 8 9` | none | all 9 |
| `5 1 2 3 4` | `[0, 4]` | 0 of 5 (one far-displaced element forces the window fully open) |
| `2 1` | `[0, 1]` | 0 of 2 |

The third row is the instructive one. A single element moved far from home leaves nothing certifiable, because every position between its origin and its destination shifts by one. That is not a weakness in the certificate; it is the certificate reporting the truth, that far displacement disturbs a wide region even when only one value moved.

## Honest accounting

This is convergent with known work, and saying so is the point. The two-pass prefix-maximum and suffix-minimum window is the standard linear solution to the "shortest unsorted continuous subarray" problem, and the per-element test, an element is final exactly when it is both a prefix maximum and a suffix minimum, is the same observation that underlies "maximum chunks to make an array sorted." The O(n) two-pass method is not new here, and this paper does not claim it.

What the framing contributes is the reading of those two passes as a **certificate**: a cheap, provable statement about how much of an array is already finished, produced before any sorting decision is made. Stated that way, it stops being a puzzle answer and becomes a tool. A sort can ask it first and then do only the work the certificate leaves undone.

This disclosure is deliberate. The sorting series this belongs to named counting sort, insertion sort, and Flash Sort as its own rediscoveries where they occurred, and the same rule applies here. A framing is worth publishing; a known linear scan is not worth misattributing.

## Where it lives

The surviving implementation is the front end of **[Sieve Sort](https://github.com/Spendry/pendry-sort)**, where the certificate does real work. Sieve Sort runs the two passes before it sorts anything, and then sorts only the window. A sorted array exits in n minus 1 comparisons. A nearly sorted array with a small disordered region pays for that region and nothing else. This is why Sieve Sort wins the outlier and two-block patterns in the Pendry Sort benchmark: the certificate localizes the actual work instead of treating the whole array as suspect.

The same confirmed-position idea reappears one layer deeper, in Pendry Sort's Phase 0, as boundary-only verification. After repairing a window, it checks the two elements at the window's edges rather than re-scanning the whole array, because if the boundaries agree with their neighbors the interior repair is certified correct. Two comparisons stand in for an O(n) check. That is the certificate again, applied to a repair instead of an input.

## Reference implementation

[confirmed_position.c](confirmed_position.c) is the standalone mechanism: `cpd_window` returns the window or reports the array sorted, and `cpd_confirmed` marks every element that is certified done. Build and run the demo:

```
gcc -DCPD_DEMO -O2 -o cpd confirmed_position.c && ./cpd
```

The worked examples above are its output.

---

*Reconstruction of a lost original. Concept and algorithm: S. Pendry. Rebuilt from the surviving Sieve Sort code with Claude (Anthropic). Part of the Pendry Sort family. Text CC BY 4.0, code Apache 2.0.*
