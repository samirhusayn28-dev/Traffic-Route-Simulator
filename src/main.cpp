
#include <iostream>
#include <string>
#include "RoadNetwork.h"

using namespace std;

bool IDBoundary(int id) {
    if (id < 0 || id >= 100) {
        cout << "Invalid ID! Enter an ID between 0 and 99.\n";
        return false;
    }
    return true;
}

int getValidInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input! Enter numbers only.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

double getValidDouble(string message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value) {
            return value;
        }

        cout << "Invalid input! Enter a numeric value.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int getValidID(string message) {
    while (true) {
        int id = getValidInt(message);

        if (IDBoundary(id)) {
            return id;
        }
    }
}

int getValidChoice(string message) {
    int value;

    while (true) {
        value = getValidInt(message);

        if (value == 0 || value == 1) {
            return value;
        }

        cout << "Enter only 0 or 1.\n";
    }
}

int main() {

    RoadNetwork network;
    int choice;

    do {
        cout << "\n========== TRAFFIC ROUTE SIMULATOR ==========\n";

        cout << "1. Add Location\n";
        cout << "2. Remove Location\n";
        cout << "3. Add Road\n";
        cout << "4. Remove Road\n";
        cout << "5. Display Road Network\n";
        cout << "6. Find Shortest Route (Dijkstra)\n";
        cout << "7. Undo Last Operation\n";
        cout << "8. Search Location (HashTable)\n";
        cout << "9. Update Road Distance\n";
        cout << "10. Update Speed Limit\n";
        cout << "11. Close Road\n";
        cout << "12. Open Road\n";
        cout << "13. Display all Information\n";
        cout << "0. Exit\n";

        choice = getValidInt("\nEnter your choice: ");

        switch (choice) {

        case 1: {
            int id = getValidID("Enter Location ID: ");

            string name;
            cout << "Enter Location Name: ";
            cin >> ws;
            getline(cin, name);

            network.AddLocation(id, name);
            break;
        }

        case 2: {
            int id = getValidID("Enter Location ID to remove: ");
            network.RemoveLocation(id);
            break;
        }

        case 3: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");

            double distance = getValidDouble("Enter Distance (km): ");
            int speedLimit = getValidInt("Enter Speed Limit: ");

            int bidirectional = getValidChoice(
                "Bidirectional Road? (1 = Yes, 0 = No): "
            );

            network.AddRoad(
                sourceID,
                destinationID,
                distance,
                speedLimit,
                bidirectional
            );
            break;
        }

        case 4: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");

            network.RemoveRoad(sourceID, destinationID);
            break;
        }

        case 5: {
            network.DisplayGraph();
            break;
        }

        case 6: {
            int sourceID = getValidID("Enter Source Location ID: ");
            int destinationID = getValidID("Enter Destination Location ID: ");

            network.FindshortestRoute(sourceID, destinationID);
            break;
        }

        case 7: {
            network.UndoLastOperation();
            break;
        }

        case 8: {
            int id = getValidID("Enter Location ID to search: ");
            network.SearchLocation(id);
            break;
        }

        case 9: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");
            double distance = getValidDouble("Enter New Distance: ");

            network.UpdateDistance(sourceID, destinationID, distance);
            break;
        }

        case 10: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");
            int limit = getValidInt("Enter New Speed Limit: ");

            network.UpdateSpeedLimit(sourceID, destinationID, limit);
            break;
        }

        case 11: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");

            network.CloseRoad(sourceID, destinationID);
            break;
        }

        case 12: {
            int sourceID = getValidID("Enter Source ID: ");
            int destinationID = getValidID("Enter Destination ID: ");

            network.OpenRoad(sourceID, destinationID);
            break;
        }
        case 13: {
            network.DisplayStatistics();
            break;
        }

        case 0:
            cout << "Exiting Traffic Route Simulator...\n";
            break;

        default:
            cout << "Invalid choice! Select an option from 0 to 12.\n";
        }

    } while (choice != 0);

    return 0;
}
