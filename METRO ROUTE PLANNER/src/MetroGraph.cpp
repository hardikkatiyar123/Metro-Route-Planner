#include "../include/MetroGraph.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <stdexcept>

void MetroGraph::addStation(int id, const std::string& name) {
    stations[id] = {id, name};
    // Ensure the station exists in the adjacency list even if it has no edges initially
    if (adjList.find(id) == adjList.end()) {
        adjList[id] = std::vector<Edge>();
    }
}

void MetroGraph::addEdge(int sourceId, int destinationId, int timeInMinutes) {
    // Metro connections are bidirectional, so we add an edge in both directions
    adjList[sourceId].push_back({destinationId, timeInMinutes});
    adjList[destinationId].push_back({sourceId, timeInMinutes});
}

Station MetroGraph::getStation(int id) const {
    auto it = stations.find(id);
    if (it != stations.end()) {
        return it->second;
    }
    throw std::invalid_argument("Station ID not found.");
}

bool MetroGraph::stationExists(int id) const {
    return stations.find(id) != stations.end();
}

std::vector<Station> MetroGraph::getAllStations() const {
    std::vector<Station> allStations;
    for (const auto& pair : stations) {
        allStations.push_back(pair.second);
    }
    return allStations;
}

// Helper to reconstruct path from the predecessor array
std::vector<int> reconstructPath(int endId, const std::unordered_map<int, int>& predecessors) {
    std::vector<int> path;
    int current = endId;
    while (current != -1) {
        path.push_back(current);
        auto it = predecessors.find(current);
        if (it != predecessors.end()) {
            current = it->second;
        } else {
            break;
        }
    }
    std::reverse(path.begin(), path.end());
    return path;
}

RouteResult MetroGraph::findShortestPathBFS(int startId, int endId) const {
    RouteResult result;
    if (!stationExists(startId) || !stationExists(endId)) {
        return result; // Route not found
    }

    std::queue<int> q;
    std::unordered_map<int, bool> visited;
    std::unordered_map<int, int> predecessors;
    std::unordered_map<int, int> timeToReach; // To track time even if we optimize for stops

    q.push(startId);
    visited[startId] = true;
    predecessors[startId] = -1;
    timeToReach[startId] = 0;

    bool found = false;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (current == endId) {
            found = true;
            break;
        }

        auto it = adjList.find(current);
        if (it != adjList.end()) {
            for (const Edge& edge : it->second) {
                if (!visited[edge.destinationId]) {
                    visited[edge.destinationId] = true;
                    predecessors[edge.destinationId] = current;
                    timeToReach[edge.destinationId] = timeToReach[current] + edge.timeInMinutes;
                    q.push(edge.destinationId);
                }
            }
        }
    }

    if (found) {
        result.found = true;
        result.path = reconstructPath(endId, predecessors);
        result.totalStops = result.path.size() > 0 ? result.path.size() - 1 : 0;
        result.totalTime = timeToReach[endId];
    }

    return result;
}

RouteResult MetroGraph::findShortestPathDijkstra(int startId, int endId) const {
    RouteResult result;
    if (!stationExists(startId) || !stationExists(endId)) {
        return result; // Route not found
    }

    // Pair structure: {time_from_start, station_id}
    // Priority queue sorts descending by default, so we use std::greater to get min-heap
    using NodePair = std::pair<int, int>;
    std::priority_queue<NodePair, std::vector<NodePair>, std::greater<NodePair>> pq;

    std::unordered_map<int, int> minTime;
    std::unordered_map<int, int> predecessors;

    // Initialize all distances to infinity
    for (const auto& pair : stations) {
        minTime[pair.first] = std::numeric_limits<int>::max();
    }

    pq.push({0, startId});
    minTime[startId] = 0;
    predecessors[startId] = -1;

    while (!pq.empty()) {
        int currentTime = pq.top().first;
        int currentStation = pq.top().second;
        pq.pop();

        // If we found a shorter path earlier, skip processing this older entry
        if (currentTime > minTime[currentStation]) {
            continue;
        }

        // Optimization: stop early if we reached destination
        if (currentStation == endId) {
            break;
        }

        auto it = adjList.find(currentStation);
        if (it != adjList.end()) {
            for (const Edge& edge : it->second) {
                int neighbor = edge.destinationId;
                int newTime = currentTime + edge.timeInMinutes;

                // If a shorter path is found to neighbor
                if (newTime < minTime[neighbor]) {
                    minTime[neighbor] = newTime;
                    predecessors[neighbor] = currentStation;
                    pq.push({newTime, neighbor});
                }
            }
        }
    }

    if (minTime[endId] != std::numeric_limits<int>::max()) {
        result.found = true;
        result.path = reconstructPath(endId, predecessors);
        result.totalStops = result.path.size() > 0 ? result.path.size() - 1 : 0;
        result.totalTime = minTime[endId];
    }

    return result;
}
