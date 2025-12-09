#ifndef NODE_H
#define NODE_H

#include <string>
#include <cmath>

struct Node {
    int id;
    std::string name;
    double x; // Longitude or X coordinate for A*
    double y; // Latitude or Y coordinate for A*

    Node(int id = 0, std::string name = "", double x = 0.0, double y = 0.0)
        : id(id), name(std::move(name)), x(x), y(y) {}

    // Euclidean distance to another node
    double distanceTo(const Node& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
    }
};

#endif // NODE_H
