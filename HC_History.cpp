#include "graph.h"

void hillClimbingWithHistory(Graph& g, const string& start, const string& goal) {
    string current = start;
    set<string> history;
    vector<string> path;
    int totalCost = 0;

    path.push_back(current);
    history.insert(current);

    while (true) {
        if (current == goal) {
            cout << "\nHill Climbing with History Path: ";
            for (const auto& p : path) cout << p << " ";
            cout << "\nTotal cost: " << totalCost << "\n";
            return;
        }

        vector<string> neighbors = g.getNeighbors(current);
        string nextNode = "";
        int bestHeuristic = numeric_limits<int>::max();
        int stepCost = 0;

        for (const auto& n : neighbors) {
            if (history.find(n) == history.end()) {
                int h = g.getHeuristic(n);
                if (h < bestHeuristic) {
                    bestHeuristic = h;
                    nextNode = n;
                    stepCost = g.getCost(current, n);
                }
            }
        }

        if (nextNode.empty()) {
            cout << "No better unvisited neighbor found. Stuck at local maximum or all neighbors visited.\n";
            cout << "Partial path: ";
            for (const auto& p : path) cout << p << " ";
            cout << "\nTotal cost so far: " << totalCost << "\n";
            return;
        }

        totalCost += stepCost;
        current = nextNode;
        path.push_back(current);
        history.insert(current);
    }
}
