#include "../include/TrafficManager.h"

TrafficManager::TrafficManager(Graph& g) : graph(g) {}

void TrafficManager::updateTrafficLevel(int srcId, int destId, TrafficLevel level) {
    graph.setTrafficLevel(srcId, destId, level);
}

void TrafficManager::blockRoad(int srcId, int destId) {
    graph.setRoadStatus(srcId, destId, true);
}

void TrafficManager::unblockRoad(int srcId, int destId) {
    graph.setRoadStatus(srcId, destId, false);
}
