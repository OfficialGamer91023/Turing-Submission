#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;
struct Box {
    int x1, y1, x2, y2;
    int id;
    
    Box(int x1=0, int y1=0, int x2=0, int y2=0, int id=0) : x1(x1), y1(y1), x2(x2), y2(y2), id(id) {}
    
    // Check if two boxes share exactly one corner point (for same set)
    bool sharesCorner(const Box& other) const {
        // List of all corners
        vector<pair<int, int>> corners1 = {{x1, y1}, {x1, y2}, {x2, y1}, {x2, y2}};
        vector<pair<int, int>> corners2 = {{other.x1, other.y1}, {other.x1, other.y2}, {other.x2, y1}, {other.x2, other.y2}};
        
        int sharedCorners = 0;
        for (auto& c1 : corners1) {
            for (auto& c2 : corners2) {
                if (c1 == c2) {
                    sharedCorners++;
                }
            }
        }
        
        return sharedCorners == 1;
    }
    
    // Check if two boxes have interior intersection (for different sets)
    bool hasInteriorIntersection(const Box& other) const {
        // For interior intersection, we need overlap in both dimensions
        // Interior means we don't count just touching at edges
        return x1 < other.x2 && x2 > other.x1 && y1 < other.y2 && y2 > other.y1;
    }
};
class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;
    
public:
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    void unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return;
        
        if (rank[px] < rank[py]) {
            parent[px] = py;
        } else {
            parent[py] = px;
            if (rank[px] == rank[py]) {
                rank[px]++;
            }
        }
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    vector<Box> setA, setB;
    
    // Read Set A
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        setA.emplace_back(x1, y1, x2, y2, i);
    }
    
    // Read Set B
    for (int i = 0; i < m; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        setB.emplace_back(x1, y1, x2, y2, i + n);
    }
    
    // Create UnionFind for all boxes (n + m total)
    UnionFind uf(n + m);
    
    // Apply Rule 1: Connect boxes within the same set that share exactly one corner
    // For Set A
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (setA[i].sharesCorner(setA[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // For Set B
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            if (setB[i].sharesCorner(setB[j])) {
                uf.unite(i + n, j + n);
            }
        }
    }
    
    // Apply Rule 2: Connect boxes from different sets with interior intersection
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (setA[i].hasInteriorIntersection(setB[j])) {
                uf.unite(i, j + n);
            }
        }
    }
    
    // Count distinct intersections (connected components with at least one from A and one from B)
    set<int> rootsWithA, rootsWithB;
    
    // Find roots of all components containing boxes from A
    for (int i = 0; i < n; i++) {
        rootsWithA.insert(uf.find(i));
    }
    
    // Find roots of all components containing boxes from B
    for (int i = 0; i < m; i++) {
        rootsWithB.insert(uf.find(i + n));
    }
    
    // Count components that have both A and B boxes
    int intersections = 0;
    for (int root : rootsWithA) {
        if (rootsWithB.count(root)) {
            intersections++;
        }
    }
    
    cout << intersections << endl;
    
    return 0;
}
