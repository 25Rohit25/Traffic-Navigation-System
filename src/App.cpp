#include "../include/App.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

App::App() {
    router = std::make_unique<Router>(graph);
    trafficManager = std::make_unique<TrafficManager>(graph);
}

void App::run() {
    loadData();
    printBanner();

    while (true) {
        printMenu();
        int choice;
        cout << "\nSelect an option: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: handleShowMap(); break;
            case 2: handleAddLocation(); break;
            case 3: handleAddRoad(); break;
            case 4: handleUpdateRoad(); break;
            case 5: handleFindRoute(); break;
            case 6: saveData(); break;
            case 7: 
                saveData();
                cout << "Goodbye!\n";
                return;
            default: cout << "Invalid option. Try again.\n";
        }
    }
}

void App::printBanner() {
    cout << "\n=============================================\n";
    cout << "   RouteNavigator - Smart City Routing Engine\n";
    cout << "=============================================\n";
}

void App::printMenu() {
    cout << "\n1. View All Locations\n";
    cout << "2. Add Location\n";
    cout << "3. Add Road\n";
    cout << "4. Update Traffic / Block Road\n";
    cout << "5. Find Best Route\n";
    cout << "6. Save Map Data\n";
    cout << "7. Exit\n";
}

void App::handleShowMap() {
    cout << "\n--- Locations ---\n";
    for (const auto& pair : graph.getAllNodes()) {
        int id = pair.first;
        const Node& node = pair.second;
        cout << "ID: " << id << " | Name: " << node.name 
             << " (" << node.x << ", " << node.y << ")\n";
    }
}

void App::handleAddLocation() {
    int id;
    string name;
    double x, y;

    cout << "Enter Node ID: ";
    cin >> id;
    cin.ignore(); // Consume newline
    cout << "Enter Name: ";
    getline(cin, name);
    cout << "Enter X Coordinate: ";
    cin >> x;
    cout << "Enter Y Coordinate: ";
    cin >> y;

    graph.addNode(Node(id, name, x, y));
    cout << "Location added successfully.\n";
}

void App::handleAddRoad() {
    int src, dest;
    double dist, time;
    int typeRaw;

    cout << "Enter Source ID: ";
    cin >> src;
    cout << "Enter Destination ID: ";
    cin >> dest;
    cout << "Enter Distance (km): ";
    cin >> dist;
    cout << "Enter Base Time (min): ";
    cin >> time;
    cout << "Enter Type (0:Local, 1:Highway, 2:Expressway): ";
    cin >> typeRaw;

    graph.addEdge(Edge(src, dest, dist, time, static_cast<RoadType>(typeRaw)), false); // Assuming directed
    // Ask user if they want undirected
    char bidirectional;
    cout << "Is this road bidirectional? (y/n): ";
    cin >> bidirectional;
    if (bidirectional == 'y' || bidirectional == 'Y') {
         graph.addEdge(Edge(dest, src, dist, time, static_cast<RoadType>(typeRaw)), false);
    }

    cout << "Road added successfully.\n";
}

void App::handleUpdateRoad() {
    int src, dest, choice;
    cout << "Enter Source ID: ";
    cin >> src;
    cout << "Enter Destination ID: ";
    cin >> dest;
    
    cout << "1. Update Traffic Level\n";
    cout << "2. Block/Unblock Road\n";
    cin >> choice;

    if (choice == 1) {
        int level;
        cout << "Enter Traffic Level (0:Low, 1:Medium, 2:High): ";
        cin >> level;
        trafficManager->updateTrafficLevel(src, dest, static_cast<TrafficLevel>(level));
        cout << "Traffic updated.\n";
    } else if (choice == 2) {
        int block;
        cout << "Block (1) or Unblock (0)? ";
        cin >> block;
        if (block) trafficManager->blockRoad(src, dest);
        else trafficManager->unblockRoad(src, dest);
        cout << "Road status updated.\n";
    }
}

void App::handleFindRoute() {
    int start, end, algo, crit;
    cout << "Enter Start Node ID: ";
    cin >> start;
    cout << "Enter End Node ID: ";
    cin >> end;
    
    cout << "Choose Algorithm (1:Dijkstra, 2:A*): ";
    cin >> algo;
    cout << "Choose Criteria (1:Distance, 2:Time): ";
    cin >> crit;

    RoutingCriteria criteria = (crit == 1) ? RoutingCriteria::DISTANCE : RoutingCriteria::TIME;
    PathResult result;

    if (algo == 1) {
        result = router->findShortestPathDijkstra(start, end, criteria);
    } else {
        result = router->findShortestPathAStar(start, end, criteria);
    }

    if (result.found) {
        cout << "\n--- Path Found ---\n";
        cout << "Total Distance: " << result.totalDistance << " km\n";
        cout << "Estimated Time: " << result.totalTime << " min\n";
        cout << "Route: ";
        for (size_t i = 0; i < result.pathNodeIds.size(); ++i) {
            const Node* n = graph.getNode(result.pathNodeIds[i]);
            if (n) cout << n->name;
            else cout << result.pathNodeIds[i];
            
            if (i < result.pathNodeIds.size() - 1) cout << " -> ";
        }
        cout << endl;
    } else {
        cout << "\nNo path found between the selected locations.\n";
    }
}

void App::loadData() {
    Utils::loadNodesFromCSV("data/nodes.csv", graph);
    Utils::loadRoadsFromCSV("data/roads.csv", graph);
    cout << "Data loaded.\n";
}

void App::saveData() {
    Utils::saveNodesToCSV("data/nodes.csv", graph);
    Utils::saveRoadsToCSV("data/roads.csv", graph);
    cout << "Data saved.\n";
}

void App::waitForInput() {
    cout << "Press Enter to continue...";
    cin.ignore();
    cin.get();
}
