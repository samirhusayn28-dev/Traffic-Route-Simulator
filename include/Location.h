#ifndef LOCATION_H
#define LOCATION_H
#include <string>

class Road;
class Location{
    private:
    int ID;
    std:: string name;
    //Next location in graph's linked list
    // First road connected to this location
    public:
    Road*roadHead;  
    Location*next; 
    int getID()const;
    std:: string getName()const;
    Location(int id , std::string name);
};
#endif