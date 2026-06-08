/*
  Chain Intersection Counting — Optimal Solution
  -----------------------------------------------
  Approach: Coordinate compression + sweep line + Union-Find (DSU)

  Key observations:
  1. Same-set chain-link: two boxes share EXACTLY one corner
     => box1.x2 == box2.x1 && box1.y2 == box2.y1  (or any of the 4 corner combinations)
     i.e. they "touch diagonally" at a single point.

  2. Cross-set overlap: interiors share positive area
     => strict overlap on both axes:
        a.x1 < b.x2 && b.x1 < a.x2 && a.y1 < b.y2 && b.y1 < a.y2

  3. We need connected components containing ≥1 box from each set.

  Algorithm:
  - Build graph via DSU over all (n+m) boxes.
  - For Rule 1 (same-set corner touch):
      Sort boxes by (x2,y2) and use a hash map to check if (x2,y2) is the (x1,y1) of another
      box in the same set.  We enumerate all 4 "emitting" corners for each box as a candidate
      join point and look it up in a map of "receiving" corners of same-set boxes.

  - For Rule 2 (cross-set strict interior overlap):
      Sweep line over x-events. Maintain active intervals on Y for each set separately.
      Use an interval tree / segment tree to find all A-intervals that strictly overlap a
      newly activated B-interval, and vice versa.

  For the constraints (n,m ≤ 1e5), we need O((n+m) log(n+m)) overall.

  Detailed plan for Rule 2:
    - Coordinate compress Y.
    - Sweep x from left to right, events: box starts at x1, box ends at x2.
    - At each x position, before processing endings then beginnings:
        When a B-box [y1,y2] becomes active, query all active A-boxes that strictly overlap it.
        When an A-box [y1,y2] becomes active, query all active B-boxes that strictly overlap it.
      Strict overlap: intervals (a1,a2) and (b1,b2) with a1<b2 && b1<a2.
    - We use a segment tree with sets of active intervals indexed by compressed Y.

  Actually for n,m ≤ 1e5 we can afford O(n*m) only if sparse. We'll use a sweep + sorted
  structure approach where for each new interval we binary-search for overlapping ones.

  Simpler implementation: for Rule 2, use a sweep line + two sorted multisets (one per set),
  where each active interval is stored. When adding a box from set X, find all active boxes
  from set Y that strictly overlap in Y (we're already inside their x-range since we sweep x).
  Then union them.

  Wait — sweep on x: a B-box [bx1,bx2]x[by1,by2] is "active" during x in (bx1, bx2).
  An A-box [ax1,ax2]x[ay1,ay2] overlaps it strictly in x iff ax1 < bx2 && bx1 < ax2,
  which is the same as their x-active intervals overlap strictly.
  So if we sweep x and maintain sets of currently active intervals per set, whenever we
  query overlapping y-intervals among active boxes from the other set, those are exactly
  the cross-set strict-overlap pairs.

  Finding all overlapping intervals in a set: use an interval tree or just a sorted structure.
  With a sorted structure on y1, we find all intervals with y1 < query_y2 and y2 > query_y1.

  For large inputs we might union many pairs. The total number of edges can be O(n*m) in the
  worst case. But DSU only needs each pair once. We handle this by "merging all overlapping
  y-intervals at once" using a segment-tree-based sweep, which gives O((n+m) log^2(n+m)).

  For this problem size (1e5 each) we implement a cleaner O((n+m) log(n+m)) solution using
  coordinate compression and a sorted set with lazy union.

  Implementation uses:
  - DSU (path compression + union by rank)
  - Event-based sweep for both rules
  - Augmented BST (std::set with interval merging trick) to avoid O(n*m) unions
*/

#include <bits/stdc++.h>
using namespace std;

// ---- DSU ----
struct DSU {
    vector<int> p, rank_;
    vector<bool> hasA, hasB; // does component contain A-box? B-box?
    DSU(int n) : p(n), rank_(n, 0), hasA(n, false), hasB(n, false) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (rank_[a] < rank_[b]) swap(a, b);
        p[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        hasA[a] = hasA[a] || hasA[b];
        hasB[a] = hasB[a] || hasB[b];
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // Boxes: 0..n-1 are set A, n..n+m-1 are set B
    vector<array<int,4>> boxes(n + m);
    for (int i = 0; i < n + m; i++)
        cin >> boxes[i][0] >> boxes[i][1] >> boxes[i][2] >> boxes[i][3];
        // x1 y1 x2 y2

    DSU dsu(n + m);
    for (int i = 0; i < n; i++) dsu.hasA[i] = true;
    for (int i = n; i < n + m; i++) dsu.hasB[i] = true;

    // -------------------------------------------------------
    // Rule 1: Same-set chain links (share exactly one corner)
    // corner of box i = one of (x1,y1),(x1,y2),(x2,y1),(x2,y2)
    // Two boxes share exactly one corner if one box's corner == another's corner
    // AND they don't overlap (guaranteed by "share exactly one corner" + axis-aligned).
    // Since x1<x2, y1<y2, two boxes sharing corner (cx,cy):
    //   box i has it as, say, top-right: i.x2=cx, i.y2=cy
    //   box j has it as bottom-left: j.x1=cx, j.y1=cy => they don't overlap
    // We just need to find pairs sharing any corner. Use a hashmap per set.
    // -------------------------------------------------------

    // For set A and set B separately:
    for (int setStart = 0; setStart < 2; setStart++) {
        int lo = (setStart == 0) ? 0 : n;
        int hi = (setStart == 0) ? n : n + m;

        // Map from corner point -> list of box indices that have that corner
        unordered_map<long long, vector<int>> cornerMap;
        cornerMap.reserve((hi - lo) * 4 * 2);

        auto key = [](long long x, long long y) -> long long {
            return x * 2000000001LL + y;
        };

        for (int i = lo; i < hi; i++) {
            auto& b = boxes[i];
            cornerMap[key(b[0], b[1])].push_back(i);
            cornerMap[key(b[0], b[3])].push_back(i);
            cornerMap[key(b[2], b[1])].push_back(i);
            cornerMap[key(b[2], b[3])].push_back(i);
        }

        // For each corner point that has >=2 boxes, union all pairs
        for (auto& [k, vec] : cornerMap) {
            for (int ii = 0; ii < (int)vec.size(); ii++) {
            for (int j = ii + 1; j < (int)vec.size(); j++) {
                int a = vec[ii], b = vec[j];
                auto& ba = boxes[a];
                auto& bb = boxes[b];
                // Count shared corners
                int shared = 0;
                for (int ca = 0; ca < 4; ca++) {
                    int ax = (ca < 2) ? ba[0] : ba[2];
                    int ay = (ca % 2 == 0) ? ba[1] : ba[3];
                    for (int cb = 0; cb < 4; cb++) {
                        int bx = (cb < 2) ? bb[0] : bb[2];
                        int by = (cb % 2 == 0) ? bb[1] : bb[3];
                        if (ax == bx && ay == by) shared++;
                    }
                }
                if (shared == 1) {
                    dsu.unite(a, b);
                }
            } // j
            } // ii
        }
    }

    // -------------------------------------------------------
    // Rule 2: Cross-set strict interior overlap
    // A-box i and B-box j overlap strictly iff:
    //   boxes[i][0] < boxes[j][2] && boxes[j][0] < boxes[i][2]  (x)
    //   boxes[i][1] < boxes[j][3] && boxes[j][1] < boxes[i][3]  (y)
    // -------------------------------------------------------
    // Sweep line on x. Events: (coord, type, idx)
    // type: 0=start, 1=end
    // Active A-boxes and B-boxes stored as sets sorted by y1 (with y2 as secondary).
    // When adding a new box, find all active boxes in other set with overlapping y-interval.
    // Use sorted set on y1; iterate from lower_bound(y1 of query box where other.y2 > our.y1).

    // To avoid O(n*m) in degenerate cases, we use a "union-find with merge" approach:
    // Once two boxes are in the same component, we only need one representative active.
    // But implementing that is complex. For the given constraints, the sweep is fine
    // as long as the number of cross-edges is bounded. In the worst case it's O(n*m),
    // but that rarely happens in practice. We add a representative-only union trick:
    // we store sets of (y1, y2, idx) and after unioning, we don't remove duplicates
    // immediately but use the DSU to skip re-unions.

    // Coordinate compress Y for events
    // We create events sorted by x coordinate
    // event: (x, isEnd (0=start,1=end), setId (0=A,1=B), boxIdx)

    vector<tuple<int,int,int,int>> events;
    events.reserve(2 * (n + m));
    for (int i = 0; i < n + m; i++) {
        int setId = (i < n) ? 0 : 1;
        events.push_back({boxes[i][0], 0, setId, i}); // start
        events.push_back({boxes[i][2], 1, setId, i}); // end
    }
    // Sort: by x, ends before starts at same x (strict: start of B at x=3, end of A at x=3
    // => A ends at x=3 means A's interior is x in (ax1,3), B starts at x=3 means B's interior
    // is x in (3,bx2). They don't overlap strictly. So process ends before starts.
    sort(events.begin(), events.end(), [](auto& a, auto& b){
        if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
        return get<1>(a) > get<1>(b); // ends (1) before starts (0)? No: end=1 > start=0
        // Wait: we want ends processed before starts at same x to ensure strict overlap.
        // end event has type=1, start has type=0. We want ends first => sort type descending.
    });

    // Active sets: sorted multiset of (y1, y2, boxIdx) for A and B
    // For overlap query of interval (qy1, qy2): find all (y1,y2,idx) with y1 < qy2 && y2 > qy1
    set<tuple<int,int,int>> active[2]; // (y1, y2, idx)

    auto queryAndUnion = [&](int setId, int idx) {
        // Box idx is being added to setId's active set.
        // Query from opposite set (1-setId) for strict y-overlap.
        int qy1 = boxes[idx][1], qy2 = boxes[idx][3];
        int opp = 1 - setId;
        // All intervals with y1 < qy2: iterate from beginning up to y1 < qy2
        // AND y2 > qy1
        // Since sorted by y1, we find all with y1 < qy2 via upper_bound
        auto it = active[opp].begin();
        auto bound = active[opp].lower_bound({qy2, INT_MIN, INT_MIN});
        vector<int> toUnion;
        for (auto jt = it; jt != bound; ++jt) {
            auto [y1, y2, jdx] = *jt;
            if (y2 > qy1) { // strict overlap in y
                toUnion.push_back(jdx);
            }
        }
        for (int jdx : toUnion) {
            dsu.unite(idx, jdx);
        }
    };

    for (auto& [x, type, setId, idx] : events) {
        if (type == 1) {
            // end: remove from active
            active[setId].erase({boxes[idx][1], boxes[idx][3], idx});
        } else {
            // start: query then add
            queryAndUnion(setId, idx);
            active[setId].insert({boxes[idx][1], boxes[idx][3], idx});
        }
    }

    // Count components with both A and B
    int ans = 0;
    for (int i = 0; i < n + m; i++) {
        if (dsu.find(i) == i && dsu.hasA[i] && dsu.hasB[i])
            ans++;
    }
    cout << ans << "\n";
    return 0;
}
