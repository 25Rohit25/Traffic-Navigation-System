#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <string>
#include "Node.h"
#include "Edge.h"

class Graph {
public:
    void addNode(const Node& node);
    void addEdge(const Edge& edge, bool undirected = true);
    
    // Getters
    const Node* getNode(int id) const;
    const std::vector<Edge>& getOutgoingEdges(int nodeId) const;
    const std::unordered_map<int, Node>& getAllNodes() const;
    std::unordered_map<int, std::vector<Edge>>& getAllAdjacencyList(); // Non-const getter
    const std::unordered_map<int, std::vector<Edge>>& getAllAdjacencyList() const; // Const getter

    // Modifiers
    void setRoadStatus(int srcId, int destId, bool blocked);
    void setTrafficLevel(int srcId, int destId, TrafficLevel level);

    // Persistence helpers
    void clear();

private:
    std::unordered_map<int, Node> nodes;
    std::unordered_map<int, std::vector<Edge>> adjacencyList;
};

#endif // GRAPH_H
