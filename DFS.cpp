#include "graph.h"

void DFS(Graph& graph, const string& start, const string& goal) {
    map<string, bool> visited;
    map<string, string> parent;
    stack<string> s;

    s.push(start);
    bool goalFound = false;

    while (!s.empty()) {
        string node = s.top();
        s.pop();

        if (!visited[node]) {
            visited[node] = true;

            if (node == goal) {
                goalFound = true;
                vector<string> path;
                string current = goal;
                while (current != start) {
                    path.push_back(current);
                    current = parent[current];
                }
                path.push_back(start);
                reverse(path.begin(), path.end());

                cout << "\nDFS Path: ";
                for (auto& p : path) cout << p << " ";
                cout << endl;
                return;
            }

            auto neighbors = graph.getNeighbors(node);
            for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                if (!visited[*it]) {
                    s.push(*it);
                    parent[*it] = node;
                }
            }
        }
    }

    cout << "Goal node not found.\n";
}
