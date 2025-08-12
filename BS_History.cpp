#include "graph.h"

void beamSearchWithHistory(const Graph& g, const string& start, const string& goal, int beamWidth) {
    vector<vector<string>> currentLevel = { {start} };
    set<string> history = { start };

    while (!currentLevel.empty()) {
        vector<vector<string>> nextLevel;

        for (auto& path : currentLevel) {
            string lastNode = path.back();

            if (lastNode == goal) {
                int totalCost = 0;
                for (size_t i = 0; i < path.size() - 1; ++i) {
                    totalCost += g.getCost(path[i], path[i + 1]);
                }

                cout << "\nBeam Search with History Path: ";
                for (const auto& node : path) {
                    cout << node << " ";
                }
                cout << "\nTotal cost: " << totalCost << "\n";
                return;
            }

            for (const string& neighbor : g.getNeighbors(lastNode)) {
                if (history.find(neighbor) == history.end() &&
                    find(path.begin(), path.end(), neighbor) == path.end()) {

                    auto newPath = path;
                    newPath.push_back(neighbor);
                    nextLevel.push_back(newPath);
                    history.insert(neighbor);
                }
            }
        }

        if (nextLevel.empty()) break;

        sort(nextLevel.begin(), nextLevel.end(),
            [&g](const vector<string>& a, const vector<string>& b) {
                return g.getHeuristic(a.back()) < g.getHeuristic(b.back());
            });

        if ((int)nextLevel.size() > beamWidth) {
            nextLevel.resize(beamWidth);
        }

        currentLevel = move(nextLevel);
    }

    cout << "No path found.\n";
}
