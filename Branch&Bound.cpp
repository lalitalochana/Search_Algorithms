#include "graph.h"

struct PathNode {
    vector<string> path;
    int cost;
};

void branchAndBound(const Graph& g, const string& start, const string& goal) {
    auto cmp = [](const PathNode& a, const PathNode& b) {
        return a.cost > b.cost;
        };

    priority_queue<PathNode, vector<PathNode>, decltype(cmp)> pq(cmp);
    pq.push({ {start}, 0 });

    int bestCost = numeric_limits<int>::max();
    vector<string> bestPath;

    while (!pq.empty()) {
        PathNode current = pq.top();
        pq.pop();

        string lastNode = current.path.back();

        if (lastNode == goal && current.cost < bestCost) {
            bestCost = current.cost;
            bestPath = current.path;
            continue;
        }

        if (current.cost >= bestCost) {
            continue;
        }

        for (const auto& neighbor : g.getNeighbors(lastNode)) {
            if (find(current.path.begin(), current.path.end(), neighbor) != current.path.end())
                continue;

            int edgeCost = g.edgeCost.at({ lastNode, neighbor });
            int newCost = current.cost + edgeCost;

            vector<string> newPath = current.path;
            newPath.push_back(neighbor);
            pq.push({ newPath, newCost });
        }
    }

    if (!bestPath.empty()) {
        cout << "\nBranch and Bound Path: ";
        for (size_t i = 0; i < bestPath.size(); ++i) {
            cout << bestPath[i];
            if (i != bestPath.size() - 1) cout << " ";
        }
        cout << "\nTotal Cost: " << bestCost << endl;
    }
    else {
        cout << "\nNo path found from " << start << " to " << goal << endl;
    }
}
