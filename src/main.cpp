
#include <iostream>
#include "RoadNetwork.h"

using namespace std;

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
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            int id;
            string name;

            cout << "Enter Location ID: ";
            cin >> id;

            cout << "Enter Location Name: ";
            cin >> ws;
            getline(cin, name);

            network.AddLocation(id, name);
            break;
        }

        case 2: {
            int id;

            cout << "Enter Location ID to remove: ";
            cin >> id;

            network.RemoveLocation(id);
            break;
        }

        case 3: {
            int sourceID, destinationID;
            double distance;
            int speedLimit;
            bool bidirectional;

            cout << "Enter Source ID: ";
            cin >> sourceID;

            cout << "Enter Destination ID: ";
            cin >> destinationID;

            cout << "Enter Distance (km): ";
            cin >> distance;

            cout << "Enter Speed Limit: ";
            cin >> speedLimit;

            cout << "Bidirectional Road? (1 = Yes, 0 = No): ";
            cin >> bidirectional;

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
            int sourceID, destinationID;

            cout << "Enter Source ID: ";
            cin >> sourceID;

            cout << "Enter Destination ID: ";
            cin >> destinationID;

            network.RemoveRoad(sourceID, destinationID);
            break;
        }

        case 5: {
            network.DisplayGraph();
            break;
        }

        case 6: {
            int sourceID, destinationID;

            cout << "Enter Source Location ID: ";
            cin >> sourceID;

            cout << "Enter Destination Location ID: ";
            cin >> destinationID;

            network.FindshortestRoute(sourceID, destinationID);
            break;
        }

        case 7: {
            network.UndoLastOperation();
            break;
        }

        case 0:
            cout << "Exiting Traffic Route Simulator...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
