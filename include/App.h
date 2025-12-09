#ifndef APP_H
#define APP_H

#include "Graph.h"
#include "Router.h"
#include "TrafficManager.h"

class App {
public:
    App();
    void run();

private:
    Graph graph;
    std::unique_ptr<Router> router;
    std::unique_ptr<TrafficManager> trafficManager;

    void loadData();
    void saveData();
    
    // UI Helpers
    void printBanner();
    void printMenu();
    void handleAddLocation();
    void handleAddRoad();
    void handleUpdateRoad();
    void handleFindRoute();
    void handleShowMap();
    void waitForInput();
};

#endif // APP_H
