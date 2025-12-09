#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include "Graph.h"

namespace Utils {
    std::vector<std::string> split(const std::string& str, char delimiter);
    void loadNodesFromCSV(const std::string& filepath, Graph& graph);
    void loadRoadsFromCSV(const std::string& filepath, Graph& graph);
    void saveNodesToCSV(const std::string& filepath, const Graph& graph);
    void saveRoadsToCSV(const std::string& filepath, const Graph& graph);
}

#endif // UTILS_H
