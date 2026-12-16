#include "Common.cpp"
#include "Graph.cpp"
#include "Heap.cpp"
#include "Dijkstra.cpp"
#include "Packet.cpp"
#include "Log.cpp"
#include "BellmanFord.cpp"
#include "Routing.cpp"
#include "Simulation.cpp"


bool inputEnded = false;    

bool readInt(int &x) {
    if (cin >> x) {
        return true;
    }
    if (cin.eof()) {
        inputEnded = true;
        return false;
    }
    cin.clear();             
    cin.ignore(10000, '\n');
    cout << "Please enter a number.\n";
    return false;
}

int askRouter(const Graph &g, const string &prompt) {
    string name;
    cout << prompt;
    if (!(cin >> name)) {
        inputEnded = true;
        return -1;
    }
    int id = findRouter(g, name);
    if (id == -1) {
        cout << "Router '" << name << "' does not exist.\n";
    }
    return id;
}

bool askTwoRouters(const Graph &g, const string &p1, const string &p2, int &a, int &b) {
    a = askRouter(g, p1);
    if (a == -1) {
        return false;
    }
    b = askRouter(g, p2);
    return b != -1;
}

void loadSampleNetwork(Graph &g) {
    int A = addRouter(g, "A");
    int B = addRouter(g, "B");
    int C = addRouter(g, "C");
    int D = addRouter(g, "D");
    int E = addRouter(g, "E");
    int F = addRouter(g, "F");

    addLink(g, A, B, 7, false);
    addLink(g, A, C, 9, false);
    addLink(g, A, F, 14, false);
    addLink(g, B, C, 10, false);
    addLink(g, B, D, 15, false);
    addLink(g, C, D, 11, false);
    addLink(g, C, F, 2, false);
    addLink(g, D, E, 6, false);
    addLink(g, E, F, 9, false);
}

void showMenu() {
    cout << "\n=========== PACKET ROUTER SIMULATOR ===========\n"
         << "  1. Add router               2. Remove router\n"
         << "  3. Add link                 4. Remove link\n"
         << "  5. Show network\n"
         << "  6. Shortest path (Dijkstra)\n"
         << "  7. Fail a link and reroute\n"
         << "  8. Restore a failed link\n"
         << "  9. Show routing table of a router\n"
         << " 10. Compare Dijkstra and Bellman-Ford\n"
         << " 11. Send a packet\n"
         << " 12. Run simulation steps (move packets)\n"
         << " 13. Show router buffers\n"
         << " 14. Show packet log\n"
         << "  0. Exit\n"
         << "Choice: ";
}

int main() {
    Graph g;
    initGraph(g);
    Simulation sim;
    simInit(sim);

    cout << "Load the sample network (routers A-F)? (y/n): ";
    char answer = 'n';
    cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        loadSampleNetwork(g);
        cout << "Sample network loaded.\n";
    }

    while (!inputEnded) {
        showMenu();
        int choice;
        if (!readInt(choice)) {
            continue;
        }
        if (choice == 0) {
            break;
        }

        int a, b, s, d;

        if (choice == 1) {
            string name;
            cout << "Name of the new router: ";
            if (!(cin >> name)) {
                break;
            }
            if (addRouter(g, name) == -1) {
                cout << "Could not add it (name already used, or network is full).\n";
            } else {
                cout << "Router " << name << " added.\n";
            }
        }
        else if (choice == 2) {
            a = askRouter(g, "Router to remove: ");
            if (a != -1) {
                removeRouter(g, a);
                cout << "Router removed. Packets waiting inside it are dropped at the next step.\n";
            }
        }
        else if (choice == 3) {
            if (askTwoRouters(g, "First router: ", "Second router: ", a, b)) {
                int w, oneWay;
                cout << "Cost of the link: ";
                if (!readInt(w)) continue;
                cout << "One-way link? (1 = yes, 0 = no): ";
                if (!readInt(oneWay)) continue;

                if (!addLink(g, a, b, w, oneWay == 1)) {
                    cout << "Could not add the link (a router cannot link to itself).\n";
                } else {
                    cout << "Link added.\n";
                    if (w < 0 && oneWay != 1) {
                        cout << "Warning: a negative cost on a two-way link is a negative cycle.\n";
                    }
                }
            }
        }
        else if (choice == 4) {
            if (askTwoRouters(g, "First router: ", "Second router: ", a, b)) {
                cout << (removeLink(g, a, b) ? "Link removed.\n" : "There is no such link.\n");
            }
        }
        else if (choice == 5) {
            printGraph(g);
        }
        else if (choice == 6) {
            if (askTwoRouters(g, "Source router: ", "Destination router: ", s, d)) {
                PathResult r = dijkstra(g, s);
                printPath(g, r, d);
            }
        }
        else if (choice == 7) {
            if (askTwoRouters(g, "Link end 1: ", "Link end 2: ", a, b)) {
                if (askTwoRouters(g, "Route source: ", "Route destination: ", s, d)) {
                    failLinkAndReroute(g, a, b, s, d);
                }
            }
        }
        else if (choice == 8) {
            if (askTwoRouters(g, "Link end 1: ", "Link end 2: ", a, b)) {
                cout << (setLinkState(g, a, b, true) ? "Link restored.\n" : "There is no such link.\n");
            }
        }
        else if (choice == 9) {
            s = askRouter(g, "Router: ");
            if (s != -1) {
                PathResult r = dijkstra(g, s);
                showRoutingTable(g, r, s);
            }
        }
        else if (choice == 10) {
            if (askTwoRouters(g, "Source router: ", "Destination router: ", s, d)) {
                compareAlgorithms(g, s, d);
            }
        }
        else if (choice == 11) {
            if (askTwoRouters(g, "Source router: ", "Destination router: ", s, d)) {
                int priority;
                cout << "Priority (0 = high/video call, 1 = normal, 2 = low): ";
                if (!readInt(priority)) continue;
                if (priority < 0 || priority > 2) {
                    cout << "Priority must be 0, 1 or 2.\n";
                } else {
                    sendPacket(g, sim, s, d, priority);
                }
            }
        }
        else if (choice == 12) {
            if (packetsInNetwork(g, sim) == 0) {
                cout << "There are no packets to move. Send some first (option 11).\n";
                continue;
            }
            int steps;
            cout << "How many steps? ";
            if (!readInt(steps)) continue;
            if (steps < 1) {
                cout << "Enter at least 1.\n";
                continue;
            }
            for (int i = 1; i <= steps; i++) {
                if (packetsInNetwork(g, sim) == 0) {
                    cout << "All packets are finished.\n";
                    break;
                }
                cout << "Step " << i << ":\n";
                simTick(g, sim);
            }
            cout << "Packets still in the network: " << packetsInNetwork(g, sim) << "\n";
        }
        else if (choice == 13) {
            cout << "Router buffers:\n";
            showBuffers(g, sim);
        }
        else if (choice == 14) {
            cout << "Packet log:\n";
            logPrint(sim.packetLog);
        }
        else {
            cout << "Invalid choice. Enter a number from 0 to 14.\n";
        }
    }

    freeGraph(g);      
    simFree(sim);
    return 0;
}









// Code runner
/* g++ -std=c++17 -Wall -Wextra -g -o router Main.cpp
./router

*/