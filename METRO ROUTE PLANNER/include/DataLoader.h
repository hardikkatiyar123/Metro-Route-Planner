#ifndef DATALOADER_H
#define DATALOADER_H

#include "MetroGraph.h"
#include <string>

class DataLoader {
public:
    // Loads stations from a CSV file into the provided MetroGraph
    static bool loadStations(const std::string& filename, MetroGraph& graph);

    // Loads connections from a CSV file into the provided MetroGraph
    static bool loadConnections(const std::string& filename, MetroGraph& graph);
};

#endif // DATALOADER_H
