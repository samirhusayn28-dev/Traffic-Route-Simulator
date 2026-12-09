#include "RoadNetwork.h"
#include <iostream>
RoadNetwork::RoadNetwork():routealgo(&graph) , undomanager(&graph){
}
void RoadNetwork::AddLocation(int id , std::string name){
    graph.addLocation(id , name);
}
void RoadNetwork::AddRoad(int sourceID , int DestinationID ,  double distance , int Limit , bool isBidirectional ){
    UndoRecord record{};
    record.type = ADD_ROAD;
    record.sourceID = sourceID;
    record.destinationID = DestinationID;
    bool success = graph.addRoad(sourceID , DestinationID , distance , Limit , isBidirectional);
    if (success){
        undomanager.push(record);
        std::cout << "Undo record saved."<<std::endl;
    }
}
void RoadNetwork::FindshortestRoute(int sourceID , int destinationID){
    routealgo.Dijkstra(sourceID , destinationID);
}
void RoadNetwork::UndoLastOperation(){
    undomanager.Undo();
}