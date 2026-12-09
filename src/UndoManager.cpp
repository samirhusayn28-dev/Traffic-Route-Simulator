// Understand complete structure
//1.user selects add road main.cpp / RoadNetwork
//2.UndoManager.push(record)
//3.Graph.addRoad()
//4.UndoManager.undo()
//5.Graph.removeroad() through pop


#include <iostream>
#include "UndoManager.h"
UndoManager::UndoManager(Graph*g){
    top = nullptr;
    graph = g;
}
void UndoManager::push(UndoRecord record){
    UndoNode*newNode = new UndoNode;
    newNode->data = record;
    newNode->next = top;
    top = newNode;
}
void UndoManager::pop(){
    if (top == nullptr){
        std::cout <<"Record is empty"<<std::endl;
        return;
    }
    UndoNode*temp = top;
    top = top->next;
    delete temp;
}
void UndoManager::Undo(){
    if (top==nullptr){
        std::cout << "Record is empty"<<std::endl;
        return;
    }
    UndoRecord record = top->data;
    switch (record.type)
    {
    case ADD_ROAD:
    graph->RemoveRoad(record.sourceID , record.destinationID);
    break;
    case REMOVE_ROAD:
    graph->addRoad(record.sourceID,record.destinationID,record.oldDistance , record.oldSpeedlimit , record.isBiDirectional);
    graph->UpdateRoadstatus(record.sourceID , record.destinationID , record.oldstatus);
    break;
    case UPDATE_SPEEDLIMIT:
    graph->updateSpeedLimit(record.sourceID , record.destinationID , record.oldSpeedlimit);
    break;
    case UPDATE_DISTANCE:
    graph->updateDistance(record.sourceID , record.destinationID , record.oldDistance);
    break;
    case UPDATE_ROADSTATUS:
    graph->UpdateRoadstatus(record.sourceID , record.destinationID , record.oldstatus);
    break;
    default:
        break;
    }
    pop();
}