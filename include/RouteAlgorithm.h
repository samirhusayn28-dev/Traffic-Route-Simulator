#ifndef ROUTEALGORITHM_H
#define ROUTEALGORITHM_H
#include "graph.h"
#include "Minheap.h"
class RouteAlgorithm{
    private:
    Graph*graph;
    public:
    RouteAlgorithm(Graph*g);
    void Dijkstra(int sourceID , int destinationID);
};
#endif