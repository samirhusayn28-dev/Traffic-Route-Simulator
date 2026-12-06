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
        if (temp == head){
            head = temp->next;
        }
        //if node to be deleted is at middle 
        else{
            prev->next = temp->next;
        }
        // deleting the temp does not mean we removed location but we also have to
        //remove road that temp was helding as graph has 2 types linked list one is location
        //other is road so if we have to remove location we have to remove its linked list 
        // road as well
        Road*Roadtemp = temp->roadHead;
        while (Roadtemp!=nullptr){
            Road*nextRoad = Roadtemp->next;
            delete Roadtemp;
            Roadtemp = nextRoad;
        }
        delete temp;
        totalLocation--;
        std::cout << "Loation removed successfully"<<std::endl;
        return;
        }
        prev = temp;
        // After deleting location...the other location might still contains
        //road nodes pointing to id which we want to remove so we traverse through entire 
        //location's road and delete it too
        Location*current = head;
        Road*temproad = current->roadHead;
        Road*prevroad = nullptr;
        while (temproad!=nullptr){
            if (temproad->getDestinsationId()==id){
                if (prevroad==nullptr){
                    current->roadHead = temproad->next;
                }
                else{
                    prevroad->next = temproad->next;
                }
                Road*nextroad = temproad->next;
                delete temproad;
                temproad = nextroad;
            }
        temp = temp->next;
    }
    std::cout << "Location not found"<<std::endl;
}
void Graph::addRoad(int sourceID , int destinationID , double distance,
    int Limit , bool isbiDirectional){
        if (head == nullptr){
        std::cout << "Graph is empty. No location available"<<std::endl;
        return;
        }
        Location*source = FindLocation(sourceID);
        Location*destination = FindLocation(destinationID);
        if (source==nullptr||destination==nullptr){
            std::cout << "Invalid Location ID"<<std::endl;
            return;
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
        if (source==nullptr||destination==nullptr){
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
    if (source == nullptr){
        std::cout << "location does not exist"<< std::endl;
        return;
    }
    Road*temp = source->roadHead;
    while (temp!=nullptr&&temp->getDestinsationId()!=destinationID){
        temp = temp->next;
    }
    if (temp==nullptr){
        std::cout << "Road does not exist"<<std::endl;
    }
    else{
        temp->setOpen(false);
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
    if (newDistance>0){
        temp->setDistance(newDistance);
    }
    else{
        std::cout << "Invalid. Distance can never be 0 or negative" << std::endl;
        return;
    }
}