#pragma once
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <stack>
#include <string>
#include <set>
#include <limits>
using namespace std;

class Graph {
public:
    map<string, vector<string>> adj;
    map<pair<string, string>, int> edgeCost;
    map<string, int> heuristic;

    // Add edge to the graph
    void addEdge(const string& u, const string& v, int cost);

    // Add heuristic value for a node
    void setHeuristic(const string& node, int value);

    // Get heuristic value for a node
    int getHeuristic(const string& node) const;

    // Get neighbors of a node
    vector<string> getNeighbors(const string& node) const;

    int getCost(const string& u, const string& v) const;
};

#endif
