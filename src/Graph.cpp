#include "graph.h"
#include <iostream>
Graph::Graph(){
    totalLocation = 0;
    head = nullptr;
}
void Graph::addLocation(int id , std::string&name){
    Location*newLocation = new Location(id , name);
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
        std::cout << "Graph is empty"<<endl;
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
            std::cout << "Location found! Location's named: "<<temp->getName()<<std::endl;
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}