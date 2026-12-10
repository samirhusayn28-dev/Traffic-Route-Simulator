#include <iostream>
#include "RoadNetwork.h"
int main(){
    RoadNetwork network;
    int choice;
    do{
        std::cout << "========== Traffic Simulator =========="<<std::endl;
        std::cout << "1. Add Location\n";
        std::cout << "2. Add Road\n";
        std::cout << "3. Find Shortest Route\n";
        std::cout << "4. Undo Last Operation\n";
        std::cout << "5. Display Graph\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;
        switch (choice) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            network.UndoLastOperation();
            break;
        case 5:
            break;
        case 0:
            std::cout << "Exiting...;"<<std::endl;
            break;
        default:
            std::cout << "Invalid choice!"<<std::endl;
        }
    } while (choice != 0);
    return 0;
}