#ifndef ROUTER_H
#define ROUTER_H

#include "Graph.h"
#include <vector>
#include <deque>

struct PathResult {
    std::vector<int> pathNodeIds;
    double totalDistance;
    double totalTime;
    bool found;
};

enum class RoutingCriteria {
    DISTANCE,
    TIME
};

class Router {
public:
    explicit Router(const Graph& graph);

    PathResult findShortestPathDijkstra(int startId, int endId, RoutingCriteria criteria);
    PathResult findShortestPathAStar(int startId, int endId, RoutingCriteria criteria);

private:
    const Graph& graph;
};

#endif // ROUTER_H
