#include "graph.h"

struct Node {
    string name;
    int g;
    int f;

    bool operator>(const Node& other) const {
        return f > other.f;
    }
};

void aStarSearch(Graph& g, const string& start, const string& goal) {
    priority_queue<Node, vector<Node>, greater<Node>> openSet;
    map<string, string> cameFrom;
    map<string, int> gScore;

    for (auto& pair : g.adj) {
        gScore[pair.first] = numeric_limits<int>::max();
    }

    gScore[start] = 0;
    openSet.push({ start, 0, g.getHeuristic(start) });

    while (!openSet.empty()) {
        Node current = openSet.top();
        openSet.pop();

        if (current.name == goal) {
            vector<string> path;
            string node = goal;
            while (node != start) {
                path.push_back(node);
                node = cameFrom[node];
            }
            path.push_back(start);
            reverse(path.begin(), path.end());

            cout << "\nA* Path: ";
            for (auto& n : path) cout << n << " ";
            cout << "\nTotal Cost: " << gScore[goal] << endl;
            return;
        }

        for (auto& neighbor : g.getNeighbors(current.name)) {
            int tentative_gScore = gScore[current.name] + g.getCost(current.name, neighbor);
            if (tentative_gScore < gScore[neighbor]) {
                cameFrom[neighbor] = current.name;
                gScore[neighbor] = tentative_gScore;
                int fScore = tentative_gScore + g.getHeuristic(neighbor);
                openSet.push({ neighbor, tentative_gScore, fScore });
            }
        }
    }

    cout << "No path found from " << start << " to " << goal << endl;
}