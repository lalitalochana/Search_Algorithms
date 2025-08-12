#include "graph.h"

Graph createGraph();


void britishMuseumSearch(Graph& g, const string& start, const string& goal);
void DFS(Graph& graph, const string& start, const string& goal);
void BFS(Graph& graph, const string& start, const string& goal);
void BFS_DFS(Graph& graph, const string& start, const string& goal);
void DFSWithHistory(Graph& graph, const string& start, const string& goal);
void BFSWithHistory(Graph& graph, const string& start, const string& goal);
void hillClimbing(Graph& g, const string& start, const string& goal);
void beamSearch(const Graph& g, const string& start, const string& goal, int beamWidth);
void hillClimbingWithHistory(Graph& g, const string& start, const string& goal);
void beamSearchWithHistory(const Graph& g, const string& start, const string& goal, int beamWidth);
void oracleSearch(const Graph& g, const string& start, const string& goal);
void branchAndBound(const Graph& g, const string& start, const string& goal);
void branchAndBoundWithHeuristic(Graph& g, const string& start, const string& goal);
void aStarSearch(Graph& g, const string& start, const string& goal);

int main() {
    Graph g = createGraph();
    britishMuseumSearch(g, "S", "G");
    DFS(g, "S", "G");
    BFS(g, "S", "G");
    BFS_DFS(g, "S", "G");
    DFSWithHistory(g, "S", "G");
    BFSWithHistory(g, "S", "G");
    hillClimbing(g, "S", "G");
    beamSearch(g, "S", "G", 2);
    hillClimbingWithHistory(g, "S", "G");
    beamSearchWithHistory(g, "S", "G", 2);
    oracleSearch(g, "S", "G");
    branchAndBound(g, "S", "G");
    branchAndBoundWithHeuristic(g, "S", "G");
    aStarSearch(g, "S", "G");
    return 0;
}
