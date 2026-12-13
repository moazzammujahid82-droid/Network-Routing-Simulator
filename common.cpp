#ifndef COMMON_CPP
#define COMMON_CPP

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAXN = 50;
const int INF = 1000000000;

struct PathResult {
    bool negativeCycle;
    int dist[MAXN];
    int parent[MAXN];
    int steps;
};

#endif
