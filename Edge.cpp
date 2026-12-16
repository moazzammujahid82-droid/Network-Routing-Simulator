#include <iostream>
#include "Common.cpp"

using namespace std;

struct Edge{

    int to;
    int weight;
    bool active;
    Edge* next;

};

struct Router{

    string name;
    Edge* head;
    bool exists;

};

struct Graph{

    int routers[MAXN];
    int count = 0;

};

void inItGraph(){

}