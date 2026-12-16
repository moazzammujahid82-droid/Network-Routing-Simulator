#ifndef BELLMANFORD_CPP
#define BELLMANFORD_CPP

#include "Common.cpp"
#include "Graph.cpp"

PathResult bellmanFord(const Graph &g, int src) {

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

    r.dist[src] = 0;


    for (int pass = 1; pass < g.count; pass++) {
        bool changed = false;

        for (int u = 0; u < g.count; u++) {

            if (!isRouter(g, u) || r.dist[u] >= INF) {
                continue;                 
            }

            for (Edge* e = g.routers[u].head; e != nullptr; e = e->next) {

                if (!e->active || !isRouter(g, e->to)) {
                    continue;
                }

                r.steps++;                   
               
                int newDist = r.dist[u] + e->weight;
               
                if (newDist < r.dist[e->to]) {
                    r.dist[e->to] = newDist;
                    r.parent[e->to] = u;
                    changed = true;
                }
            }
        }

        if (!changed) {
            break;                           
        }
    }

    for (int u = 0; u < g.count; u++) {

        if (!isRouter(g, u) || r.dist[u] >= INF) {
            continue;
        }

        for (Edge* e = g.routers[u].head; e != nullptr; e = e->next) {
            if (!e->active || !isRouter(g, e->to)) {
                continue;
            }
            if (r.dist[u] + e->weight < r.dist[e->to]) {
                r.negativeCycle = true;
            }
        }
    }
    return r;
}


#endif
