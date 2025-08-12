#include "graph.h"

void BFSWithHistory(Graph& graph, const string& start, const string& goal) {
    map<string, bool> visited;
    queue<pair<string, vector<string>>> q;
    q.push({ start, {start} });

    bool goalFound = false;
    vector<string> goalPath;

    while (!q.empty()) {
        auto current = q.front();
        q.pop();

        string node = current.first;
        vector<string> history = current.second;

        if (!visited[node]) {
            visited[node] = true;

            if (node == goal) {
                goalFound = true;
                cout << "\nBFS_History Path: ";
                for (const auto& p : history) cout << p << " ";
                cout << "\n";
                return;
            }
            for (const auto& neighbor : graph.getNeighbors(node)) {
                if (!visited[neighbor]) {
                    vector<string> newHistory = history;
                    newHistory.push_back(neighbor);
                    q.push({ neighbor, newHistory });
                }
            }
        }
    }

    cout << "Goal node not found.\n";

}
