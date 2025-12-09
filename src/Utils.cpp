#include "../include/Utils.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace Utils {

    std::vector<std::string> split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::string token;
        std::istringstream tokenStream(str);
        while (std::getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    void loadNodesFromCSV(const std::string& filepath, Graph& graph) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            return;
        }

        std::string line;
        // Skip header
        std::getline(file, line); 

        while (std::getline(file, line)) {
            if (line.empty()) continue;
            auto tokens = split(line, ',');
            if (tokens.size() >= 4) {
                try {
                    int id = std::stoi(tokens[0]);
                    std::string name = tokens[1];
                    double x = std::stod(tokens[2]);
                    double y = std::stod(tokens[3]);
                    graph.addNode(Node(id, name, x, y));
                } catch (...) {
                    continue;
                }
            }
        }
    }

    void loadRoadsFromCSV(const std::string& filepath, Graph& graph) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            return;
        }

        std::string line;
        // Skip header
        std::getline(file, line); 

        while (std::getline(file, line)) {
            if (line.empty()) continue;
            auto tokens = split(line, ',');
            if (tokens.size() >= 5) {
                try {
                    int src = std::stoi(tokens[0]);
                    int dest = std::stoi(tokens[1]);
                    double dist = std::stod(tokens[2]);
                    double time = std::stod(tokens[3]);
                    int typeInt = std::stoi(tokens[4]);
                    
                    graph.addEdge(Edge(src, dest, dist, time, static_cast<RoadType>(typeInt)), false); 
                } catch (...) {
                    continue;
                }
            }
        }
    }

    void saveNodesToCSV(const std::string& filepath, const Graph& graph) {
        std::ofstream file(filepath);
        if (!file.is_open()) return;

        file << "node_id,name,x_coord,y_coord\n";
        for (const auto& pair : graph.getAllNodes()) {
            int id = pair.first;
            const Node& node = pair.second;
            file << id << "," << node.name << "," << node.x << "," << node.y << "\n";
        }
    }

    void saveRoadsToCSV(const std::string& filepath, const Graph& graph) {
        std::ofstream file(filepath);
        if (!file.is_open()) return;

        file << "source_id,dest_id,distance_km,base_time_min,road_type\n";
        const auto& adj = graph.getAllAdjacencyList();
        
        for (const auto& pair : adj) {
            const auto& edges = pair.second;
            for (const auto& edge : edges) {
                file << edge.sourceId << "," << edge.destId << "," 
                     << edge.distanceKm << "," << edge.baseTimeMin << "," 
                     << static_cast<int>(edge.type) << "\n";
            }
        }
    }
}
