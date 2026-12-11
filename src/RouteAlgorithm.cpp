#include <iostream>
#include <limits>
#include "RouteAlgorithm.h"
#include <vector>
#include "Queue.h"
#include "Road.h"

RouteAlgorithm::RouteAlgorithm(Graph* g) {
    graph = g;
}
void RouteAlgorithm::Dijkstra(int sourceID, int destinationID) {
    double dist[100];
    int prev[100];
    int path[100];
    int count = 0;
    // Step 1: Initialize arrays
    for (int i = 0; i < 100; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
        prev[i] = -1;
    }
    // Step 2: Initialize source
    if (sourceID < 0 || sourceID >= 100 || destinationID < 0 || destinationID >=100){
        std::cout << "Invalid. The ID location is out of boundary"<<std::endl;
        return;
    }
    if (graph->FindLocation(sourceID)== nullptr || graph->FindLocation(destinationID)==nullptr){
        std::cout << "Location not found"<<std::endl;
        return;
    }
    dist[sourceID] = 0;
    MinHeap pq;
    Node start;
    start.vertex = sourceID;
    start.distance = 0;
    pq.insert(start);
    // Step 3: Process locations
    while (!pq.IsEmpty()) {
        Node current = pq.extractHeap();
        // Skip outdated entries
        if (current.distance > dist[current.vertex]) {
            continue;
        }
        // Find current location
        Location* currentLocation =
            graph->FindLocation(current.vertex);
        if (currentLocation == nullptr) {
            continue;
        }
        // Step 4: Traverse neighboring roads
        Road* road = currentLocation->roadHead;
        while (road != nullptr) {
            // Ignore closed roads
            if (!road->getroadStatus()) {
                road = road->next;
                continue;
            }
            int neighbor = road->getDestinsationId();
            if (neighbor <0 || neighbor >=100){
                road = road->next;
                continue;
            }
            double newDistance =
                current.distance + road->getDIstance();
            // Step 5: Edge relaxation
            if (newDistance < dist[neighbor]) { //dist[0] was infinity
                dist[neighbor] = newDistance; // infinity is now updated to new shortest distance
                // Store previous location
                prev[neighbor] = current.vertex;
                // Insert improved distance into MinHeap
                Node next;
                next.vertex = neighbor;
                next.distance = newDistance;
                pq.insert(next);
            }
            road = road->next;
        }
    }
    // Step 6: Check destination
    if (dist[destinationID] ==
        std::numeric_limits<double>::infinity()) {
        std::cout << "No route available." << std::endl;
        return;
    }
    // Step 7: Display shortest distance
    std::cout << "Shortest distance: "
              << dist[destinationID] << " km" << std::endl;
    // Step 8: Reconstruct path
    int current = destinationID;
    while (current != -1 && count < 100) {
        path[count] = current;
        count++;
        current = prev[current];
    }

    std::cout << "Shortest path: ";
    for (int i = count - 1; i >= 0; i--) {
        std::cout << path[i];
        if (i > 0) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}
void RouteAlgorithm::BFS(int sourceID){
    //create vector array 100 of false 
    std::vector<bool>vis(100 , false);
    Queue Q;
    Location*source = graph->FindLocation(sourceID);
    if (source == nullptr){
        std::cout << "Source Location not found"<<std::endl;
        return;
    }
    vis[sourceID] = true;
    if (sourceID<0 || sourceID>=100){
        std::cout << "Invalid source location ID"<<std::endl;
        return;
    }
    Q.Enqueue(sourceID);
    while (!Q.IsEmpty()){
        int currentID = Q.peek();
        Q.Dequeue();
        std::cout<< currentID<<" ";
        Location*current = graph->FindLocation(currentID);
        Road*temp = current->roadHead;
        while (temp!=nullptr){
            int neighbourID = temp->getDestinsationId();
            if (temp->getroadStatus()&&!vis[neighbourID]){
                vis[neighbourID] = true;
                Q.Enqueue(neighbourID);
            }
            temp = temp->next;
        }
    }
    std::cout << std::endl;
}
void RouteAlgorithm::DFS(int sourceID){
    std::vector<bool>vis(100,false);
    Location*source = graph->FindLocation(sourceID);
    if (source == nullptr){
        std::cout << "Source location not found"<<std::endl;
        return;
    }
    if (sourceID < 0 || sourceID >= 100){
        std::cout << "Invalid source location ID"<<std::endl;
        return;
    }
    vis[sourceID] = true;
    DFSHelpher(sourceID , vis);
    std::cout << std::endl;
}
void RouteAlgorithm::DFSHelpher(int currentID , std::vector<bool>&vis){
    std::cout << currentID << " ";
    Location* current = graph->FindLocation(currentID);
    if (current == nullptr){
        return;
    }
    Road* road = current->roadHead;
    while (road != nullptr){
        int neighbourID = road->getDestinsationId();
        if (neighbourID >= 0 && neighbourID < 100 &&
            road->getroadStatus() && !vis[neighbourID]){
            vis[neighbourID] = true;
            DFSHelpher(neighbourID, vis);
        }
        road = road->next;
    }
    
}