# Chain Intersection Counting

**Time Limit:** 2 seconds  
**Memory Limit:** 256 MB

---

## Problem Statement

You are given two sets of axis-aligned bounding boxes on a 2D plane. Set A contains **n** boxes and Set B contains **m** boxes.

The following connectivity rules define a graph **G** over all n + m boxes:

**Rule 1 — Chain links (same set):**  
Two boxes from the **same set** are chain-linked if and only if they share exactly one corner point. That is, a corner of one box coincides with a corner of the other box, and they do not overlap.

**Rule 2 — Cross-set overlap (opposite sets):**  
Two boxes, one from Set A and one from Set B, are connected if their interiors share a region of positive area (strict interior intersection).

Note: Two boxes that share only an edge (but not a corner point in the above sense) are **not** connected by either rule. Two boxes from opposite sets that share only a corner point are also **not** connected.

An **intersection** is a connected component of G that contains at least one box from Set A **and** at least one box from Set B.

Find the **number of distinct intersections**.

---

## Input Format

The first line contains two integers **n** and **m**.

The next **n** lines each contain four integers **x1 y1 x2 y2** — the bounding box of the i-th box of Set A, where **(x1, y1)** is the bottom-left corner and **(x2, y2)** is the top-right corner.

The next **m** lines each contain four integers **x1 y1 x2 y2** — the bounding boxes of Set B.

---

## Output Format

Print a single integer — the number of distinct intersections.

---

## Constraints

- $1 \leq n, m \leq 10^5$
- $0 \leq x1 < x2 \leq 10^9$
- $0 \leq y1 < y2 \leq 10^9$

---

## Examples

### Example 1

**Input:**
```
3 2
0 0 2 2
2 2 4 4
4 4 6 6
1 1 3 3
3 3 5 5
```

**Output:**
```
1
```

**Explanation:** A0, A1, A2 are chain-linked (diagonal corners). B0 overlaps A0 and A1; B1 overlaps A1 and A2. All five boxes end up in a single component that contains both A and B boxes.

---

### Example 2

**Input:**
```
2 2
0 0 2 2
5 5 7 7
1 1 3 3
6 6 8 8
```

**Output:**
```
2
```

**Explanation:** A0 overlaps B0 (one component); A1 overlaps B1 (another component). No chain links connect them.

---

### Example 3

**Input:**
```
4 2
0 0 2 2
2 2 4 4
5 5 7 7
7 7 9 9
1 1 3 3
6 6 8 8
```

**Output:**
```
2
```

**Explanation:** {A0, A1, B0} and {A2, A3, B1} form two separate mixed components.

---

### Example 4

**Input:**
```
2 2
0 0 2 2
2 2 4 4
6 6 8 8
8 8 10 10
```

**Output:**
```
0
```

**Explanation:** A0–A1 are chain-linked (same set) and B0–B1 are chain-linked (same set), but no A-box overlaps any B-box.

---

### Example 5

**Input:**
```
1 1
0 0 3 3
3 0 6 3
```

**Output:**
```
0
```

**Explanation:** A0 and B0 share an entire edge (x=3, y from 0 to 3), but Rule 2 requires strict interior overlap. Sharing only a boundary edge does not count.

---

### Example 6

**Input:**
```
1 1
0 0 2 2
2 2 4 4
```

**Output:**
```
0
```

**Explanation:** A0 and B0 share exactly one corner point (2,2). However, Rule 2 requires strict interior overlap for cross-set connections, and Rule 1 only applies within the same set. So no edge exists.
