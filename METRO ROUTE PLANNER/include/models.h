#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>

// Represents a metro station
struct Station {
    int id;
    std::string name;
};

// Represents a connection (edge) between two stations
struct Edge {
    int destinationId;
    int timeInMinutes;
};

// Represents the result of a route calculation
struct RouteResult {
    bool found;                         // True if a path exists
    std::vector<int> path;              // Sequence of station IDs forming the path
    int totalTime;                      // Total travel time in minutes
    int totalStops;                     // Total number of stops (number of edges)
    
    RouteResult() : found(false), totalTime(0), totalStops(0) {}
};

#endif // MODELS_H
