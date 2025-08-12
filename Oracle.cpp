#include "graph.h"

void oracleDFS(const Graph& g, const string& current, const string& goal,
    map<string, bool>& visited, vector<string>& path, int currentCost) {

    visited[current] = true;
    path.push_back(current);

    if (current == goal) {

        for (size_t i = 0; i < path.size(); ++i) {
            cout << path[i];
            if (i != path.size() - 1) cout << " ";
        }
        cout << " | Cost: " << currentCost << endl;
    }
    else {
        for (const auto& neighbor : g.getNeighbors(current)) {
            if (!visited[neighbor]) {

                int edgeCost = g.getCost(current, neighbor);
                oracleDFS(g, neighbor, goal, visited, path, currentCost + edgeCost);
            }
        }
    }

    path.pop_back();
    visited[current] = false;
}

void oracleSearch(const Graph& g, const string& start, const string& goal) {
    map<string, bool> visited;
    vector<string> path;
    cout << "\nOracle Search Path:\n";
    oracleDFS(g, start, goal, visited, path, 0);
}

