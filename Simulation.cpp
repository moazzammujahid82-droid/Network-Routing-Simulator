#ifndef SIMULATION_CPP
#define SIMULATION_CPP

#include "Common.cpp"
#include "Graph.cpp"
#include "Dijkstra.cpp"
#include "Packet.cpp"
#include "Log.cpp"

struct Simulation {

    Buffer buffers[MAXN];
    PacketLog packetLog;
    int nextId;
};

void simInit(Simulation &sim) {

    for (int i = 0; i < MAXN; i++) {
        bufferInit(sim.buffers[i]);
    }

    logInit(sim.packetLog);
    sim.nextId = 1;
}

void simFree(Simulation &sim) {
    logFree(sim.packetLog);
}

void sendPacket(const Graph &g, Simulation &sim, int src, int dest, int priority) {

    if (!isRouter(g, src) || !isRouter(g, dest) || priority < 0 || priority > 2) {
        cout << "Invalid packet.\n";
        return;
    }

    Packet p = makePacket(sim.nextId, src, dest, priority);
    sim.nextId++;

    cout << "Packet " << p.id << " [" << PRIORITY_NAME[priority] << "] "
         << getName(g, src) << " -> " << getName(g, dest) << ": ";

    if (src == dest) {
        logAdd(sim.packetLog, p.id, "DELIVERED", "already at " + getName(g, dest));
        cout << "delivered immediately.\n";
        return;
    }

    PathResult r = dijkstra(g, src);

    if (r.dist[dest] >= INF) {
        logAdd(sim.packetLog, p.id, "DROPPED", "no route from " + getName(g, src));
        cout << "dropped (no route).\n";
        return;
    }

    if (!bufferPush(sim.buffers[src], p)) {
        logAdd(sim.packetLog, p.id, "DROPPED", "buffer full at " + getName(g, src));
        cout << "dropped (buffer full at " << getName(g, src) << ").\n";
        return;
    }

    cout << "queued at " << getName(g, src) << ". Planned route: ";
    printRoute(g, r, dest);
    cout << "\n";
}

void simTick(const Graph &g, Simulation &sim) {

    Packet moving[MAXN] = {};     
    bool has[MAXN];
    bool anything = false;

    for (int r = 0; r < g.count; r++) {
        has[r] = false;
        
        if (bufferIsEmpty(sim.buffers[r])) {
            continue;
        }
        
        if (!isRouter(g, r)) {                       
            while (!bufferIsEmpty(sim.buffers[r])) {
                Packet lost = bufferPop(sim.buffers[r]);
                logAdd(sim.packetLog, lost.id, "DROPPED", "router was removed");
                cout << "  Packet " << lost.id << " DROPPED (its router was removed)\n";
                anything = true;
            }
            continue;
        }
        moving[r] = bufferPop(sim.buffers[r]);
        has[r] = true;
    }

    for (int r = 0; r < g.count; r++) {
    
        if (!isRouter(g, r)) {
            continue;
        }
    
        for (int k = 0; k < 3; k++) {
            for (int i = 0; i < sim.buffers[r].q[k].count; i++) {
                Packet &w = queueAt(sim.buffers[r].q[k], i);
                if (!w.delayed) {
                    w.delayed = true;
                    logAdd(sim.packetLog, w.id, "DELAYED",
                           "waiting in the buffer at " + getName(g, r));
                }
            }
        }
    }

    for (int r = 0; r < g.count; r++) {
    
        if (!has[r]) {
            continue;
        }
    
        anything = true;
        Packet p = moving[r];

        if (r == p.dest) {
    
            logAdd(sim.packetLog, p.id, "DELIVERED",
                   "reached " + getName(g, r) + " after " + to_string(p.hops) + " hops");
            cout << "  Packet " << p.id << " DELIVERED at " << getName(g, r) << "\n";
            continue;
        }

        PathResult res = dijkstra(g, r);
    
        if (res.dist[p.dest] >= INF) {
            logAdd(sim.packetLog, p.id, "DROPPED", "no route at " + getName(g, r));
            cout << "  Packet " << p.id << " DROPPED (no route at "
                 << getName(g, r) << ")\n";
            continue;
        }

        int next = p.dest;
    
        while (res.parent[next] != r) {
            next = res.parent[next];
        }

        p.hops++;
    
        if (bufferPush(sim.buffers[next], p)) {
            cout << "  Packet " << p.id << " moved " << getName(g, r)
                 << " -> " << getName(g, next) << "\n";
        } else {
            logAdd(sim.packetLog, p.id, "DROPPED", "buffer full at " + getName(g, next));
            cout << "  Packet " << p.id << " DROPPED (buffer full at "
                 << getName(g, next) << ")\n";
        }
    }

    if (!anything) {
        cout << "  (no packets in the network)\n";
    }
}

int packetsInNetwork(const Graph &g, const Simulation &sim) {
 
    int total = 0;
 
    for (int r = 0; r < g.count; r++) {
        total += bufferTotal(sim.buffers[r]);
    }
    return total;
}

void showBuffers(const Graph &g, const Simulation &sim) {
 
    bool any = false;
 
    for (int r = 0; r < g.count; r++) {
        if (!isRouter(g, r) || bufferIsEmpty(sim.buffers[r])) {
            continue;
        }
        any = true;
        cout << "  " << getName(g, r) << ": high " << sim.buffers[r].q[0].count
             << ", normal " << sim.buffers[r].q[1].count
             << ", low " << sim.buffers[r].q[2].count
             << "   (each queue holds up to " << QCAP << ")\n";
    }
    if (!any) {
        cout << "  (all buffers are empty)\n";
    }
}

#endif
