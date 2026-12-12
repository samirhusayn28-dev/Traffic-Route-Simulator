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
    void RemoveLocation(int sourceID);
    void RemoveRoad(int sourceID, int destinationID);
    void DisplayGraph();
    bool SearchLocation(int sourceID);
    void UpdateDistance(int sourceID, int destinationID, double distance);
    void UpdateSpeedLimit(int sourceID, int destinationID, int limit);
    void OpenRoad(int sourceID, int destinationID);
    void CloseRoad(int sourceID, int destinationID);
    void DisplayStatistics();
    
};
#endif