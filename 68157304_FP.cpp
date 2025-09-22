// ----------------------------------
// Student Number: 68157304
// Full Names: Bafedi Winnie Malete
// COS2611 Final Project 2025
// ----------------------------------

#include <iostream>
#include <map>
#include <vector>
#include <list>
#include <queue>
#include <limits>
#include <algorithm>
using namespace std;

// -----------------------------
// Smart City Route Management System
// -----------------------------

// Graph representation: adjacency list
class Graph {
    map<string, vector<pair<string, int>>> adj; // node -> [(neighbour, weight)]

public:
    // Add route
    void addRoute(string from, string to, int distance) {
        adj[from].push_back({to, distance});
        adj[to].push_back({from, distance});
        // XAI: Adding route both ways since city routes are bidirectional
        cout << "Route added: " << from << " <-> " << to << " (" << distance << " km)\n";
    }

    // Remove route
    void removeRoute(string from, string to) {
        auto &neighborsFrom = adj[from];
        neighborsFrom.erase(remove_if(neighborsFrom.begin(), neighborsFrom.end(),
            [&](pair<string,int> p){ return p.first == to; }), neighborsFrom.end());

        auto &neighborsTo = adj[to];
        neighborsTo.erase(remove_if(neighborsTo.begin(), neighborsTo.end(),
            [&](pair<string,int> p){ return p.first == from; }), neighborsTo.end());

        // XAI: Route removed, traffic cannot use this path any more
        cout << "Route removed: " << from << " <-> " << to << endl;
    }

    // View all routes
    void viewRoutes() {
        cout << "\n--- All Routes in the City ---\n";
        for (auto &node : adj) {
            cout << node.first << " -> ";
            for (auto &edge : node.second) {
                cout << "(" << edge.first << ", " << edge.second << " km) ";
            }
            cout << endl;
        }
        cout << "-------------------------------\n";
    }

    // Shortest path using Dijkstra’s Algorithm
    void shortestPath(string start, string end) {
        map<string, int> dist;
        map<string, string> prev;
        for (auto &node : adj) dist[node.first] = numeric_limits<int>::max();
        dist[start] = 0;

        // Min-priority queue
        priority_queue<pair<int, string>, vector<pair<int, string>>, greater<>> pq;
        pq.push({0, start});

        // XAI: Starting Dijkstra’s algorithm from "start"
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (u == end) break; // stop once we reach destination

            for (auto &edge : adj[u]) {
                string v = edge.first;
                int weight = edge.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push({dist[v], v});
                    // XAI: Updating shortest distance to node v via u
                }
            }
        }

        if (dist[end] == numeric_limits<int>::max()) {
            cout << "No route from " << start << " to " << end << endl;
            return;
        }

        // Reconstruct path
        vector<string> path;
        for (string at = end; at != ""; at = prev[at]) {
            path.push_back(at);
            if (prev.find(at) == prev.end()) break;
        }
        reverse(path.begin(), path.end());

        // XAI: Explain result
        cout << "\n--- Shortest Path ---\n";
        cout << "Chosen path: ";
        for (auto &p : path) cout << p << " ";
        cout << "\nTotal distance: " << dist[end] << " km\n";
        cout << "Reason: Path has the minimum distance using Dijkstra’s algorithm.\n";
        cout << "----------------------\n";
    }

    // Sort routes from one intersection by distance
    void sortRoutes(string from) {
        if (adj.find(from) == adj.end()) {
            cout << "No such intersection.\n";
            return;
        }
        auto routes = adj[from];
        sort(routes.begin(), routes.end(),
             [](auto &a, auto &b) { return a.second < b.second; });

        // XAI: Sorted routes by distance using custom comparator
        cout << "\n--- Routes from " << from << " sorted by distance ---\n";
        for (auto &r : routes) {
            cout << from << " -> " << r.first << " (" << r.second << " km)\n";
        }
        cout << "------------------------------------------------------\n";
    }
};

// -----------------------------
// Menu-driven interface
// -----------------------------
int main() {
    Graph city;
    int choice;
    string from, to;
    int dist;

    do {
        cout << "\nSMART CITY ROUTE MANAGEMENT SYSTEM\n";
        cout << "1. Add a route\n";
        cout << "2. Remove a route\n";
        cout << "3. View all routes\n";
        cout << "4. Find shortest path\n";
        cout << "5. Sort routes by distance\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter start intersection: "; cin >> from;
                cout << "Enter end intersection: "; cin >> to;
                cout << "Enter distance (km): "; cin >> dist;
                city.addRoute(from, to, dist);
                break;
            case 2:
                cout << "Enter start intersection: "; cin >> from;
                cout << "Enter end intersection: "; cin >> to;
                city.removeRoute(from, to);
                break;
            case 3:
                city.viewRoutes();
                break;
            case 4:
                cout << "Enter start intersection: "; cin >> from;
                cout << "Enter end intersection: "; cin >> to;
                city.shortestPath(from, to);
                break;
            case 5:
                cout << "Enter intersection to sort routes from: "; cin >> from;
                city.sortRoutes(from);
                break;
            case 6:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}

/*
-----------------------------
DOCUMENTATION SECTION
-----------------------------
Problem Analysis:
Cities need optimized routes. We use a graph (adjacency list) to represent intersections and routes.

Data Structures & Algorithms Used:
1. Graph (map + vector) – represents city network.
2. Priority Queue – used in Dijkstra’s algorithm.
3. List & STL algorithms – used for route updates and sorting.

XAI Application:
- Comments and outputs explain why each route/decision was chosen.
- Example: "Route X chosen because it is shorter."

Solution Approach:
- Use Dijkstra’s algorithm for shortest path.
- Allow route add/remove/update.
- Provide route sorting for analysis.

*/
