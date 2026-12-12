/*
 * Confirmed Position Detection
 * ============================
 * An O(n) certificate for which elements of an array are already in their
 * final sorted position, provable without sorting.
 *
 * This file is a reconstruction. The original standalone write-up and code
 * were lost; the mechanism survives as the window detector at the front of
 * Sieve Sort (Part 6 of the Pendry Sort paper), and this rebuilds it in clean
 * standalone form from that surviving implementation.
 *
 * Copyright 2026 S. Pendry
 * Licensed under the Apache License, Version 2.0.
 */

#include <stdint.h>
#include <stddef.h>

/*
 * Find the shortest window [left, right] such that sorting only a[left..right]
 * sorts the whole array. Every element OUTSIDE the window is certified to be in
 * its final sorted position already.
 *
 * Returns 1 if the array is already sorted (no window), 0 otherwise.
 * O(n) time, O(1) space. A sorted array costs n-1 comparisons in the forward
 * pass and returns before the backward pass ever runs.
 */
int cpd_window(const int32_t *a, size_t n, size_t *out_left, size_t *out_right)
{
    if (n <= 1) { *out_left = 0; *out_right = 0; return 1; }

    /* Forward pass, running maximum.
     * The right edge is the last index that falls below the running max,
     * i.e. the last element with something larger before it. */
    long right = -1;
    int32_t rmax = a[0];
    for (size_t i = 1; i < n; i++) {
        if (a[i] < rmax) right = (long)i;
        else rmax = a[i];
    }
    if (right < 0) { *out_left = 0; *out_right = 0; return 1; } /* already sorted */

    /* Backward pass, running minimum.
     * The left edge is the first index that rises above the running min,
     * i.e. the first element with something smaller after it. */
    size_t left = 0;
    int32_t rmin = a[n - 1];
    for (long i = (long)n - 2; i >= 0; i--) {
        if (a[i] > rmin) left = (size_t)i;
        else rmin = a[i];
    }

    *out_left = left;
    *out_right = (size_t)right;
    return 0;
}

/*
 * Fill confirmed[i] = 1 for every element already in its final sorted position
 * (everything outside the window), 0 for the elements still inside the window.
 * Returns the count of confirmed positions. O(n) time.
 */
size_t cpd_confirmed(const int32_t *a, size_t n, unsigned char *confirmed)
{
    size_t left, right;
    if (cpd_window(a, n, &left, &right)) {          /* sorted: all confirmed */
        for (size_t i = 0; i < n; i++) confirmed[i] = 1;
        return n;
    }
    size_t count = 0;
    for (size_t i = 0; i < n; i++) {
        confirmed[i] = (i < left || i > right) ? 1 : 0;
        count += confirmed[i];
    }
    return count;
}

/* -------------------------------------------------------------------------
 * Demo. Build with:  gcc -DCPD_DEMO -O2 -o cpd confirmed_position.c && ./cpd
 * ------------------------------------------------------------------------- */
#ifdef CPD_DEMO
#include <stdio.h>

static void report(const int32_t *a, size_t n, const char *label)
{
    size_t l, r;
    int sorted = cpd_window(a, n, &l, &r);
    printf("%-18s ", label);
    if (sorted) {
        printf("already sorted: all %zu positions confirmed\n", n);
    } else {
        printf("window [%zu, %zu], %zu of %zu positions confirmed in final place\n",
               l, r, n - (r - l + 1), n);
    }
}

int main(void)
{
    int32_t a1[] = {1, 2, 6, 4, 5, 3, 7, 8, 9};   /* dirty middle */
    int32_t a2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};   /* sorted */
    int32_t a3[] = {5, 1, 2, 3, 4};               /* one far-displaced head */
    int32_t a4[] = {2, 1};                          /* minimal swap */
    report(a1, sizeof(a1)/sizeof(a1[0]), "dirty middle:");
    report(a2, sizeof(a2)/sizeof(a2[0]), "sorted:");
    report(a3, sizeof(a3)/sizeof(a3[0]), "displaced head:");
    report(a4, sizeof(a4)/sizeof(a4[0]), "swap:");
    return 0;
}
#endif
