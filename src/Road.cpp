#include <iostream>
using namespace std;
#include "Road.h"
Road::Road(int DesID , double Distance , int Limit ,bool isBidirection){
    destinationID = DesID;
    distance = Distance;
    speedLimit = Limit;
    this->isBidirectional = isBidirection;
    isOpen = true;
    next = nullptr;
}