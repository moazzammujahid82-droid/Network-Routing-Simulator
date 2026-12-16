#ifndef GRAPH_CPP
#define GRAPH_CPP

#include "Common.cpp"


struct Edge {
    int to;        
    int weight;    
    bool active;   
    Edge* next;   
};

struct Router {
    string name;
    Edge* head;    
    bool exists;   
};

struct Graph {
    Router routers[MAXN];
    int count;    
};

void initGraph(Graph &g) {

    g.count = 0;

    for (int i = 0; i < MAXN; i++) {
        g.routers[i].name = "";
        g.routers[i].head = nullptr;
        g.routers[i].exists = false;
    }
}

void freeGraph(Graph &g) {

    for (int i = 0; i < MAXN; i++) {
        Edge* cur = g.routers[i].head;

        while (cur != nullptr) {
            Edge* nextEdge = cur->next;
            delete cur;
            cur = nextEdge;
        }
        g.routers[i].head = nullptr;
    }
}

bool isRouter(const Graph &g, int id) {
    return id >= 0 && id < g.count && g.routers[id].exists;
}

string getName(const Graph &g, int id) {
    if (!isRouter(g, id)) {
        return "?";
    }
    return g.routers[id].name;
}

int findRouter(const Graph &g, const string &name) {
    for (int i = 0; i < g.count; i++) {
        if (g.routers[i].exists && g.routers[i].name == name) {
            return i;
        }
    }
    return -1;
}

int addRouter(Graph &g, const string &name) {

    if (g.count >= MAXN) {
        return -1;                      
    }

    if (findRouter(g, name) != -1) {
        return -1;                      
    }

    int id = g.count;
    g.routers[id].name = name;
    g.routers[id].head = nullptr;
    g.routers[id].exists = true;
    g.count++;
    return id;
}


void insertEdge(Graph &g, int a, int b, int w) {
    Edge* e = new Edge;
    e->to = b;
    e->weight = w;
    e->active = true;
    e->next = g.routers[a].head;
    g.routers[a].head = e;
}

bool addLink(Graph &g, int a, int b, int w, bool directed) {

    if (!isRouter(g, a) || !isRouter(g, b) || a == b) {
        return false;
    }

    insertEdge(g, a, b, w);

    if (!directed) {
        insertEdge(g, b, a, w);
    }
    return true;
}

bool deleteEdge(Graph &g, int a, int b) {
    bool removed = false;
    Edge* cur = g.routers[a].head;
    Edge* prev = nullptr;

    while (cur != nullptr) {
        if (cur->to == b) {
            Edge* dead = cur;
            if (prev == nullptr) {
                g.routers[a].head = cur->next;   
            } else {
                prev->next = cur->next;         
            }
            cur = cur->next;
            delete dead;
            removed = true;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return removed;
}

bool removeLink(Graph &g, int a, int b) {
    if (!isRouter(g, a) || !isRouter(g, b)) {
        return false;
    }
    bool r1 = deleteEdge(g, a, b);
    bool r2 = deleteEdge(g, b, a);
    return r1 || r2;
}

bool setLinkState(Graph &g, int a, int b, bool active) {
    if (!isRouter(g, a) || !isRouter(g, b)) {
        return false;
    }
    bool found = false;

    for (Edge* e = g.routers[a].head; e != nullptr; e = e->next) {
        if (e->to == b) {
            e->active = active;
            found = true;
        }
    }
    for (Edge* e = g.routers[b].head; e != nullptr; e = e->next) {
        if (e->to == a) {
            e->active = active;
            found = true;
        }
    }
    return found;
}

bool removeRouter(Graph &g, int id) {
    if (!isRouter(g, id)) {
        return false;
    }

    Edge* cur = g.routers[id].head;
    while (cur != nullptr) {
        Edge* nextEdge = cur->next;
        delete cur;
        cur = nextEdge;
    }
    g.routers[id].head = nullptr;

    for (int i = 0; i < g.count; i++) {
        if (i != id && g.routers[i].exists) {
            deleteEdge(g, i, id);
        }
    }

    g.routers[id].exists = false;
    g.routers[id].name = "";
    return true;
}

void printGraph(const Graph &g) {
    cout << "\n--- Network ---\n";
    for (int i = 0; i < g.count; i++) {
        if (!g.routers[i].exists) {
            continue;
        }
        cout << g.routers[i].name << " -> ";
        if (g.routers[i].head == nullptr) {
            cout << "(no links)";
        }
        for (Edge* e = g.routers[i].head; e != nullptr; e = e->next) {
            cout << "[" << getName(g, e->to) << ", cost " << e->weight;
            if (!e->active) {
                cout << ", DOWN";
            }
            cout << "] ";
        }
        cout << "\n";
    }
}

#endif