#ifndef DIJKSTRA_CPP
#define DIJKSTRA_CPP

#include "Common.cpp"
#include "Graph.cpp"
#include "Heap.cpp"


PathResult dijkstra(const Graph &g, int src) {
    
    PathResult r;
    r.negativeCycle = false;     
    r.steps = 0;

    for (int i = 0; i < MAXN; i++) {
        r.dist[i] = INF;         
        r.parent[i] = -1;        
    }

    if (!isRouter(g, src)) {
        return r;                
    }

    bool done[MAXN];             
    
    for (int i = 0; i < MAXN; i++) {
        done[i] = false;
    }

    MinHeap h;
    heapInit(h);
    r.dist[src] = 0;
    heapInsert(h, src, 0);

    while (!heapIsEmpty(h)) {
     
        HeapNode top = heapExtractMin(h);
        int u = top.node;

        if (done[u]) {
        
            continue;            
        }

        done[u] = true;

        for (Edge* e = g.routers[u].head; e != nullptr; e = e->next) {
            
            if (!e->active) {
                continue;        
            }
            
            int v = e->to;
            
            if (!isRouter(g, v)) {
                continue;
            }

            if (done[v]) {
                continue;                            
            }
            r.steps++;           

            int newDist = r.dist[u] + e->weight;
            
            if (newDist < r.dist[v]) {
            
                r.dist[v] = newDist;
                r.parent[v] = u;
                heapInsert(h, v, newDist);
            }
        }
    }
    return r;
}

void printPathRec(const Graph &g, const PathResult &r, int node) {

    if (r.parent[node] != -1) {
        printPathRec(g, r, r.parent[node]);
        cout << " -> ";
    }

    cout << getName(g, node);
}

void printPath(const Graph &g, const PathResult &r, int dest) {

    if (!isRouter(g, dest) || r.dist[dest] >= INF) {
        cout << "No route to " << getName(g, dest) << "\n";
        return;
    }

    cout << "Path: ";
    printPathRec(g, r, dest);
    cout << "  (cost: " << r.dist[dest] << ")\n";
}

void printRoute(const Graph &g, const PathResult &r, int dest) {

    if (!isRouter(g, dest) || r.dist[dest] >= INF) {
        cout << "no route";
        return;
    }

    printPathRec(g, r, dest);
    cout << "  (cost " << r.dist[dest] << ")";
}

void failLinkAndReroute(Graph &g, int a, int b, int src, int dest) {

    if (!isRouter(g, src) || !isRouter(g, dest) || !isRouter(g, a) || !isRouter(g, b)) {
        cout << "Invalid router.\n";
        return;
    }

    cout << "Route before failure:\n  ";
    PathResult before = dijkstra(g, src);
    printPath(g, before, dest);

    if (!setLinkState(g, a, b, false)) {
        cout << "There is no link between " << getName(g, a)
             << " and " << getName(g, b) << ".\n";
        return;
    }
    cout << "Link " << getName(g, a) << " - " << getName(g, b) << " has failed.\n";

    cout << "Route after failure:\n  ";
    PathResult after = dijkstra(g, src);
    printPath(g, after, dest);
}

#endif
