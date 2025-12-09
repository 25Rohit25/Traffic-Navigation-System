#ifndef EDGE_H
#define EDGE_H

#include <string>
#include <limits>

enum class RoadType {
    LOCAL,
    HIGHWAY,
    EXPRESSWAY
};

enum class TrafficLevel {
    LOW,
    MEDIUM,
    HIGH,
    BLOCKED
};

struct Edge {
    int sourceId;
    int destId;
    double distanceKm;
    double baseTimeMin;
    TrafficLevel trafficLevel;
    RoadType type;
    bool isBlocked;

    Edge(int src, int dest, double dist, double time, RoadType type = RoadType::LOCAL)
        : sourceId(src), destId(dest), distanceKm(dist), baseTimeMin(time),
          trafficLevel(TrafficLevel::LOW), type(type), isBlocked(false) {}

    double getTrafficMultiplier() const {
        switch (trafficLevel) {
            case TrafficLevel::LOW: return 1.0;
            case TrafficLevel::MEDIUM: return 1.5;
            case TrafficLevel::HIGH: return 2.5;
            case TrafficLevel::BLOCKED: return std::numeric_limits<double>::infinity();
        }
        return 1.0;
    }

    double getEffectiveTime() const {
        if (isBlocked) return std::numeric_limits<double>::infinity();
        return baseTimeMin * getTrafficMultiplier();
    }
};

#endif // EDGE_H
