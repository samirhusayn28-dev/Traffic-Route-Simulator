#include "graph.h"
#include "road.h"
#include <iostream>
Graph::Graph(){
    totalLocation = 0;
    head = nullptr;
}
void Graph::addLocation(int id , std::string&name){
    // Handles if other location already exists
    if (FindLocation(id)!=nullptr){
        std::cout << "Location ID already exists"<<std::endl;
        return;
    }
    Location*newLocation = new Location(id,name);
    if (head==nullptr){
        head = newLocation;
    }
    else{
        Location*temp = head;
        while (temp->next!=nullptr){
            temp = temp->next;
        }
        temp->next = newLocation;
    }
    totalLocation++;
}
void Graph::displayGraph(){
    if (head==nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
    }
    Location*temp = head;
    while (temp!=nullptr){
        std::cout << temp->getID() <<": "<<temp->getName()<<std::endl;
        temp = temp->next;
    }
}
Location*Graph::FindLocation(int id){
    Location*temp = head;
    while (temp!=nullptr){
        if (temp->getID() == id){
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}
void Graph::RemoveLocation(int id , std::string name){
    if (head==nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
    }
    Location*prev = nullptr;
    Location*temp = head;
    while (temp!=nullptr){
        if (temp->getID()==id){   
        //if first node is the one we want to delete then move head next
        Location*current = head;
        while (current!=nullptr){
            if (current!=temp){
                Road*tempRoad = current->roadHead;
                Road*prevRoad = nullptr;
                while (tempRoad!=nullptr){
                    Road*nextRoad = tempRoad->next;
                    if (tempRoad->getDestinsationId()==id){
                        if (prevRoad==nullptr){
                            current->roadHead = tempRoad->next;
                        }
                        else {
                            prevRoad->next = tempRoad->next;
                        }
                        delete tempRoad;
                        tempRoad = nextRoad;
                    }
                    else{
                        prevRoad = tempRoad;
                        tempRoad = tempRoad->next;
                    }
                }
            }
            current = current->next;
        }
        if (temp==head){
            head = temp->next;
        }
        else{
            prev->next = temp->next;
        }
        Road*roadtemp = temp->roadHead;
        while (roadtemp!=nullptr){
            Road*nextroad = roadtemp->next;
            delete roadtemp;
            roadtemp = nextroad;
        }
        delete temp;
        totalLocation--;
        std::cout << "Location removed successfully"<<std::endl;
        return;
    }
    prev = temp;
    temp = temp->next;
    }
    std::cout << "Location not found"<< std::endl;
}
void Graph::addRoad(int sourceID , int destinationID , double distance,
    int Limit , bool isbiDirectional){
        if (distance <=0){
            std::cout << "Distance can never be zero or negative"<<std::endl;
            return;
        }
        if (Limit <=0){
            std::cout << "Speed limit can never be zero or negative"<<std::endl;
            return;
        }
        if (head == nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
        }
        Location*source = FindLocation(sourceID);
        Location*destination = FindLocation(destinationID);
        if (source==nullptr){
            std::cout << "Invalid. Source location not found"<<std::endl;
            return;
        }
        else if (destination==nullptr){
            std::cout << "Invalid. Destination location not found"<<std::endl;
            return;
        }
        if (source->getID()==destination->getID()){
            std::cout << "Invalid. A location can't connect to itself"<<std::endl;
            return;
        }
        Road*temp = source->roadHead;
        while (temp!=nullptr){
            if (temp->getDestinsationId()==destinationID){
                std::cout << "Road already exist"<< std::endl;
                return;
            }
            temp = temp->next;
        }
        if (isbiDirectional){
        Road*tempb = destination->roadHead;
        while (tempb!=nullptr){
            if (tempb->getDestinsationId()==sourceID){
                std::cout << "Reverse road already exists. Cannot create duplicate connection." << std::endl;
                return;
            }
            tempb=tempb->next;
        }        
    }
        Road*roadA = new Road (destinationID , distance , Limit , isbiDirectional);
        if (source->roadHead == nullptr){
            source->roadHead = roadA;
        }
        else{
            Road*temp = source->roadHead;
            while (temp->next!=nullptr){
                temp = temp->next;
            }
            temp->next = roadA;
        }
        if (isbiDirectional){
            Road*roadB = new Road(sourceID, distance , Limit , true);
            if (destination->roadHead == nullptr){
                destination->roadHead = roadB;
            }
            else{
                Road*temp = destination->roadHead;
                while (temp->next!=nullptr)
                {
                    temp = temp->next;
                }
                temp->next = roadB;
            }
        }
    }
    int Road::getDestinsationId(){
        return destinationID;
    }
    bool Road::getbiDirectional(){
        return isBidirectional;
    }
    void Graph::RemoveRoad(int sourceID , int DestinationID){
        if (head == nullptr){
            std::cout << "Graph is empty. No location available"<<std::endl;
            return;
        }
        Location*source = FindLocation(sourceID);
        Location*destination = FindLocation(DestinationID);
        if (source==nullptr){
            std::cout << "Invalid. Source location not found"<<std::endl;
            return;
        }
        else if (destination==nullptr){
            std::cout << "Invalid. Destination location not found"<<std::endl;
            return;
        }
        Road*temp = source->roadHead;
        Road*prev = nullptr;
        while (temp!=nullptr && temp->getDestinsationId()!=DestinationID){
            prev = temp;
            temp=temp->next;
        }
        if (temp==nullptr){
            std::cout << "road does not exist"<<std::endl;
            return;
        }
        bool twoWay = temp->getbiDirectional();
        if (prev == nullptr){
            source->roadHead = temp->next;
        }
        else{
            prev->next = temp->next;
        }
        delete temp;
        if (twoWay){
            temp = destination->roadHead;
            prev = nullptr;
            while (temp!=nullptr&&temp->getDestinsationId()!=sourceID){
                prev = temp;
                temp = temp->next;
            }

            if (temp!=nullptr){
                if (prev == nullptr){
                    destination->roadHead = temp->next;
                }
                else{
                    prev->next = temp->next;
                }
                delete temp;
            }
        }
    }
void Road::setOpen(bool open){
    isOpen = open;
}
void Graph::closeRoad(int sourceID , int destinationID){
    if (head == nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
    }
    Location*source = FindLocation(sourceID);
    Location*destination = FindLocation(destinationID);
    if (source == nullptr){
        std::cout << "Invalid. source location does not exist"<< std::endl;
        return;
    }
    if (destination==nullptr){
        std::cout << "Invalid. destination location does not exist"<< std::endl;
        return;
    }
    Road*temp = source->roadHead;
    while (temp!=nullptr&&temp->getDestinsationId()!=destinationID){
        temp = temp->next;
    }
    if (temp==nullptr){
        std::cout << "Road does not exist"<<std::endl;
        return;
    }
    else{
        temp->setOpen(false);
    }
    if (temp->getbiDirectional()){
        Road*otherside = destination->roadHead;
        while (otherside!=nullptr){
            if (otherside->getDestinsationId()==sourceID){
                otherside->setOpen(false);
            }
            otherside = otherside->next;
        }
    }
}
void Graph::OpenRoad(int sourceID , int destinationID){
    if (head == nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
    }
    Location*source = FindLocation(sourceID);
    Location*destination = FindLocation(destinationID);
    if (source == nullptr){
        std::cout << "Invalid. source location does not exist"<< std::endl;
        return;
    }
    if (destination==nullptr){
        std::cout << "Invalid. destination location does not exist"<< std::endl;
        return;
    }
    Road*temp = source->roadHead;
    while (temp!=nullptr&&temp->getDestinsationId()!=destinationID){
        temp = temp->next;
        }
        if (temp==nullptr){
            std::cout << "road does not exist"<<std::endl;
            return;
        }
        temp->setOpen(true);
        if (temp->getbiDirectional()){
            Road*otherside = destination->roadHead;
            while (otherside!=nullptr){
                if (otherside->getDestinsationId()==sourceID){
                    otherside->setOpen(true);
                    break;
                }
                otherside=otherside->next;
                }
            }
        }
void Road::setDistance(double DISTANCE){
    distance = DISTANCE;
    return;
}
void Graph::updateDistance(int sourceId , int DestinationID , double newDistance){
    if (head==nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
    }
    Location*source = FindLocation(sourceId);
    Location*destination = FindLocation(DestinationID);
    if (source==nullptr){
        std::cout << "Source does not exist"<<std::endl;
        return;
    }
    else if (destination==nullptr){
        std::cout << "Destination does not exist"<<std::endl;
        return;
    }
    Road*temp = source->roadHead;
    while (temp!=nullptr&&temp->getDestinsationId()!=DestinationID){
        temp = temp->next;
    }
    if (temp==nullptr){
        std::cout << "Report: Road not found"<< std::endl;
        return;
    }
    if (newDistance<=0){
    std::cout << "Invalid. Distance can never be zero or negative"<<std::endl;
    return;
    }
    temp->setDistance(newDistance);
    if (temp->getbiDirectional()){
    Road*srctemp = destination->roadHead;
    while (srctemp!=nullptr&&srctemp->getDestinsationId()!=sourceId){
        srctemp = srctemp->next;
    }
    if (srctemp==nullptr){
        std::cout << "Warning:Reverse road not found"<< std::endl;
        return;
    }
    else{
        srctemp->setDistance(newDistance);
    }
    }
}
void Road::setLimit(int Limit){
    this->speedLimit = Limit;
}
    void Graph::updateSpeedLimit(int sourceId , int destinationID , int Limit){
        if (head == nullptr){
            std::cout << "Graph is empty.No location available"<<std::endl;
            return;
        }
        if (Limit<=0){
            std::cout << "Warning: Speed Limit can never be zero or negative"<<std::endl;
            return;
        }
        Location*source = FindLocation(sourceId);
        Location*destination = FindLocation(destinationID);

        if (source==nullptr){
            std::cout << "Report: No source location available"<<std::endl;
            return;
        }
        if (destination==nullptr){
            std::cout << "Report: No destination location available"<<std::endl;
            return;
        }
        Road*temproad = source->roadHead;
        while (temproad!=nullptr&&temproad->getDestinsationId()!=destinationID){
            temproad=temproad->next;
        }
        if (temproad==nullptr)
        {
            std::cout << "Warning: Reverse road not found" << std::endl;
            return;
        }
        else{
            temproad->setLimit(Limit);
        }
        if (temproad->getbiDirectional()){
            Road*tempb = destination->roadHead;
            while (tempb!=nullptr&&tempb->getDestinsationId()!=sourceId){
                tempb = tempb->next;
            }
            if (tempb==nullptr){
                std::cout << "Report: No source road available"<<std::endl;
                return;
            }
            else{
                tempb->setLimit(Limit);
            }
        }
    }

Graph::~Graph(){
    Location*temp = head;
    while (temp!=nullptr){
        Location*nextLocation = temp->next;
        Road*roadtemp = temp->roadHead;
        while (roadtemp!=nullptr){
            Road*nextRoad = roadtemp->next;
            delete roadtemp;
            roadtemp = nextRoad;
        }
        delete temp;
        temp = nextLocation;
    }
    head = nullptr;
    totalLocation = 0;
}