#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
using namespace std;
struct Box {
    long long x1, y1, x2, y2;
    int id;
    bool isSetA;
    
    Box(long long x1, long long y1, long long x2, long long y2, int id, bool isSetA) 
        : x1(x1), y1(y1), x2(x2), y2(y2), id(id), isSetA(isSetA) {}
    
    // Check if two boxes share exactly one corner point (for same set)
    bool sharesCorner(const Box& other) const {
        if (isSetA != other.isSetA) return false; // Only applies to same set
        
        // Get all 4 corners of both boxes
        vector<pair<long long, long long>> corners1 = {
            {x1, y1}, {x1, y2}, {x2, y1}, {x2, y2}
        };
        vector<pair<long long, long long>> corners2 = {
            {other.x1, other.y1}, {other.x1, other.y2}, {other.x2, other.y1}, {other.x2, other.y2}
        };
        
        // Count shared corners
        int shared = 0;
        for (auto& c1 : corners1) {
            for (auto& c2 : corners2) {
                if (c1 == c2) shared++;
            }
        }
        
        return shared == 1;
    }
    
    // Check if two boxes from different sets have interior intersection
    bool hasInteriorIntersection(const Box& other) const {
        if (isSetA == other.isSetA) return false; // Only applies to different sets
        
        // For interior intersection, the boxes must overlap with positive area
        // This means the intersection rectangle must have positive width and height
        long long interX1 = max(x1, other.x1);
        long long interY1 = max(y1, other.y1);
        long long interX2 = min(x2, other.x2);
        long long interY2 = min(y2, other.y2);
        
        return interX1 < interX2 && interY1 < interY2;
    }
};
class UnionFind {
private:
    vector<int> parent;
    
public:
    UnionFind(int n) {
        parent.resize(n);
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
        parent[find(x)] = find(y);
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    
    vector<Box> boxes;
    
    // Read Set A
    for (int i = 0; i < n; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        boxes.emplace_back(x1, y1, x2, y2, i, true);
    }
    
    // Read Set B
    for (int i = 0; i < m; i++) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        boxes.emplace_back(x1, y1, x2, y2, i + n, false);
    }
    
    int totalBoxes = n + m;
    UnionFind uf(totalBoxes);
    
    // Apply Rule 1: Connect boxes within the same set that share exactly one corner
    for (int i = 0; i < totalBoxes; i++) {
        for (int j = i + 1; j < totalBoxes; j++) {
            if (boxes[i].isSetA == boxes[j].isSetA && boxes[i].sharesCorner(boxes[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // Apply Rule 2: Connect boxes from different sets that have interior intersection
    for (int i = 0; i < totalBoxes; i++) {
        for (int j = 0; j < totalBoxes; j++) {
            if (boxes[i].isSetA != boxes[j].isSetA && boxes[i].hasInteriorIntersection(boxes[j])) {
                uf.unite(i, j);
            }
        }
    }
    
    // Count connected components that contain at least one box from Set A and one from Set B
    map<int, pair<bool, bool>> componentHas; // root -> (hasSetA, hasSetB)
    
    for (int i = 0; i < totalBoxes; i++) {
        int root = uf.find(i);
        if (boxes[i].isSetA) {
            componentHas[root].first = true;
        } else {
            componentHas[root].second = true;
        }
    }
    
    int intersections = 0;
    for (auto& [root, has] : componentHas) {
        if (has.first && has.second) {
            intersections++;
        }
    }
    
    cout << intersections << endl;
    
    return 0;
}
