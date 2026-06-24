#ifndef METROGRAPH_H
#define METROGRAPH_H

#include "models.h"
#include <unordered_map>
#include <vector>
#include <string>

class MetroGraph {
private:
    // Maps a Station ID to its Station object
    std::unordered_map<int, Station> stations;
    
    // Adjacency list: Maps a Station ID to a list of its outgoing edges
    std::unordered_map<int, std::vector<Edge>> adjList;

public:
    MetroGraph() = default;

    // Adds a station to the graph
    void addStation(int id, const std::string& name);

    // Adds a bidirectional edge between two stations
    void addEdge(int sourceId, int destinationId, int timeInMinutes);

    // Retrieves a station by its ID
    Station getStation(int id) const;

    // Checks if a station exists
    bool stationExists(int id) const;

    // Get all stations (useful for displaying a list)
    std::vector<Station> getAllStations() const;

    // Finds the shortest path using Breadth-First Search (optimizes for fewest stops)
    RouteResult findShortestPathBFS(int startId, int endId) const;

    // Finds the shortest path using Dijkstra's Algorithm (optimizes for minimum travel time)
    RouteResult findShortestPathDijkstra(int startId, int endId) const;
};

#endif // METROGRAPH_H
