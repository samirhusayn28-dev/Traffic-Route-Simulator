#include <iostream>
using namespace std;
#include <string>
#include "Location.h"
Location::Location(int id , string Name){
    ID = id;
    name = Name;
    roadHead = nullptr;
    next = nullptr;
}

string Location::getName() const {
    return name;
}
int Location::getID()const{
    return ID;
}
