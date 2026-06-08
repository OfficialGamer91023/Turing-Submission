#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
using namespace std;

struct Box {
    long long x1, y1, x2, y2;
    int id;
    
    Box(long long _x1 = 0, long long _y1 = 0, long long _x2 = 0, long long _y2 = 0, int _id = 0) 
        : x1(_x1), y1(_y1), x2(_x2), y2(_y2), id(_id) {}
    
    // Check if two boxes share exactly one corner point (for same set)
    bool sharesCorner(const Box& other) const {
        if (id == other.id) return false; // Same box
        
        // Check all 4 corners of this box against all 4 corners of other box
        vector<pair<long long, long long>> corners1 = {{x1, y1}, {x1, y2}, {x2, y1}, {x2, y2}};
        vector<pair<long long, long long>> corners2 = {{other.x1, other.y1}, {other.x1, other.y2}, 
                                                       {other.x2, other.y1}, {other.x2, other.y2}};
        
        int sharedCorners = 0;
        for (auto& c1 : corners1) {
            for (auto& c2 : corners2) {
                if (c1.first == c2.first && c1.second == c2.second) {
                    sharedCorners++;
                }
            }
        }
        
        return sharedCorners == 1;
    }
    
    // Check if two boxes have interior intersection (for different sets)
    bool hasInteriorIntersection(const Box& other) const {
        // For interior intersection, we need overlap in both dimensions
        // and the overlap must have positive area
        long long overlapX = max(0LL, min(x2, other.x2) - max(x1, other.x1));
        long long overlapY = max(0LL, min(y2, other.y2) - max(y1, other.y1));
        
        return overlapX > 0 && overlapY > 0;
    }
};

class UnionFind {
private:
    vector<int> parent, rank;
    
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
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX == rootY) return;
        
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else {
            parent[rootY] = rootX;
            if (rank[rootX] == rank[rootY]) {
                rank[rootX]++;
            }
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    vector<Box> boxes;
    
    // Read Set A boxes
    for (int i = 0; i < n; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        boxes.push_back(Box(x1, y1, x2, y2, 0)); // id 0 for Set A
    }
    
    // Read Set B boxes
    for (int i = 0; i < m; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        boxes.push_back(Box(x1, y1, x2, y2, 1)); // id 1 for Set B
    }
    
    UnionFind uf(n + m);
    
    // Apply Rule 1: Chain links within same set
    // Connect boxes from Set A that share exactly one corner
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (boxes[i].sharesCorner(boxes[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // Connect boxes from Set B that share exactly one corner
    for (int i = n; i < n + m; i++) {
        for (int j = i + 1; j < n + m; j++) {
            if (boxes[i].sharesCorner(boxes[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // Apply Rule 2: Cross-set overlap
    // Connect boxes from Set A and Set B if they have interior intersection
    for (int i = 0; i < n; i++) {
        for (int j = n; j < n + m; j++) {
            if (boxes[i].hasInteriorIntersection(boxes[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // Count distinct intersections (connected components with at least one box from each set)
    map<int, pair<bool, bool>> components; // root -> (has_A, has_B)
    
    for (int i = 0; i < n + m; i++) {
        int root = uf.find(i);
        if (i < n) {
            components[root].first = true;  // has box from Set A
        } else {
            components[root].second = true; // has box from Set B
        }
    }
    
    int result = 0;
    for (auto& [root, hasAB] : components) {
        if (hasAB.first && hasAB.second) {
            result++;
        }
    }
    
    cout << result << endl;
    
    return 0;
}
