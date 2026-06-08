/*
  Test Case Generator for Chain Intersection Counting
  Usage: ./generator <seed> <n> <m> <maxCoord>
*/
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]){
    int seed = argc > 1 ? atoi(argv[1]) : 42;
    int n    = argc > 2 ? atoi(argv[2]) : 5;
    int m    = argc > 3 ? atoi(argv[3]) : 5;
    int C    = argc > 4 ? atoi(argv[4]) : 20;

    mt19937 rng(seed);
    auto rnd = [&](int lo, int hi){ return uniform_int_distribution<int>(lo,hi)(rng); };

    cout << n << " " << m << "\n";
    for (int t = 0; t < n + m; t++){
        int x1 = rnd(0, C - 1);
        int x2 = rnd(x1 + 1, C);
        int y1 = rnd(0, C - 1);
        int y2 = rnd(y1 + 1, C);
        cout << x1 << " " << y1 << " " << x2 << " " << y2 << "\n";
    }
    return 0;
}
