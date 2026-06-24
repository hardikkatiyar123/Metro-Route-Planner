# Metro Route Planner Implementation Plan

This project will implement a C++ command-line application to simulate a metro network, matching the specifications provided in the resume. The code will be structured modularly, heavily commented, and designed to be easily readable for a beginner.

## User Review Required

> [!IMPORTANT]
> Please review the proposed architecture and let me know if you would like any changes. The project relies on reading station data from CSV files to fulfill the "dynamic station loading" requirement. Does this align with your expectations, or would you prefer the data to be hardcoded in a configuration file?
>
> Also, I plan to provide a simple `build.bat` script for easy compilation on Windows using `g++` (MinGW). Let me know if you are using a different compiler (like MSVC) or prefer a standard `CMakeLists.txt`.

## Proposed Changes

We will create a modular C++ project structure in `d:\METRO ROUTE PLANNER`.

### Project Structure

#### [NEW] [build.bat](file:///d:/METRO%20ROUTE%20PLANNER/build.bat)
A simple Windows batch script to compile all C++ files into an executable named `MetroPlanner.exe`.

#### [NEW] [README.md](file:///d:/METRO%20ROUTE%20PLANNER/README.md)
Detailed instructions on how to understand, build, and run the project for beginners.

---

### Data Files (Dynamic Loading)

#### [NEW] [data/stations.csv](file:///d:/METRO%20ROUTE%20PLANNER/data/stations.csv)
A CSV file containing ~50 sample metro stations (Format: `ID,StationName`).

#### [NEW] [data/connections.csv](file:///d:/METRO%20ROUTE%20PLANNER/data/connections.csv)
A CSV file defining the connections between stations and the travel time in minutes (Format: `StationID1,StationID2,TimeInMinutes`).

---

### Data Definitions

#### [NEW] [include/models.h](file:///d:/METRO%20ROUTE%20PLANNER/include/models.h)
Defines the core data structures:
- `Station`: Contains station ID and Name.
- `Edge`: Represents a connection to another station with a specific travel time.
- `RouteResult`: A structure to hold the output of the pathfinding algorithms (path, total time, total stops).

---

### Graph Logic

#### [NEW] [include/MetroGraph.h](file:///d:/METRO%20ROUTE%20PLANNER/include/MetroGraph.h)
Header file defining the `MetroGraph` class. It will manage the adjacency list and declare the pathfinding algorithms.

#### [NEW] [src/MetroGraph.cpp](file:///d:/METRO%20ROUTE%20PLANNER/src/MetroGraph.cpp)
Implementation of the graph logic:
- `addStation()` and `addEdge()` methods.
- `findShortestPathBFS()`: Uses Breadth-First Search to find the route with the minimum number of stops (unweighted).
- `findShortestPathDijkstra()`: Uses Dijkstra's Algorithm to find the fastest route based on travel time (weighted).

---

### Utility / Data Loading

#### [NEW] [include/DataLoader.h](file:///d:/METRO%20ROUTE%20PLANNER/include/DataLoader.h)
Header for the utility functions responsible for reading the CSV files and populating the graph.

#### [NEW] [src/DataLoader.cpp](file:///d:/METRO%20ROUTE%20PLANNER/src/DataLoader.cpp)
Implementation of the CSV parsing logic with proper error handling (e.g., file not found).

---

### Application Entry Point

#### [NEW] [src/main.cpp](file:///d:/METRO%20ROUTE%20PLANNER/src/main.cpp)
The entry point of the CLI application. It will:
1. Load data using `DataLoader`.
2. Present an interactive menu to the user.
3. Take source and destination station inputs.
4. Allow the user to choose between "Fastest Route" (Dijkstra) or "Fewest Stops" (BFS).
5. Display the calculated route, travel time, and stop count.

## Verification Plan

### Automated Tests
Currently, no complex automated testing framework (like Google Test) is included to keep the project beginner-friendly, but core functions will be heavily documented.

### Manual Verification
- Run the compiled `MetroPlanner.exe`.
- Verify that 50 stations are loaded successfully.
- Test routing between known adjacent stations and distant stations.
- Verify that choosing "Fewest Stops" utilizes BFS and provides the correct path.
- Verify that choosing "Fastest Route" utilizes Dijkstra's and provides the path with the minimum time.
- Verify execution time is well under 100ms.
