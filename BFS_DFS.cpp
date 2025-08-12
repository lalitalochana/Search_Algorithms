#include "graph.h"

bool DFS(Graph& g, const string& current, const string& goal, int depth, set<string>& visited, vector<string>& path) {
    if (depth < 0) return false;

    visited.insert(current);
    path.push_back(current);

    if (current == goal) return true;

    for (const auto& neighbor : g.getNeighbors(current)) {
        if (!visited.count(neighbor)) {
            if (DFS(g, neighbor, goal, depth - 1, visited, path)) {
                return true;
            }
        }
    }

    path.pop_back();
    visited.erase(current);
    return false;
}

void BFS_DFS(Graph& g, const string& start, const string& goal) {
    int totalNodes = g.adj.size();
    for (int depth = 0; depth < totalNodes; depth++) {
        set<string> visited;
        vector<string> path;

        if (DFS(g, start, goal, depth, visited, path)) {
            cout << "\nBFS_DFS Path: ";
            for (const auto& node : path) cout << node << " ";
            cout << endl;
            return;
        }
    }
    return;
}