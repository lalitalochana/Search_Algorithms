#include "graph.h"

struct State {
    string node;
    vector<string> path;
    int costSoFar;

    bool operator>(const State& other) const {
        return costSoFar > other.costSoFar;
    }
};

void branchAndBoundWithHeuristic(Graph& g, const string& start, const string& goal) {
    priority_queue<State, vector<State>, greater<State>> pq;

    State initial;
    initial.node = start;
    initial.path.push_back(start);
    initial.costSoFar = 0;
    pq.push(initial);

    map<string, int> bestCost;
    bestCost[start] = 0;

    int bestGoalCost = INT_MAX;

    vector<string> bestGoalPath;

    while (!pq.empty()) {
        State current = pq.top();
        pq.pop();

        if (current.costSoFar + g.getHeuristic(current.node) > bestGoalCost)
            continue;

        if (current.node == goal) {
            if (current.costSoFar < bestGoalCost) {
                bestGoalCost = current.costSoFar;
                bestGoalPath = current.path;
            }
            continue;
        }

        vector<string> neighbors = g.getNeighbors(current.node);
        for (const string& neighbor : neighbors) {
            int newCost = current.costSoFar + g.getCost(current.node, neighbor);

            if (bestCost.find(neighbor) == bestCost.end() || newCost < bestCost[neighbor]) {
                bestCost[neighbor] = newCost;

                State next;
                next.node = neighbor;
                next.path = current.path;
                next.path.push_back(neighbor);
                next.costSoFar = newCost;
                pq.push(next);
            }
        }
    }

    if (bestGoalCost != INT_MAX) {
        cout << "\nBranch and Bound with Heuristics Path: ";
        for (size_t i = 0; i < bestGoalPath.size(); i++) {
            cout << bestGoalPath[i];
            if (i < bestGoalPath.size() - 1) cout << " ";
        }
        cout << "\nTotal Cost " << bestGoalCost << endl;
    }
    else {
        cout << "Goal not reachable from " << start << endl;
    }
}
