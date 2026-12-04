#ifndef LOCATION_H
#define LOCATION_H
#include <string>
class Road;
class Location{
    private:
    int ID;
    string name;
    //Next location in graph's linked list
    // First road connected to this location
    Road*roadHead;  
    public:
    Location*next; 
    Location(int id , string&NAME);
    int getID()const;
    string getName()const;
    public:
    Location(int id , string name);
};
#endif