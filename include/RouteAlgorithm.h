#ifndef ROUTEALGORITHM_H
#define ROUTEALGORITHM_H
#include <vector>
#include "graph.h"
#include "Minheap.h"
class RouteAlgorithm{
    private:
    Graph*graph;
    public:
    RouteAlgorithm(Graph*g);
    void Dijkstra(int sourceID , int destinationID);
    void BFS(int sourceID);
    void DFS(int sourceID);
    void DFSHelpher(int currentID , std::vector<bool>&vis);
};
#endif