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
bool Graph::addRoad(int sourceID , int destinationID , double distance,
    int Limit , bool isbiDirectional){
        if (distance <=0){
            std::cout << "Distance can never be zero or negative"<<std::endl;
            return false;
        }
        if (Limit <=0){
            std::cout << "Speed limit can never be zero or negative"<<std::endl;
            return false;
        }
        if (head == nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return false;
        }
        Location*source = FindLocation(sourceID);
        Location*destination = FindLocation(destinationID);
        if (source==nullptr){
            std::cout << "Invalid. Source location not found"<<std::endl;
            return false;
        }
        else if (destination==nullptr){
            std::cout << "Invalid. Destination location not found"<<std::endl;
            return false;
        }
        if (source->getID()==destination->getID()){
            std::cout << "Invalid. A location can't connect to itself"<<std::endl;
            return false;
        }
        Road*temp = source->roadHead;
        while (temp!=nullptr){
            if (temp->getDestinsationId()==destinationID){
                std::cout << "Road already exists"<<std::endl;
                return false;
            }
            temp = temp->next;
        }
        if (isbiDirectional){
        Road*tempb = destination->roadHead;
        while (tempb!=nullptr){
            if (tempb->getDestinsationId()==sourceID){
                std::cout << "Reverse road already exists. Cannot create duplicate connection." << std::endl;
                return false;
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
        return true;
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

void Graph::updateDistance(int sourceId, int DestinationID, double newDistance) {
    if (head == nullptr) {
        std::cout << "Graph is empty. No location available" << std::endl;
        return;
    }
    if (newDistance <= 0) {
        std::cout << "Invalid. Distance can never be zero or negative" << std::endl;
        return;
    }
    Location* source = FindLocation(sourceId);
    Location* destination = FindLocation(DestinationID);
    if (source == nullptr) {
        std::cout << "Source does not exist" << std::endl;
        return;
    }
    else if (destination == nullptr) {
        std::cout << "Destination does not exist" << std::endl;
        return;
    }
    // Step 1: Find forward road
    Road* temp = source->roadHead;
    while (temp != nullptr &&
           temp->getDestinsationId() != DestinationID) {
        temp = temp->next;
    }
    if (temp == nullptr) {
        std::cout << "Report: Road not found" << std::endl;
        return;
    }
    // Step 2: Find reverse road if bidirectional
    Road* srctemp = nullptr;
    if (temp->getbiDirectional()) {
        srctemp = destination->roadHead;
        while (srctemp != nullptr &&
               srctemp->getDestinsationId() != sourceId) {
            srctemp = srctemp->next;
        }
        if (srctemp == nullptr) {
            std::cout << "Warning: Reverse road not found" << std::endl;
            return;
        }
    }
    // Step 3: Update forward road
    temp->setDistance(newDistance);
    // Step 4: Update reverse road
    if (srctemp != nullptr) {
        srctemp->setDistance(newDistance);
    }
    std::cout << "Road distance updated successfully" << std::endl;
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
    void Road::setroadStatus(bool isopen){
        this->isOpen = isopen;
    }
    void Graph::UpdateRoadstatus(int sourceID , int destinationID , bool isopen){
        if (head==nullptr){
            std::cout << "Report: No Graph exists. No location available"<<std::endl;
            return;
        }
        Location*source = FindLocation(sourceID);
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
            temproad = temproad->next;
        }
        if (temproad==nullptr){
            std::cout << "Report: No destination road available"<<std::endl;
            return;
        }
        else{
            temproad->setLimit(isopen);
        }
        if (temproad->getbiDirectional()){
            Road*tempB = destination->roadHead;
            while (tempB!=nullptr&&tempB->getDestinsationId()!=sourceID){
                tempB = tempB->next;
            }
            if (tempB==nullptr){
                std::cout << "Warning: No reverse road available"<<std::endl;
                return;
            }
            else{
                tempB->setLimit(isopen);
            }
        }
    }
    int Road::getSpeedLimit(){
        return this->speedLimit;
    }
    double Road::getDIstance(){
        return distance;
    }
    void Graph::displayGraph(){
        if (head==nullptr){
            std::cout << "Report: No graph exists. No location available"<<std::endl;
            return;
        }
        Location*temp = head;
        while (temp!=nullptr){
            std::cout <<"\nLocation ID: "<<temp->getID()<<std::endl;
            Road*temproad = temp->roadHead;
            if (temproad==nullptr){
                std::cout << "Report: No road available"<<std::endl;
                return;
            }
            while (temproad!=nullptr){
                std::cout << "   -> Destination ID: "<<temproad->getDestinsationId()<<std::endl;
                std::cout << "   ->Distance: "<<temproad->getDIstance()<<std::endl;
                std::cout << "    ->Speed limit: "<<temproad->getSpeedLimit()<<std::endl;
                std::cout << "    ->Road status: "<<(temproad->getroadStatus()? "Open" : "Closed") << std::endl;
                std::cout << "    ->Road type: "<<(temproad->getroadStatus()? "Two-way" : "One-way")<<std::endl;
                temproad=temproad->next;
            }
            temp = temp->next;
        }
    }
    void Graph::SearchRoad(int sourceID, int destinationID) {
    // 1. Check whether graph exists
    if (head == nullptr) {
        std::cout << "Report: Graph is empty. No location exists" << std::endl;
        return;
    }
    // 2. Find source location
    Location* source = FindLocation(sourceID);
    if (source == nullptr) {
        std::cout << "Report: No source location available" << std::endl;
        return;
    }
    // 3. Find destination location
    Location* destination = FindLocation(destinationID);
    if (destination == nullptr) {
        std::cout << "Report: No destination location available" << std::endl;
        return;
    }
    // 4. Search for direct road in source adjacency list
    Road* road = source->roadHead;
    while (road != nullptr && road->getDestinsationId() != destinationID) {
        road = road->next;
    }
    // 5. Check whether road exists
    if (road == nullptr) {
        std::cout << "Report: No direct road exists between these locations" << std::endl;
        return;
    }
    // 6. Display road information
    std::cout << "\n========== ROAD INFORMATION ==========" << std::endl;
    std::cout << "Source Location: " << source->getName() << std::endl;
    std::cout << "Destination Location: " << destination->getName() << std::endl;
    std::cout << "Distance: " << road->getDIstance() << " km" << std::endl;
    std::cout << "Maximum Allowed Speed: " << road->getSpeedLimit() << " km/h" << std::endl;
    std::cout << "Road Status: "
              << (road->getroadStatus() ? "Open for traffic" : "Closed for traffic")
              << std::endl;
    std::cout << "Road Type: "
              << (road->getbiDirectional() ? "Bidirectional" : "One-way")
              << std::endl;
    std::cout << "======================================" << std::endl;
}
void Graph::CountRoads() {
    if (head == nullptr) {
        std::cout << "Report: Graph is empty. No location available" << std::endl;
        return;
    }
    int totalRoads = 0;
    Location* temp = head;
    while (temp != nullptr) {
        Road* temproad = temp->roadHead;
        while (temproad != nullptr) {
            totalRoads++;
            temproad = temproad->next;
        }
        temp = temp->next;
    }
    std::cout << "Total Road Entries: " << totalRoads << std::endl;
}
void Graph::CountLocations() {
    if (head == nullptr) {
        std::cout << "Report: Graph is empty. No location available" << std::endl;
        return;
    }
    int count = 0;
    Location* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    std::cout << "Total Locations: " << count << std::endl;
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