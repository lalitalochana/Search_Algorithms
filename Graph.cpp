#include "graph.h"

Graph createGraph() {

    Graph g;

    // Add edges and cost
    g.addEdge("S", "A", 3);
    g.addEdge("S", "B", 5);
    g.addEdge("A", "B", 4);
    g.addEdge("A", "D", 3);
    g.addEdge("B", "C", 4);
    g.addEdge("C", "E", 6);
    g.addEdge("D", "G", 5);

    // Heuristic values 
    g.setHeuristic("S", 10);
    g.setHeuristic("A", 8);
    g.setHeuristic("B", 7);
    g.setHeuristic("C", 9);
    g.setHeuristic("E", 12);
    g.setHeuristic("D", 5);
    g.setHeuristic("G", 0);

    return g;
}

void Graph::addEdge(const string& u, const string& v, int cost) {
    adj[u].push_back(v);
    edgeCost[{u, v}] = cost;
    adj[v].push_back(u);
    edgeCost[{v, u}] = cost;
}

void Graph::setHeuristic(const string& node, int value)
{
    heuristic[node] = value;
}

int Graph::getHeuristic(const string& node) const
{
    auto it = heuristic.find(node);
    if (it != heuristic.end()) {
        return it->second;
    }
    return numeric_limits<int>::max();
}

vector<string> Graph::getNeighbors(const string& node) const {
    auto it = adj.find(node);
    if (it != adj.end()) {
        return it->second;
    }
    return {};
}

int Graph::getCost(const string& u, const string& v) const {
    auto it = edgeCost.find({ u, v });
    if (it != edgeCost.end()) {
        return it->second;
    }
    return 1;
}