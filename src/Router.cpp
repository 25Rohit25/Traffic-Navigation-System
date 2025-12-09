#include "../include/Router.h"
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <limits>

using namespace std;

Router::Router(const Graph& g) : graph(g) {}

PathResult Router::findShortestPathDijkstra(int startId, int endId, RoutingCriteria criteria) {
    PathResult result;
    if (!graph.getNode(startId) || !graph.getNode(endId)) {
        result.found = false;
        return result;
    }
    // Priority queue stores {cost, nodeId}
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    unordered_map<int, double> minCost;
    unordered_map<int, int> parent; // For path reconstruction

    for (const auto& pair : graph.getAllNodes()) {
        int id = pair.first;
        minCost[id] = numeric_limits<double>::infinity();
    }

    minCost[startId] = 0.0;
    pq.push({0.0, startId});

    while (!pq.empty()) {
        auto top = pq.top();
        double currentCost = top.first;
        int u = top.second;
        pq.pop();

        if (currentCost > minCost[u]) continue;
        if (u == endId) break;

        for (const auto& edge : graph.getOutgoingEdges(u)) {
            if (edge.isBlocked) continue;

            double weight = (criteria == RoutingCriteria::DISTANCE) ? edge.distanceKm : edge.getEffectiveTime();
            if (weight == numeric_limits<double>::infinity()) continue;

            if (minCost[u] + weight < minCost[edge.destId]) {
                minCost[edge.destId] = minCost[u] + weight;
                parent[edge.destId] = u;
                pq.push({minCost[edge.destId], edge.destId});
            }
        }
    }

    // PathResult result; // Already declared
    auto it = minCost.find(endId);
    if (it == minCost.end() || it->second == numeric_limits<double>::infinity()) {
        result.found = false;
        return result;
    }

    result.found = true;
    result.totalDistance = 0; // We need to recalculate or store separate costs if criteria was Time
    result.totalTime = 0;     // Similarly

    // Reconstruct path
    int curr = endId;
    while (curr != startId) {
        result.pathNodeIds.push_back(curr);
        int prev = parent[curr];
        
        // Find the edge to get metrics
        for (const auto& edge : graph.getOutgoingEdges(prev)) {
            if (edge.destId == curr) {
                result.totalDistance += edge.distanceKm;
                result.totalTime += edge.getEffectiveTime();
                break;
            }
        }
        curr = prev;
    }
    result.pathNodeIds.push_back(startId);
    reverse(result.pathNodeIds.begin(), result.pathNodeIds.end());
    
    // If criteria was distance, minCost[endId] is distance. 
    // If criteria was time, minCost[endId] is time.
    // However, recalculating above is safer to get both metrics correct.

    return result;
}

PathResult Router::findShortestPathAStar(int startId, int endId, RoutingCriteria criteria) {
    PathResult result;
    if (!graph.getNode(startId) || !graph.getNode(endId)) {
        result.found = false;
        return result;
    }
    // A* is similar to Dijkstra but with heuristic
    // f(n) = g(n) + h(n)
    
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;
    unordered_map<int, double> gScore; // Cost from start
    unordered_map<int, int> parent;

    for (const auto& pair : graph.getAllNodes()) {
        int id = pair.first;
        gScore[id] = numeric_limits<double>::infinity();
    }

    gScore[startId] = 0.0;
    
    // Initial heuristic
    double h = 0.0;
    const Node* startNode = graph.getNode(startId);
    const Node* endNode = graph.getNode(endId);
    
    if (startNode && endNode && criteria == RoutingCriteria::DISTANCE) {
        h = startNode->distanceTo(*endNode);
    } 
    // For TIME, heuristic is tricky without speed. We can estimate: dist / max_speed.
    // Let's assume max speed is say 100km/h (1.67 km/min).
    else if (startNode && endNode && criteria == RoutingCriteria::TIME) {
         h = startNode->distanceTo(*endNode) * 0.5; // Rough estimate
    }

    pq.push({h, startId});

    while (!pq.empty()) {
        auto top = pq.top();
        // double f = top.first; // Unused
        int u = top.second;
        pq.pop();
        
        // We need the current gScore to compare, but priority queue has fScore.
        // It's okay.
        
        if (u == endId) break;

        for (const auto& edge : graph.getOutgoingEdges(u)) {
            if (edge.isBlocked) continue;

            double weight = (criteria == RoutingCriteria::DISTANCE) ? edge.distanceKm : edge.getEffectiveTime();
            if (weight == numeric_limits<double>::infinity()) continue;

            double tentative_g = gScore[u] + weight;
            if (tentative_g < gScore[edge.destId]) {
                gScore[edge.destId] = tentative_g;
                parent[edge.destId] = u;
                
                double heuristic = 0.0;
                const Node* neighborNode = graph.getNode(edge.destId);
                if (neighborNode && endNode) {
                    if (criteria == RoutingCriteria::DISTANCE) {
                        heuristic = neighborNode->distanceTo(*endNode);
                    } else {
                        // Time heuristic
                        heuristic = neighborNode->distanceTo(*endNode) * 0.5;
                    }
                }
                
                pq.push({tentative_g + heuristic, edge.destId});
            }
        }
    }

    // PathResult result; // Already declared
    auto it = gScore.find(endId);
    if (it == gScore.end() || it->second == numeric_limits<double>::infinity()) {
        result.found = false;
        return result;
    }

    result.found = true;
    result.totalDistance = 0; 
    result.totalTime = 0;     

    int curr = endId;
    while (curr != startId) {
        result.pathNodeIds.push_back(curr);
        int prev = parent[curr];
        for (const auto& edge : graph.getOutgoingEdges(prev)) {
            if (edge.destId == curr) {
                result.totalDistance += edge.distanceKm;
                result.totalTime += edge.getEffectiveTime();
                break; // Take the first matching edge
            }
        }
        curr = prev;
    }
    result.pathNodeIds.push_back(startId);
    reverse(result.pathNodeIds.begin(), result.pathNodeIds.end());

    return result;
}
