#ifndef CONGESTION_H
#define CONGESTION_H

const int MAX_ROADS = 100;

struct RoadTraffic {
    int sourceID;
    int destinationID;
    int capacity;       // max vehicles the road can hold
    int vehicles;       // vehicles on the road now
    int totalUsage;     // vehicles that have entered so far
};

class CongestionManager {
private:
    RoadTraffic roads[MAX_ROADS];
    int count;

    int findRoad(int src, int dest) const;
    void mergeSort(RoadTraffic arr[], int left, int right) const;
    void merge(RoadTraffic arr[], int left, int mid, int right) const;
    void printRoad(const RoadTraffic& r) const;

public:
    CongestionManager();

    bool setCapacity(int src, int dest, int capacity);    // Road Capacity
    bool vehicleEntered(int src, int dest);
    bool vehicleLeft(int src, int dest);

    double getDensity(int src, int dest) const;           // Traffic Density (%)
    const char* getLevel(int src, int dest) const;        // LOW / MEDIUM / HIGH
    bool isCongested(int src, int dest) const;            // Congestion Detection

    void showAlerts() const;                              // Congestion Alerts
    void showBusiestRoad() const;                         // Busiest Road
    void showUsageReport() const;                         // Road Usage Report
    void showSortedByCongestion() const;                  // Merge Sort
};

#endif