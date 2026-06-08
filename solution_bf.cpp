/*
  Chain Intersection Counting — Brute Force Solution
  ---------------------------------------------------
  O((n+m)^2) — for small inputs / validation only.
  Checks every pair of boxes for both connectivity rules.
*/
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p;
    vector<bool> hasA, hasB;
    DSU(int n) : p(n), hasA(n, false), hasB(n, false) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        p[b] = a;
        hasA[a] = hasA[a] || hasA[b];
        hasB[a] = hasB[a] || hasB[b];
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<array<int,4>> boxes(n + m);
    for (int i = 0; i < n + m; i++)
        cin >> boxes[i][0] >> boxes[i][1] >> boxes[i][2] >> boxes[i][3];

    DSU dsu(n + m);
    for (int i = 0; i < n; i++) dsu.hasA[i] = true;
    for (int i = n; i < n + m; i++) dsu.hasB[i] = true;

    for (int i = 0; i < n + m; i++) {
        for (int j = i + 1; j < n + m; j++) {
            bool sameSet = (i < n) == (j < n);

            if (sameSet) {
                // Rule 1: share exactly one corner point
                // Corners of i
                int cx[4] = {boxes[i][0], boxes[i][0], boxes[i][2], boxes[i][2]};
                int cy[4] = {boxes[i][1], boxes[i][3], boxes[i][1], boxes[i][3]};
                // Corners of j
                int dx[4] = {boxes[j][0], boxes[j][0], boxes[j][2], boxes[j][2]};
                int dy[4] = {boxes[j][1], boxes[j][3], boxes[j][1], boxes[j][3]};
                int shared = 0;
                for (int a = 0; a < 4; a++)
                    for (int b = 0; b < 4; b++)
                        if (cx[a] == dx[b] && cy[a] == dy[b]) shared++;
                if (shared == 1) dsu.unite(i, j);
            } else {
                // Rule 2: strict interior overlap
                // A is whichever is from set A
                int ai = (i < n) ? i : j;
                int bi = (i < n) ? j : i;
                auto& a = boxes[ai];
                auto& b = boxes[bi];
                bool xoverlap = a[0] < b[2] && b[0] < a[2];
                bool yoverlap = a[1] < b[3] && b[1] < a[3];
                if (xoverlap && yoverlap) dsu.unite(i, j);
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < n + m; i++)
        if (dsu.find(i) == i && dsu.hasA[i] && dsu.hasB[i])
            ans++;

    cout << ans << "\n";
    return 0;
}
