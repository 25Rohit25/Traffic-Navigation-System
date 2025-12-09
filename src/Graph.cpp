#include "../include/Graph.h"

void Graph::addNode(const Node& node) {
    nodes[node.id] = node;
}

void Graph::addEdge(const Edge& edge, bool undirected) {
    adjacencyList[edge.sourceId].push_back(edge);
    if (undirected) {
        Edge reverseEdge = edge;
        std::swap(reverseEdge.sourceId, reverseEdge.destId);
        adjacencyList[reverseEdge.sourceId].push_back(reverseEdge);
    }
}

const Node* Graph::getNode(int id) const {
    auto it = nodes.find(id);
    if (it != nodes.end()) {
        return &it->second;
    }
    return nullptr;
}

const std::vector<Edge>& Graph::getOutgoingEdges(int nodeId) const {
    static const std::vector<Edge> empty;
    auto it = adjacencyList.find(nodeId);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return empty;
}

const std::unordered_map<int, Node>& Graph::getAllNodes() const {
    return nodes;
}

std::unordered_map<int, std::vector<Edge>>& Graph::getAllAdjacencyList() {
    return adjacencyList;
}

const std::unordered_map<int, std::vector<Edge>>& Graph::getAllAdjacencyList() const {
    return adjacencyList;
}

void Graph::setRoadStatus(int srcId, int destId, bool blocked) {
    auto& edges = adjacencyList[srcId];
    for (auto& edge : edges) {
        if (edge.destId == destId) {
            edge.isBlocked = blocked;
            // Don't break, might be multi-graph or we just want to be safe
        }
    }
    // If undirected logic was strictly enforced, we would update the reverse edge too.
    // For now, let's assume the caller handles both or we maintain directed graph logic.
}

void Graph::setTrafficLevel(int srcId, int destId, TrafficLevel level) {
    auto& edges = adjacencyList[srcId];
    for (auto& edge : edges) {
        if (edge.destId == destId) {
            edge.trafficLevel = level;
        }
    }
}

void Graph::clear() {
    nodes.clear();
    adjacencyList.clear();
}
