#ifndef GRAPH_H
#define GRAPH_H
#include <vector>
#include <string>
#include "Location.h"
#include <iostream>
using namespace std;
class Graph{
    private:
    vector<Location>locations;
    public:
    void addLocation(int id , string name);
    void displayGraph();
    void RemoveLocation(int id , string name);
};
#endif