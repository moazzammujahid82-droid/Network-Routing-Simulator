#ifndef ROUTING_CPP
#define ROUTING_CPP

#include "Common.cpp"
#include "Graph.cpp"
#include "Dijkstra.cpp"
#include "BellmanFord.cpp"

void showRoutingTable(const Graph &g, const PathResult &r, int src) {
    cout << "Routing table of " << getName(g, src) << ":\n";
    cout << "  " << left << setw(14) << "Destination"
         << setw(12) << "Next hop" << "Cost\n" << right;

    for (int d = 0; d < g.count; d++) {
        if (!isRouter(g, d) || d == src) {
            continue;
        }
        cout << "  " << left << setw(14) << getName(g, d);

        if (r.dist[d] >= INF) {
            cout << setw(12) << "-" << "unreachable\n" << right;
            continue;
        }
        int hop = d;
        int guard = 0;                              
        while (r.parent[hop] != src && r.parent[hop] != -1 && guard < MAXN) {
            hop = r.parent[hop];
            guard++;
        }
        cout << setw(12) << getName(g, hop) << r.dist[d] << "\n" << right;
    }
}

void compareAlgorithms(const Graph &g, int src, int dest) {
    if (!isRouter(g, src) || !isRouter(g, dest)) {
        cout << "Invalid router.\n";
        return;
    }

    PathResult d = dijkstra(g, src);
    PathResult b = bellmanFord(g, src);

    cout << "Comparison: " << getName(g, src) << " -> " << getName(g, dest) << "\n";

    cout << "  Dijkstra     : ";
    printRoute(g, d, dest);
    cout << "   [checks: " << d.steps << "]\n";
    
    cout << "  Bellman-Ford : ";
    if (b.negativeCycle) {
        cout << "NEGATIVE CYCLE found, no shortest path exists";
    } else {
        printRoute(g, b, dest);
    }
    cout << "   [checks: " << b.steps << "]\n";

    if (b.negativeCycle) {
        cout << "  Dijkstra cannot detect this. Its answer above is NOT reliable.\n";
    } else if (d.dist[dest] != b.dist[dest]) {
        cout << "  The results DIFFER: Dijkstra is wrong when a link has a negative cost.\n";
    } else {
        cout << "  Both algorithms agree.\n";
    }
}

#endif
