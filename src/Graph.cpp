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
        return;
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
    Location*temp = head;
    while (temp!=nullptr){
        cout << temp->getID() <<": "<<temp->getName()<<endl;
    }
}