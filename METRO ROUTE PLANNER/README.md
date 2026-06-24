# Metro Route Planner

A beginner-friendly C++ command-line application that simulates a metro network of 50 stations. It uses Graph Algorithms to find the optimal route between two stations based on your preference:
- **Fewest Stops:** Uses Breadth-First Search (BFS) to find the route with the minimum number of station transfers.
- **Fastest Route:** Uses Dijkstra's Algorithm to find the route that takes the least amount of travel time.

## Project Structure

The project uses a modular architecture for clean and scalable code:
- **`include/`**: Header files defining data structures and classes.
  - `models.h`: Defines the `Station`, `Edge`, and `RouteResult` structs.
  - `MetroGraph.h`: Defines the graph structure and pathfinding algorithms.
  - `DataLoader.h`: Defines utilities for loading data from CSV files.
- **`src/`**: C++ source files implementing the logic.
  - `main.cpp`: The entry point with the interactive CLI.
  - `MetroGraph.cpp`: Implementation of BFS and Dijkstra's algorithms.
  - `DataLoader.cpp`: Logic for parsing CSV files.
- **`data/`**: Data files representing the metro network.
  - `stations.csv`: Contains station IDs and names.
  - `connections.csv`: Defines connections between stations and travel times.

## How to Build and Run (Windows)

1. **Prerequisites**: Ensure you have a C++ compiler installed (like `g++` from MinGW) and it is available in your system's PATH.
2. **Build**: Double-click the `build.bat` script, or run it from the command line:
   ```cmd
   build.bat
   ```
   This will compile the code and place an executable named `MetroPlanner.exe` in the newly created `bin/` directory.
3. **Run**: After a successful build, run the executable:
   ```cmd
   bin\MetroPlanner.exe
   ```

## How to Customize

You can dynamically change the metro network by editing the files in the `data/` folder.
- Add or modify stations in `data/stations.csv`.
- Add or modify connections and their travel times in `data/connections.csv`.

The program will automatically load the latest data the next time you run it!
