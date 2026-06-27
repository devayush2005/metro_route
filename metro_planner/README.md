# Metro Route Planner | Graph Algorithms (BFS & Dijkstra)

**Objective:** Command-line C++ application simulating a metro network of 50 stations across 5 lines, demonstrating BFS for unweighted shortest path and Dijkstra's algorithm for weighted (travel-time) shortest path.

---

## Features

- **50 stations** across 5 metro lines: Red, Blue, Green, Yellow, Purple
- **BFS** — finds the route with fewest stops (unweighted graph traversal)
- **Dijkstra** — finds the fastest route by travel time (weighted shortest path)
- **Interchange detection** — highlights multi-line transfer stations
- **Performance timing** — each query reports algorithm execution time (typically < 1 ms)
- **Interactive CLI** — search by station name or ID, browse by line, view station info

## Project Structure

```
metro_planner/
├── include/
│   ├── Station.h      # Station and Edge data structures
│   ├── Graph.h        # Graph class interface
│   ├── DataLoader.h   # Network data loader interface
│   └── CLI.h          # Interactive CLI interface
├── src/
│   ├── main.cpp       # Entry point
│   ├── Graph.cpp      # BFS + Dijkstra implementations
│   ├── DataLoader.cpp # 50 stations + edges definition
│   └── CLI.cpp        # Menu system and path display
└── Makefile
```

## Build & Run

```bash
make        # compile (requires g++ with C++17)
./metro_planner
```

Or simply:
```bash
make run
```

## Architecture

| Component     | Responsibility                                      |
|---------------|-----------------------------------------------------|
| `Station`     | POD struct: id, name, line, isInterchange flag      |
| `Edge`        | Weighted connection between two station IDs         |
| `Graph`       | Adjacency list + BFS + Dijkstra + name lookup       |
| `DataLoader`  | Loads all 50 stations and connections at startup    |
| `CLI`         | Interactive menu, path rendering, user input        |

## Algorithms

### BFS (Breadth-First Search)
- Treats all edges as weight 1
- Guarantees **minimum number of stops**
- O(V + E) time complexity

### Dijkstra's Algorithm
- Uses edge weights (travel time in minutes)
- Guarantees **minimum total travel time**
- O((V + E) log V) with a min-heap priority queue

## Metro Network

| Line   | Stations | Role                     |
|--------|----------|--------------------------|
| Red    | 1–10     | East-West main corridor  |
| Blue   | 11–20    | North-South spine        |
| Green  | 21–30    | Orbital/ring route       |
| Yellow | 31–40    | Airport express          |
| Purple | 41–50    | University/suburban      |

Interchange stations (e.g., Central, Business Hub, East Junction) are shared nodes between lines, enabling cross-network travel.

## Resume Bullet Points

- Developed a **C++ CLI application** modelling **50 stations** using **BFS** for unweighted and **Dijkstra's** algorithm for weighted shortest path
- Structured the project using a scalable **modular architecture**, separating graph logic, data definitions, and UI with dynamic station loading
- Achieved route prediction **under 1 ms**, displaying **shortest path**, travel time, and stop count through interactive CLI input
