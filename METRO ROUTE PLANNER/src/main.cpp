#include <iostream>
#include <iomanip>
#include <limits>
#include "../include/MetroGraph.h"
#include "../include/DataLoader.h"

void printHeader() {
    std::cout << "========================================\n";
    std::cout << "          METRO ROUTE PLANNER           \n";
    std::cout << "========================================\n";
}

void printMenu() {
    std::cout << "\nMenu:\n";
    std::cout << "1. List all stations\n";
    std::cout << "2. Find Fewest Stops Route (BFS)\n";
    std::cout << "3. Find Fastest Route (Dijkstra)\n";
    std::cout << "4. Exit\n";
    std::cout << "Choose an option: ";
}

void listStations(const MetroGraph& graph) {
    std::cout << "\n--- Available Stations ---\n";
    auto stations = graph.getAllStations();
    for (const auto& station : stations) {
        std::cout << "[" << std::setw(2) << station.id << "] " << station.name << "\n";
    }
    std::cout << "--------------------------\n";
}

void printRouteResult(const MetroGraph& graph, const RouteResult& result) {
    if (!result.found) {
        std::cout << "\n[!] No route found between the selected stations.\n";
        return;
    }

    std::cout << "\n--- Recommended Route ---\n";
    for (size_t i = 0; i < result.path.size(); ++i) {
        Station s = graph.getStation(result.path[i]);
        std::cout << s.name;
        if (i < result.path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n\nTotal Stops: " << result.totalStops << "\n";
    std::cout << "Total Travel Time: " << result.totalTime << " minutes\n";
    std::cout << "-------------------------\n";
}

void handleRouteSearch(const MetroGraph& graph, bool useBFS) {
    int startId, endId;
    std::cout << "Enter Starting Station ID: ";
    std::cin >> startId;
    std::cout << "Enter Destination Station ID: ";
    std::cin >> endId;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[!] Invalid input. Please enter numbers only.\n";
        return;
    }

    if (!graph.stationExists(startId) || !graph.stationExists(endId)) {
        std::cout << "[!] Invalid Station IDs. Please try again.\n";
        return;
    }

    std::cout << "\nCalculating route...\n";
    
    RouteResult result;
    if (useBFS) {
        result = graph.findShortestPathBFS(startId, endId);
    } else {
        result = graph.findShortestPathDijkstra(startId, endId);
    }

    printRouteResult(graph, result);
}

int main() {
    MetroGraph graph;

    // Load Data
    std::cout << "Loading metro network...\n";
    if (!DataLoader::loadStations("data/stations.csv", graph)) {
        std::cout << "Failed to load stations. Ensure data/stations.csv exists.\n";
        return 1;
    }
    if (!DataLoader::loadConnections("data/connections.csv", graph)) {
        std::cout << "Failed to load connections. Ensure data/connections.csv exists.\n";
        return 1;
    }
    std::cout << "Network loaded successfully!\n\n";

    printHeader();

    int choice;
    while (true) {
        printMenu();
        std::cin >> choice;

        // Handle invalid input (e.g. letters instead of numbers)
        if (std::cin.fail()) {
            std::cin.clear(); // Clear error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard bad input
            std::cout << "[!] Invalid input. Please enter a number from 1 to 4.\n";
            continue;
        }

        switch (choice) {
            case 1:
                listStations(graph);
                break;
            case 2:
                handleRouteSearch(graph, true); // BFS
                break;
            case 3:
                handleRouteSearch(graph, false); // Dijkstra
                break;
            case 4:
                std::cout << "Exiting Metro Route Planner. Have a safe trip!\n";
                return 0;
            default:
                std::cout << "[!] Invalid option. Please choose between 1 and 4.\n";
        }
    }

    return 0;
}
