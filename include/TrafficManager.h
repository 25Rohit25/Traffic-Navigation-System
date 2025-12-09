#ifndef TRAFFIC_MANAGER_H
#define TRAFFIC_MANAGER_H

#include "Graph.h"

class TrafficManager {
public:
    explicit TrafficManager(Graph& graph);

    void updateTrafficLevel(int srcId, int destId, TrafficLevel level);
    void blockRoad(int srcId, int destId);
    void unblockRoad(int srcId, int destId);

private:
    Graph& graph;
};

#endif // TRAFFIC_MANAGER_H
