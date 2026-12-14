# Pendry Sort

> Part of my [portfolio](https://github.com/Spendry/portfolio).

Eight sorting algorithms from first principles, developed and benchmarked in the open against four standard sorts. The headline: an adaptive integer sort that completes a 35-pattern benchmark at 1M elements **4.6x faster than introsort in aggregate**, with the most pattern wins of any algorithm tested.

**Read the paper: [paper.md](paper.md)**

![Benchmark coverage by algorithm](assets/benchmark-coverage.svg)

## What's here

- [paper.md](paper.md): the consolidated paper. One observation about disorder, five axioms, three algorithm lineages, three rediscoveries named honestly, and the full family on one benchmark table.
- [algorithms/](algorithms/): each algorithm as a standalone file, extracted verbatim from the benchmark so it can be read without the harness. Every header states that algorithm's benchmark standing, failures included.
- [benchmarks/pendry_benchmark.c](benchmarks/pendry_benchmark.c): the C suite. The eight algorithms and the four baselines, all 35 data patterns, correctness verified on every trial.
- [benchmarks/pendry_benchmark.py](benchmarks/pendry_benchmark.py): the Python suite from the series' first era.
- [assets/](assets/): the figures.
- [confirmed-position-detection/](confirmed-position-detection/): the O(n) certificate at the front of Sieve Sort, with its reconstructed paper and reference code. Moved here from its own repo on 2026-12-12.

## Reproduce it

```
gcc -O2 -o pendry_bench benchmarks/pendry_benchmark.c -lm
./pendry_bench
```

The timings in the paper come from one machine; the ratios are the claims. Run it on yours and check.

## Credit and license

Design, architecture and testing: S. Pendry. Code: Claude (Anthropic), written from plain-English descriptions. S. Pendry cannot read C, so every result here was checked by running the benchmark, not by reading the source; the paper's [How this was built](paper.md#how-this-was-built) tells it in full. The three known algorithms it rediscovered are named in the paper, not claimed.

Text [CC BY 4.0](LICENSE-TEXT) · Code [Apache 2.0](LICENSE)
