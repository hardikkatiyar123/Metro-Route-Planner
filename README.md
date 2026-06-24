# Metro Route Planner

A graph-based Metro Route Planner that helps users find the optimal route between metro stations. The system models the metro network as a graph and uses shortest path algorithms to determine the most efficient route, distance, and travel information between source and destination stations.

## Features

* Find the shortest route between two metro stations
* Calculate minimum distance between stations
* Display complete path from source to destination
* Graph-based representation of metro networks
* Efficient route computation using graph algorithms
* Interactive command-line interface

## Tech Stack

* C++
* Data Structures & Algorithms
* Graph Theory
* STL (Standard Template Library)

## Algorithms Used

* Dijkstra's Algorithm
* Graph Traversal
* Adjacency List Representation
* Priority Queue (Min Heap)

## Project Structure

```text
Metro-Route-Planner/
│
├── main.cpp
├── metro.cpp
├── metro.h
└── README.md
```

## How It Works

1. The metro network is represented as a weighted graph.
2. Each station is considered a node.
3. Connections between stations are represented as edges.
4. Dijkstra's Algorithm is applied to compute the shortest route.
5. The optimal path and distance are displayed to the user.

## Sample Output

```text
Enter Source Station: Noida Sector 62
Enter Destination Station: Rajiv Chowk

Shortest Route:
Noida Sector 62 -> Botanical Garden -> Yamuna Bank -> Rajiv Chowk

Total Distance: 18 km
```

## Learning Outcomes

Through this project, I gained practical experience in:

* Graph Data Structures
* Dijkstra's Algorithm
* Priority Queues
* Path Reconstruction Techniques
* C++ STL
* Problem Solving and Optimization

## Future Enhancements

* GUI-based interface
* Real-time metro data integration
* Travel time estimation
* Multi-city metro support
* Web application deployment

## Author

Hardik Katiyar
