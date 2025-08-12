#include "graph.h"

void BFS(Graph& graph, const string& start, const string& goal) {
    map<string, bool> visited;
    map<string, string> parent;
    queue<string> q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        string node = q.front();
        q.pop();

        if (node == goal) {
            vector<string> path;
            string current = goal;
            while (!current.empty()) {
                path.push_back(current);
                current = parent[current];
            }
            reverse(path.begin(), path.end());

            cout << "\n" << "BFS Path: ";
            for (auto& n : path) cout << n << " ";
            cout << "\n";
            return;
        }

        for (auto& neighbor : graph.getNeighbors(node)) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = node;
                q.push(neighbor);
            }
        }
    }
    cout << "\nGoal node not found.\n";
}