# Graph Traversal Algorithms

## Overview

This project implements an undirected graph in C++ using two representations: an adjacency matrix and an adjacency list. It provides basic graph operations, traversal algorithms, and spanning tree construction.

The implementation supports adding and removing edges, displaying graph representations, performing Breadth-First Search (BFS) and Depth-First Search (DFS), and building a spanning tree using BFS.

## Technologies

- **Language:** C++
- **Standard Library:** `vector`, `queue`, `algorithm`, `iostream`
- **Platform-specific API:** Windows Console API

## Graph Representation

The `Graph` class stores the graph using two synchronized structures:

- **Adjacency Matrix:** A two-dimensional vector where `1` indicates an edge between two vertices and `0` indicates no edge.
- **Adjacency List:** A vector of neighbor lists, where each vertex stores the numbers of its adjacent vertices.

The graph is undirected, so every edge is represented in both directions.

Vertices are numbered from `1` to `n` in the user interface.

## Implemented Operations

### Graph Management

- Set the number of vertices and reset the graph.
- Add an edge between two vertices.
- Remove an existing edge.
- Validate vertex indices.
- Prevent self-loops and duplicate edges.

### Graph Visualization

- Display the adjacency matrix.
- Display adjacency lists with sorted neighbors.

### Graph Algorithms

- **Breadth-First Search (BFS):** Traverses the graph level by level using a queue.
- **Depth-First Search (DFS):** Traverses the graph recursively, exploring each available path as far as possible before backtracking.
- **Spanning Tree Construction:** Builds a BFS-based spanning tree for the connected component containing the specified starting vertex. The algorithm records parent-child relationships and outputs the resulting edges.

## Additional Features

- Both graph representations are updated simultaneously when edges are added or removed.
- Neighbor lists are sorted before traversal, providing a consistent visiting order.
- The program includes an interactive console menu for testing graph operations and algorithms.

## Project Structure

```text
graph-traversal-algorithms/
├── main.cpp
└── README.md
```

## Running the Project

The source code uses Windows Console API functions to configure console encoding, so it is intended for Windows.

Compile with MinGW:

```bash
g++ main.cpp -o graph.exe
```

Run:

```bash
graph.exe
```

## Academic Context

- **Course:** Discrete Structures
- **Lab Work:** No. 5
- **Topic:** Graphs. Search and Path Construction Algorithms
- **Author:** Tetiana Matviichuk
- **Group:** PT-23-1
