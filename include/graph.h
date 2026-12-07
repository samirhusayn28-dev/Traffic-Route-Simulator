#ifndef GRAPH_H
#define GRAPH_H

#include "Location.h"
class Graph{
    private:
    int totalLocation;
    public:
    Location*head;
    Graph();
    void addLocation(int id , std::string&name);
    void displayGraph();
    void RemoveLocation(int id , std::string name);
    void addRoad(int sourceID , int destinationID , double distance,
    int Limit , bool isbiDirectional);
    void RemoveRoad(int sourceID , int DestinationID);
    void OpenRoad(int sourceID , int destinationID);
    void closeRoad(int sourceID , int destinationID);
    void updateDistance(int sourceID , int destinationID , double newDistance);
    int getRoad() const;
    Location* FindLocation(int id);
    ~Graph();
};
#endif