
// ---------- Structs ----------


struct Edge {
    int to;        // router number this link leads to
    int weight;    // cost of the link
    bool active;   // false = link has failed
    Edge* next;    // next edge in the same router's list
};

struct Router {
    string name;
    Edge* head;    // first edge of this router's list (nullptr = no links)
    bool exists;   // false = empty slot or removed router
};

struct Graph {
    Router routers[MAXN];
    int count;     // slots used so far (removed routers still take a slot)
};

// ---------- Basic setup ----------

void initGraph(Graph &g) {
    g.count = 0;
    for (int i = 0; i < MAXN; i++) {
        g.routers[i].name = "";
        g.routers[i].head = nullptr;
        g.routers[i].exists = false;
    }
}

// Delete every edge of every router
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

// ---------- Router lookup ----------

// Is id a valid router that has not been removed?
bool isRouter(const Graph &g, int id) {
    return id >= 0 && id < g.count && g.routers[id].exists;
}

string getName(const Graph &g, int id) {
    if (!isRouter(g, id)) {
        return "?";
    }
    return g.routers[id].name;
}

// Returns the router's number, or -1 if not found
int findRouter(const Graph &g, const string &name) {
    for (int i = 0; i < g.count; i++) {
        if (g.routers[i].exists && g.routers[i].name == name) {
            return i;
        }
    }
    return -1;
}

// Returns the new router's number, or -1 if duplicate or full
int addRouter(Graph &g, const string &name) {
    if (g.count >= MAXN) {
        return -1;                      // no space left
    }
    if (findRouter(g, name) != -1) {
        return -1;                      // name already used
    }
    int id = g.count;
    g.routers[id].name = name;
    g.routers[id].head = nullptr;
    g.routers[id].exists = true;
    g.count++;
    return id;
}

// ---------- Links ----------

// Helper: add ONE edge a -> b at the front of a's list
void insertEdge(Graph &g, int a, int b, int w) {
    Edge* e = new Edge;
    e->to = b;
    e->weight = w;
    e->active = true;
    e->next = g.routers[a].head;
    g.routers[a].head = e;
}

// directed = true  -> only a -> b
// directed = false -> a -> b and b -> a
// Returns false if the routers are invalid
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

// Helper: delete every edge a -> b. Returns true if something was deleted.
bool deleteEdge(Graph &g, int a, int b) {
    bool removed = false;
    Edge* cur = g.routers[a].head;
    Edge* prev = nullptr;

    while (cur != nullptr) {
        if (cur->to == b) {
            Edge* dead = cur;
            if (prev == nullptr) {
                g.routers[a].head = cur->next;   // removing the first edge
            } else {
                prev->next = cur->next;          // skip over the dead edge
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

// Delete the link in both directions
bool removeLink(Graph &g, int a, int b) {
    if (!isRouter(g, a) || !isRouter(g, b)) {
        return false;
    }
    bool r1 = deleteEdge(g, a, b);
    bool r2 = deleteEdge(g, b, a);
    return r1 || r2;
}

// Fail (active = false) or restore (active = true) the link in both directions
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

// Delete the router and every link that points to it.
// The slot stays used (count is not reduced) so other router numbers do not change.
bool removeRouter(Graph &g, int id) {
    if (!isRouter(g, id)) {
        return false;
    }

    // 1. delete the router's own edges
    Edge* cur = g.routers[id].head;
    while (cur != nullptr) {
        Edge* nextEdge = cur->next;
        delete cur;
        cur = nextEdge;
    }
    g.routers[id].head = nullptr;

    // 2. delete edges from other routers that lead to it
    for (int i = 0; i < g.count; i++) {
        if (i != id && g.routers[i].exists) {
            deleteEdge(g, i, id);
        }
    }

    // 3. mark it as removed
    g.routers[id].exists = false;
    g.routers[id].name = "";
    return true;
}

// ---------- Display ----------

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
