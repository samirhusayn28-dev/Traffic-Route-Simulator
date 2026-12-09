#ifndef ROADNETWORK_H
#define ROADNETWORK_H
#include "graph.h"
#include "UndoManager.h"
#include "RouteAlgorithm.h"
class RoadNetwork{
    private:
    Graph graph;
    RouteAlgorithm routealgo;
    UndoManager undomanager;
    public:
    RoadNetwork();
    void AddLocation(int id , std::string name);
    void AddRoad(int souceID , int destinationID , 
    double distance , int Limit , bool isBidirectional);
    void FindshortestRoute(int sourceID , int destinationID);
    void UndoLastOperation();
};
#endif