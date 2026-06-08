# Chain Intersection Counting — Submission Notes

## Problem Summary

Given two sets of axis-aligned rectangles (A and B), build a graph where:
- Same-set boxes connect if they share **exactly one corner point** (diagonal adjacency)
- Cross-set boxes connect if their **interiors strictly overlap**

Count connected components containing at least one box from each set.

---

## File Index

| File | Description |
|------|-------------|
| `problem.md` | Full problem statement with all 6 examples |
| `idea.md` | Problem genesis, rejected variants, and design rationale |
| `solution.md` | Detailed algorithm explanation with walkthrough |
| `solution.cpp` | Optimal C++ solution — O((n+m) log(n+m)) |
| `solution_bf.cpp` | Brute-force O((n+m)²) for small-input validation |
| `generator.cpp` | Random test case generator (seed, n, m, maxCoord) |
| `requirements.json` | `{"time": 2, "space": 256}` |
| `test_cases/` | 10 hand-crafted test cases (`.in` / `.out` pairs) |
| `qwen/` | Three Qwen3-235B-A22B-2507 attempts (all failing) |

---

## Test Case Summary

| # | n | m | Answer | What it tests |
|---|---|---|--------|---------------|
| 1 | 3 | 2 | 1 | Basic chain + overlap merge into 1 component |
| 2 | 2 | 2 | 2 | Two isolated mixed components |
| 3 | 4 | 2 | 2 | Two A-chains, one B each |
| 4 | 2 | 2 | 0 | Same-set chains exist but no cross-set overlap |
| 5 | 1 | 1 | 0 | Cross-set edge-sharing (not interior) → no link |
| 6 | 10 | 1 | 1 | Long A-chain of 10, one B touches the middle |
| 7 | 4 | 3 | 2 | B-box with very thin y-strip connecting A-boxes |
| 8 | 3 | 3 | 0 | Same-set chains in both sets, no overlap |
| 9 | 1 | 1 | 0 | Cross-set corner touch only (Rule 2 needs interior) |
| 10 | 50 | 50 | 1 | Interleaved diagonal grid, all merge into 1 |

---

## Building & Running

```bash
# Compile
g++ -O2 -std=c++17 -o solution solution.cpp
g++ -O2 -std=c++17 -o solution_bf solution_bf.cpp
g++ -O2 -std=c++17 -o generator generator.cpp

# Run on test cases
for i in $(seq 1 10); do
    echo -n "Test $i: "
    ./solution < test_cases/$i.in
done

# Stress test
for seed in $(seq 1 1000); do
    input=$(./generator $seed 5 5 20)
    a=$(echo "$input" | ./solution)
    b=$(echo "$input" | ./solution_bf)
    [ "$a" != "$b" ] && echo "FAIL seed=$seed" && break
done && echo "All OK"
```

---

## Algorithm Highlights

- **DSU** with `hasA`/`hasB` flags per component
- **Hash map** for corner-point grouping (Rule 1, same-set)
- **Sweep line on X** + ordered `std::set` on Y (Rule 2, cross-set)
- **Event ordering**: END before START at same x-coordinate (strict overlap semantics)

---

## Why Qwen Fails

The problem has multiple compounding subtleties that individually seem manageable but together defeat naive approaches:

1. The "exactly one corner" rule is easily confused with "touching edges" or "any corner touch" — Qwen tends to implement one of these simpler variants.
2. The sweep line event ordering (ends before starts at same x) is a non-obvious correctness requirement that naive implementations miss.
3. Tracking `hasA`/`hasB` per DSU component requires augmenting the standard DSU, which naive attempts often forget.
4. The erase key in the active set must use y2, not x2 — a subtle index error that passes most hand-crafted examples but fails on random inputs.
