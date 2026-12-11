#include "RoadNetwork.h"
#include <iostream>
RoadNetwork::RoadNetwork():routealgo(&graph) , undomanager(&graph){
}
void RoadNetwork::AddLocation(int id , std::string name){
    bool success = graph.addLocation(id , name);
    if (success){
        hash.insert(id);
    }
}
void RoadNetwork::RemoveRoad(int sourceID, int destinationID) {
    RoadInfo info{};
    bool success = graph.RemoveRoad(sourceID, destinationID, info);
    if (success) {
        UndoRecord record{};
        record.type = REMOVE_ROAD;
        record.sourceID = sourceID;
        record.destinationID = destinationID;
        record.oldDistance = info.distance;
        record.oldSpeedlimit = info.SpeedLimit;
        record.oldstatus = info.IsOpen;
        record.isBiDirectional = info.IsBidirectional;
        undomanager.push(record);
        std::cout << "Undo record saved" << std::endl;
    }
}
void RoadNetwork::RemoveLocation(int sourceID){
    bool success = graph.RemoveLocation(sourceID);
    if (success){
        hash.remove(sourceID);
    }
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
void RoadNetwork::DisplayGraph(){
    graph.displayGraph();
}
