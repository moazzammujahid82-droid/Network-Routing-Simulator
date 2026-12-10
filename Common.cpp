#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX = 50;
const int INF = 10000000000;

struct PathResult{

    bool negativeCycle;
    int distance[MAX];
    int parent[MAX];
    int steps;

};