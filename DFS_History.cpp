#include "graph.h"

void DFSWithHistory(Graph& graph, const string& start, const string& goal) {
    map<string, bool> visited;
    stack<pair<string, vector<string>>> s;

    s.push({ start, {start} });

    bool goalFound = false;

    while (!s.empty()) {
        auto current = s.top();
        s.pop();

        string node = current.first;
        vector<string> history = current.second;

        if (!visited[node]) {
            visited[node] = true;

            if (node == goal) {
                goalFound = true;
                cout << "\n" << "DFS_History Path: ";
                for (const auto& p : history) cout << p << " ";
                cout << "\n";
                return;
            }

            auto neighbors = graph.getNeighbors(node);
            for (auto it = neighbors.rbegin(); it != neighbors.rend(); ++it) {
                if (!visited[*it]) {
                    vector<string> newHistory = history;
                    newHistory.push_back(*it);
                    s.push({ *it, newHistory });
                }
            }
        }
    }

    cout << "Goal node not found.\n";

}