#ifndef LOCATION_H
#define LOCATION_H
#include <string>
class Location{
    private:
    int ID;
    string name;
    public:
    Location(int id , int NAME){
        ID = id;
        name = NAME;
    }
    int getID()const{
        return ID;
    }
    string getName(){
        return name;
    }
};
#endif