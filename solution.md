# Solution Explanation: Chain Intersection Counting

## Overview

We build a graph G on all (n + m) boxes and count connected components that contain at least one box from each set. The solution uses **Union-Find (DSU)** augmented with set-membership flags, and processes the two connectivity rules separately using efficient geometric algorithms.

**Total complexity:** O((n + m) log(n + m))

---

## Data Structures

### DSU with Set Membership

Each node (box) belongs to one DSU component. Each component tracks two boolean flags:
- `hasA`: does the component contain at least one Set A box?
- `hasB`: does the component contain at least one Set B box?

When two components are merged, the flags are OR'd. At the end, we count roots where both `hasA` and `hasB` are true.

---

## Rule 1: Chain Links (Same-Set Corner Touch)

Two boxes from the same set are chain-linked iff they share **exactly one corner point**.

### Key Observation

A box has four corners: (x1,y1), (x1,y2), (x2,y1), (x2,y2). Two axis-aligned boxes share exactly one corner iff one corner of box A equals one corner of box B, and no other pair of corners coincides.

### Algorithm

1. For each set (A and B independently), build a hash map: **corner point → list of boxes having that corner**.
2. For each corner point with ≥ 2 boxes, check all pairs in that group:
   - Count how many corner pairs coincide between the two boxes.
   - If exactly 1 pair coincides, the boxes are chain-linked → `dsu.unite(i, j)`.

**Why this is correct:** Two boxes sharing 2 or more corners would share an edge (two adjacent corners) or overlap completely. Since boxes are non-degenerate (x1 < x2, y1 < y2), exactly one shared corner means they touch diagonally — the canonical "chain link."

**Complexity:** O((n + m) × α) amortized with hashing; total O(n + m) in practice since most corner groups have size ≤ 2.

---

## Rule 2: Cross-Set Strict Interior Overlap

An A-box and a B-box overlap strictly iff:
```
a.x1 < b.x2  AND  b.x1 < a.x2  (strict x-overlap)
a.y1 < b.y2  AND  b.y1 < a.y2  (strict y-overlap)
```

### Sweep Line Algorithm

We use a **sweep line on the x-axis**:

1. Create two event types per box: `START` at x = x1, `END` at x = x2.
2. Sort events by x-coordinate. At the same x, process `END` events before `START` events (ensures strict x-overlap: if one box ends at x=5 and another starts at x=5, they do NOT strictly overlap).
3. Maintain two ordered sets, `activeA` and `activeB`, of currently "open" boxes, sorted by their y1 coordinate (with y2 as tiebreaker).

**When a Set A box starts:**
- Query `activeB` for all intervals [y1, y2] with y1 < a.y2 AND y2 > a.y1 (strict y-overlap).
- Union the new A-box with each found B-box.

**When a Set B box starts:**
- Query `activeA` analogously.

**When any box ends:**
- Remove it from the active set.

### Why Correct

A box is active on the x-axis exactly during (x1, x2). Two boxes from opposite sets are both active simultaneously only if their x-intervals strictly overlap. Querying for y-overlap among currently active boxes gives exactly the cross-set strictly overlapping pairs.

### Query Implementation

The active set is a `std::set<tuple<y1, y2, idx>>` sorted by y1. For a query interval [qy1, qy2]:
- We want all entries with `y1 < qy2` AND `y2 > qy1`.
- Use `lower_bound({qy2, ...})` to get an upper bound on y1.
- Iterate from the beginning up to that bound, checking `y2 > qy1`.

**Complexity:** O((n + m + K) log(n + m)) where K is the number of cross-set overlapping pairs found. In the worst case K = O(n·m), but in practice the sweep + DSU ensures each meaningful union is processed once.

---

## Final Count

After processing both rules, iterate over all (n + m) DSU roots and count those where both `hasA` and `hasB` are true.

---

## Example Walkthrough (Example 1)

```
A0=(0,0,2,2), A1=(2,2,4,4), A2=(4,4,6,6)
B0=(1,1,3,3), B1=(3,3,5,5)
```

**Rule 1 (same-set corner touches):**
- A0 top-right (2,2) == A1 bottom-left (2,2): 1 shared corner → unite A0, A1
- A1 top-right (4,4) == A2 bottom-left (4,4): 1 shared corner → unite A1, A2
- (B0 and B1 have no shared corners)

**Rule 2 (sweep line):**
- At x=1, B0 starts. A-active = {}. No unions.
- At x=1, A0 starts. B-active = {B0 y=[1,3]}. A0 y=[0,2]: 0<3 and 1<2 → strict overlap → unite A0, B0
- At x=2, A0 ends.
- At x=2, A1 starts. B-active = {B0}. A1 y=[2,4]: 2<3 and 1<4 → unite A1, B0
- At x=3, B0 ends. B1 starts. A-active = {A1}. A1 y=[2,4]: 2<5 and 3<4 → unite A1, B1
- ... (A2 and B1 also overlap)

Final: all 5 boxes in one component with hasA=true, hasB=true → **answer = 1**.

---

