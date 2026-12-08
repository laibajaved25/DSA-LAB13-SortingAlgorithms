
#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <tuple>
#include <functional>
#include <numeric>
using namespace std;

// Structure to store an edge
struct Edge {
    int u, v, weight;
};

// Disjoint Set Union for Kruskal's Algorithm
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (rank[a] < rank[b])
            swap(a, b);

        parent[b] = a;

        if (rank[a] == rank[b])
            rank[a]++;

        return true;
    }
};

// Prim's Algorithm
pair<int, vector<pair<int, int>>> prim(
    int n, const vector<vector<pair<int, int>>>& adj) {

    vector<bool> visited(n, false);

    priority_queue<
        tuple<int, int, int>,
        vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>
    > pq;

    vector<pair<int, int>> mst;
    int totalCost = 0;

    pq.push({0, 0, -1});

    while (!pq.empty()) {
        auto [weight, u, parent] = pq.top();
        pq.pop();

        if (visited[u])
            continue;

        visited[u] = true;

        if (parent != -1) {
            mst.push_back({parent, u});
            totalCost += weight;
        }

        for (auto [v, w] : adj[u]) {
            if (!visited[v]) {
                pq.push({w, v, u});
            }
        }
    }

    return {totalCost, mst};
}

// Kruskal's Algorithm
pair<int, vector<pair<int, int>>> kruskal(
    int n, vector<Edge> edges) {

    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.weight < b.weight;
         });

    DSU dsu(n);

    vector<pair<int, int>> mst;
    int totalCost = 0;

    for (Edge e : edges) {
        if (dsu.unite(e.u, e.v)) {
            mst.push_back({e.u, e.v});
            totalCost += e.weight;

            if (mst.size() == n - 1)
                break;
        }
    }

    return {totalCost, mst};
}

int main() {
    int n, e;

    cout << "Enter number of vertices and edges: ";
    cin >> n >> e;

    vector<vector<pair<int, int>>> adj(n);
    vector<Edge> edges;

    cout << "Enter edges (u v weight):\n";

    for (int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});

        edges.push_back({u, v, w});
    }

    // Display adjacency list
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < n; i++) {
        cout << i << " -> ";

        for (auto [v, w] : adj[i]) {
            cout << "(" << v << ", " << w << ") ";
        }

        cout << "\n";
    }

    // Run Prim's Algorithm
    auto primResult = prim(n, adj);

    cout << "\nPrim's Algorithm:\n";
    for (auto edge : primResult.second) {
        cout << edge.first << " - " << edge.second << "\n";
    }

    cout << "Total MST Cost: " << primResult.first << "\n";

    // Run Kruskal's Algorithm
    auto kruskalResult = kruskal(n, edges);

    cout << "\nKruskal's Algorithm:\n";
    for (auto edge : kruskalResult.second) {
        cout << edge.first << " - " << edge.second << "\n";
    }

    cout << "Total MST Cost: " << kruskalResult.first << "\n";

    // Compare results
    cout << "\nComparison:\n";

    if (primResult.first == kruskalResult.first)
        cout << "Both MST costs are the same.\n";
    else
        cout << "MST costs are different.\n";

    auto normalize = [](vector<pair<int, int>> mst) {
        for (auto& edge : mst) {
            if (edge.first > edge.second)
                swap(edge.first, edge.second);
        }

        sort(mst.begin(), mst.end());
        return mst;
    };

    if (normalize(primResult.second) ==
        normalize(kruskalResult.second))
        cout << "Both MST edge sets are identical.\n";
    else
        cout << "Both MST edge sets are different.\n";

    return 0;
}

