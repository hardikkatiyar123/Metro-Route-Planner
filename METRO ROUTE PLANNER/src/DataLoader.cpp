#include "../include/DataLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool DataLoader::loadStations(const std::string& filename, MetroGraph& graph) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filename << std::endl;
        return false;
    }

    std::string line;
    bool isFirstLine = true;

    while (std::getline(file, line)) {
        // Skip header
        if (isFirstLine) {
            isFirstLine = false;
            continue;
        }

        std::stringstream ss(line);
        std::string idStr, name;

        if (std::getline(ss, idStr, ',') && std::getline(ss, name)) {
            try {
                int id = std::stoi(idStr);
                graph.addStation(id, name);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid data format in stations file. Line: " << line << std::endl;
            }
        }
    }
    return true;
}

bool DataLoader::loadConnections(const std::string& filename, MetroGraph& graph) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filename << std::endl;
        return false;
    }

    std::string line;
    bool isFirstLine = true;

    while (std::getline(file, line)) {
        // Skip header
        if (isFirstLine) {
            isFirstLine = false;
            continue;
        }

        std::stringstream ss(line);
        std::string srcStr, destStr, timeStr;

        if (std::getline(ss, srcStr, ',') && 
            std::getline(ss, destStr, ',') && 
            std::getline(ss, timeStr)) {
            try {
                int src = std::stoi(srcStr);
                int dest = std::stoi(destStr);
                int time = std::stoi(timeStr);
                graph.addEdge(src, dest, time);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid data format in connections file. Line: " << line << std::endl;
            }
        }
    }
    return true;
}
