#include "CongestionMenu.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// keeps asking until a whole number >= minValue is typed
static int readInt(const char* prompt, int minValue) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minValue &&
            (std::cin.peek() == '\n' || std::cin.peek() == EOF)) {
            return value;
        }
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter a whole number of at least " << minValue << ".\n";
    }
}

static void readRoad(int& src, int& dest) {
    src = readInt("Source location ID: ", 1);
    dest = readInt("Destination location ID: ", 1);
}

void runCongestionMenu(CongestionManager& cm) {
    while (true) {
        std::cout << "\n===== CONGESTION MANAGEMENT =====\n"
                  << "1. Set road capacity (adds road if new)\n"
                  << "2. Vehicle enters a road\n"
                  << "3. Vehicle leaves a road\n"
                  << "4. Check road (density, level, detection)\n"
                  << "5. Congestion alerts\n"
                  << "6. Busiest road\n"
                  << "7. Road usage report\n"
                  << "8. Sort roads by congestion\n"
                  << "0. Exit\n";
        int choice = readInt("Choice: ", 0);
        if (choice == 0) return;

        int src, dest;
        switch (choice) {
        case 1: {
            readRoad(src, dest);
            if (src == dest) { std::cout << "Source and destination cannot be same.\n"; break; }
            int capacity = readInt("Capacity (vehicles): ", 1);
            if (cm.setCapacity(src, dest, capacity)) std::cout << "Capacity saved.\n";
            else std::cout << "Failed: capacity below current vehicles, or road limit reached.\n";
            break;
        }
        case 2:
            readRoad(src, dest);
            if (cm.vehicleEntered(src, dest)) {
                std::cout << "Vehicle added.\n";
                if (cm.isCongested(src, dest)) std::cout << "ALERT: this road is now congested!\n";
            } else std::cout << "Failed: road not found or road is full.\n";
            break;
        case 3:
            readRoad(src, dest);
            if (cm.vehicleLeft(src, dest)) std::cout << "Vehicle removed.\n";
            else std::cout << "Failed: road not found or already empty.\n";
            break;
        case 4:
            readRoad(src, dest);
            if (cm.getDensity(src, dest) < 0) { std::cout << "Road not found.\n"; break; }
            std::cout << "Density: " << cm.getDensity(src, dest) << "%\n"
                      << "Level: " << cm.getLevel(src, dest) << "\n"
                      << "Congested: " << (cm.isCongested(src, dest) ? "Yes" : "No") << "\n";
            break;
        case 5: cm.showAlerts(); break;
        case 6: cm.showBusiestRoad(); break;
        case 7: cm.showUsageReport(); break;
        case 8: cm.showSortedByCongestion(); break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}