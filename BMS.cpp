#include "graph.h"

void britishMuseumSearch(Graph& g, const string& start, const string& goal) {
    queue<vector<string>> q;
    bool found = false;

    q.push({ start });

    cout << "British Museum Search Path: \n";

    while (!q.empty()) {
        vector<string> path = q.front();
        q.pop();

        string current = path.back();

        if (current == goal) {
            for (auto& node : path) {
                cout << node << " ";
            }
            cout << endl;
            found = true;
            continue;
        }

        for (auto& neighbor : g.getNeighbors(current)) {

            if (find(path.begin(), path.end(), neighbor) == path.end()) {
                vector<string> newPath = path;
                newPath.push_back(neighbor);
                q.push(newPath);
            }
        }
    }

    if (!found) {
        cout << "No path found from " << start << " to " << goal << endl;
    }
}