#ifndef ROADNETWORK_H
#define ROADNETWORK_H
#include "graph.h"
#include "UndoManager.h"
#include "RouteAlgorithm.h"
#include "HashTable.h"
class RoadNetwork{
    private:
    Graph graph;
    RouteAlgorithm routealgo;
    UndoManager undomanager;
    HASHTable hash;
    public:
    RoadNetwork();
    void AddLocation(int id , std::string name);
    void AddRoad(int sourceID , int destinationID , 
    double distance , int Limit , bool isBidirectional);
    void FindshortestRoute(int sourceID , int destinationID);
    void UndoLastOperation();
    void RemoveLocation(int sourceId);
    void RemoveRoad(int sourceID , int destinationID);
    void DisplayGraph();
};
#endif