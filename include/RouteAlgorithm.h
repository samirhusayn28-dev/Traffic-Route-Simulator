#ifndef ROUTEALGORITHM_H
#define ROUTEALGORITHM_H
#include <vector>
#include "graph.h"
#include "Minheap.h"
class RouteAlgorithm{
    private:
    Graph*graph;
    double RunDijkstra(int sourceID, int destinationID , int avoidSourceID , int avoidDestinationID ,
    bool avoidRoad , bool avoidReverse);
    public:
    RouteAlgorithm(Graph*g);
    void Dijkstra(int sourceID, int destinationID);
    void BFS(int sourceID);
    void DFS(int sourceID);
    void DFSHelpher(int currentID , std::vector<bool>&vis);
    void AlternativeRoute(int sourceID , int DestinationID , int avoidSourceID , int avoidDestinationID);
    void RouteDistance(int SourceID , int DestinationID);
};
#endif