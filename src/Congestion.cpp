#include "Congestion.h"
#include <iostream>

static double densityOf(const RoadTraffic& r) {
    return r.vehicles * 100.0 / r.capacity;
}

// below 40% LOW, 40% to below 75% MEDIUM, 75% and above HIGH
static const char* levelOf(double density) {
    if (density >= 75) return "HIGH";
    if (density >= 40) return "MEDIUM";
    return "LOW";
}

CongestionManager::CongestionManager() : count(0) {}

int CongestionManager::findRoad(int src, int dest) const {
    for (int i = 0; i < count; i++) {
        if (roads[i].sourceID == src && roads[i].destinationID == dest) return i;
    }
    return -1;
}

bool CongestionManager::setCapacity(int src, int dest, int capacity) {
    if (capacity <= 0) return false;
    int i = findRoad(src, dest);
    if (i != -1) {
        if (capacity < roads[i].vehicles) return false;
        roads[i].capacity = capacity;
        return true;
    }
    if (count == MAX_ROADS) return false;
    roads[count++] = {src, dest, capacity, 0, 0};
    return true;
}

bool CongestionManager::vehicleEntered(int src, int dest) {
    int i = findRoad(src, dest);
    if (i == -1 || roads[i].vehicles == roads[i].capacity) return false;
    roads[i].vehicles++;
    roads[i].totalUsage++;
    return true;
}

bool CongestionManager::vehicleLeft(int src, int dest) {
    int i = findRoad(src, dest);
    if (i == -1 || roads[i].vehicles == 0) return false;
    roads[i].vehicles--;
    return true;
}

double CongestionManager::getDensity(int src, int dest) const {
    int i = findRoad(src, dest);
    return i == -1 ? -1 : densityOf(roads[i]);
}

const char* CongestionManager::getLevel(int src, int dest) const {
    int i = findRoad(src, dest);
    return i == -1 ? "UNKNOWN" : levelOf(densityOf(roads[i]));
}

bool CongestionManager::isCongested(int src, int dest) const {
    return getDensity(src, dest) >= 75;
}

void CongestionManager::printRoad(const RoadTraffic& r) const {
    std::cout << r.sourceID << " -> " << r.destinationID
              << " | vehicles " << r.vehicles << "/" << r.capacity
              << " | density " << densityOf(r) << "%"
              << " | " << levelOf(densityOf(r)) << "\n";
}

void CongestionManager::showAlerts() const {
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (densityOf(roads[i]) >= 75) {
            std::cout << "ALERT: ";
            printRoad(roads[i]);
            found = true;
        }
    }
    if (!found) std::cout << "No congested roads.\n";
}

void CongestionManager::showBusiestRoad() const {
    int best = -1;
    for (int i = 0; i < count; i++) {
        if (roads[i].vehicles > 0 && (best == -1 || roads[i].vehicles > roads[best].vehicles)) best = i;
    }
    if (best == -1) { std::cout << "No vehicles on any road.\n"; return; }
    std::cout << "Busiest road: ";
    printRoad(roads[best]);
}

void CongestionManager::showUsageReport() const {
    if (count == 0) { std::cout << "No roads added.\n"; return; }
    for (int i = 0; i < count; i++) {
        std::cout << roads[i].sourceID << " -> " << roads[i].destinationID
                  << " | total vehicles used: " << roads[i].totalUsage << "\n";
    }
}

// highest density first
void CongestionManager::merge(RoadTraffic arr[], int left, int mid, int right) const {
    RoadTraffic temp[MAX_ROADS];
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (densityOf(arr[i]) >= densityOf(arr[j])) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (int x = 0; x < k; x++) arr[left + x] = temp[x];
}

void CongestionManager::mergeSort(RoadTraffic arr[], int left, int right) const {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

void CongestionManager::showSortedByCongestion() const {
    if (count == 0) { std::cout << "No roads added.\n"; return; }
    RoadTraffic copy[MAX_ROADS];
    for (int i = 0; i < count; i++) copy[i] = roads[i];
    mergeSort(copy, 0, count - 1);
    for (int i = 0; i < count; i++) printRoad(copy[i]);
}