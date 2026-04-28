[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/brv-_2Nq)
# Assignment-3: Building libgraph — A Shared and Static Graph Library

You've been using libraries all semester — STL containers, linking
against system libraries. You've never built one yourself. This assignment is to build one.

You're building `libgraph` — a weighted directed graph library packaged as both a
**static library** (`libgraph.a`) and a **shared library** (`libgraph.so`). Your
library must expose a clean public interface through header files, compile into
both library formats, and link correctly against client code.

The graph algorithms are revision — you've written BFS and Dijkstra before. The real
work is everything around the code: compiling position-independent object files,
creating archives, creating shared objects, organizing public headers, and writing a
Makefile that produces both library types correctly.

---

## Objectives

By the time you submit, you should be able to:

1. Explain the difference between a static library (`.a`) and a shared library (`.so`)
   — how each is built, how each is linked, and what happens at runtime.
2. Write a Makefile that compiles source into object files, archives them into a `.a`,
   and links them into a `.so`.
3. Explain why `-fPIC` is needed for shared libraries and what breaks without it.
4. Distinguish between compile-time, link-time, and runtime errors when working with
   libraries.
5. Explain what `-Wl,-rpath` does and why a dynamically-linked binary needs it (or
   an equivalent) but a statically-linked one doesn't.
6. Separate public headers from private implementation.

---

## Directory Structure You Must Produce

```
your-repo/
├── include/
│   ├── Graph.h
│   └── PathFinder.h
├── src/
│   ├── Graph.cpp
│   └── PathFinder.cpp
├── lib/                    ← created by your Makefile
│   ├── libgraph.a
│   └── libgraph.so
├── data/                   ← provided, don't modify
│   ├── graph1.txt
│   └── graph2.txt
└── Makefile
```

---

## What Your Library Contains

### Graph (in `include/Graph.h`, implemented in `src/Graph.cpp`)

A weighted directed graph with `int` vertex labels (0 to N-1) and `double` edge weights.
Internally, use an adjacency list — a `std::vector<std::vector<Edge>>` where `Edge`
is a struct holding a destination vertex and a weight.

**Public interface:**

```cpp
struct Edge {
    int destination;
    double weight;
};

class Graph {
public:
    // Construct a graph with n vertices (labeled 0 to n-1), no edges.
    explicit Graph(int n);

    // Add a directed edge from src to dst with the given weight.
    // If src or dst is out of range, do nothing.
    void addEdge(int src, int dst, double weight);

    // Return the number of vertices.
    int getVertexCount() const;

    // Return the adjacency list (outgoing edges) for the given vertex.
    // If vertex is out of range, return an empty vector.
    const std::vector<Edge>& getNeighbors(int vertex) const;

    // Load a graph from a file. Format described below.
    // Returns the constructed Graph.
    static Graph loadFromFile(const std::string& filename);

    // Two graphs are equal if they have the same vertex count and
    // the same set of edges (same src, dst, weight triples).
    // Edge order within each adjacency list does not matter.
    bool operator==(const Graph& other) const;
    bool operator!=(const Graph& other) const;

    // Remove all directed edges from src to dst.
    // If there are multiple edges from src to dst (same pair, different weights),
    // remove all of them. Edges from src to other vertices are not affected.
    // If src or dst is out of range, do nothing.
    void removeEdge(int src, int dst);

    // Remove the vertex at the given index.
    // All edges to and from this vertex are removed.
    // All vertices with index greater than v are shifted down by 1.
    // All edge destinations throughout the graph are updated to reflect
    // the new indices. If v is out of range, do nothing.
    //
    // Example: graph has vertices {0, 1, 2, 3} with edges 0->1, 0->2, 2->3.
    // After removeVertex(1): vertices are {0, 1, 2} (old 2 is now 1, old 3 is now 2).
    // Edges become: 0->1 (was 0->2, destination shifted), 1->2 (was 2->3, both shifted).
    // The original edge 0->1 is gone because vertex 1 was deleted.
    void removeVertex(int v);

    // Merge two graphs. The result contains all vertices from lhs followed
    // by all vertices from rhs. Edges from lhs are preserved with their
    // original indices. Edges from rhs have their source and destination
    // indices shifted by lhs.getVertexCount().
    //
    // Example: g1 has 3 vertices with edge 0->1, g2 has 2 vertices with edge 0->1.
    // g1 + g2 has 5 vertices. g1's edge 0->1 stays 0->1. g2's edge 0->1 becomes 3->4.
    friend Graph operator+(const Graph& lhs, const Graph& rhs);

    // Print adjacency list to stream.
    // Format (one line per vertex that has outgoing edges):
    //   0: -> 1 (3.50) -> 3 (7.00)
    //   1: -> 2 (1.20)
    //   3: -> 0 (2.00)
    // Vertices with no outgoing edges are not printed.
    // Weights are printed with 2 decimal places.
    friend std::ostream& operator<<(std::ostream& os, const Graph& graph);

private:
    // Up to you.
};
```

**File format** (`data/graph1.txt`):

```
5
0 1 3.50
0 3 7.00
1 2 1.20
2 4 2.80
3 1 1.00
3 4 10.00
4 2 0.50
```

First line: number of vertices. Each subsequent line: `source destination weight`.
Whitespace-separated. No header row. If the file can't be opened, return a graph
with 0 vertices.

### PathFinder (in `include/PathFinder.h`, implemented in `src/PathFinder.cpp`)

An abstract base class with two concrete strategies.

```cpp
struct PathResult {
    std::vector<int> path;   // vertex sequence from source to destination (inclusive)
    double total_cost;        // sum of edge weights along the path
                              // -1.0 if no path exists

    bool found() const;       // returns true if path is non-empty
};

class PathFinder {
public:
    virtual ~PathFinder() = default;
    virtual PathResult findPath(const Graph& graph, int source, int destination) const = 0;
};

class BFSPathFinder : public PathFinder {
public:
    // Finds path with fewest edges (ignores weights for routing decisions).
    // total_cost is still the sum of weights along the chosen path.
    PathResult findPath(const Graph& graph, int source, int destination) const override;
};

class DijkstraPathFinder : public PathFinder {
public:
    // Finds path with minimum total weight.
    PathResult findPath(const Graph& graph, int source, int destination) const override;
};

// Named functor for Dijkstra's min-heap.
// Compares std::pair<double, int> — returns true if first has HIGHER cost.
struct CostCompare {
    bool operator()(const std::pair<double, int>& a,
                    const std::pair<double, int>& b) const;
};
```

If source == destination, return a path containing just that vertex with total_cost 0.0.
If no path exists, return an empty path with total_cost -1.0.
If source or destination is out of range, return an empty path with total_cost -1.0.

---

## Building Your Library

Your `Makefile` must support these targets:

```bash
make              # builds both libgraph.a and libgraph.so in lib/
make static       # builds only lib/libgraph.a
make shared       # builds only lib/libgraph.so
make clean        # removes lib/, build/, and all generated files
```

**Compile flags for all builds:** `-std=c++17 -Wall -Wextra -Werror`

Don't add `-fsanitize=address` to library builds — the sanitizer in a shared library
creates complications. It will be added during testing.

You need to figure out:

- What `-fPIC` does and why shared libraries need it
- What `ar rcs` does
- What `g++ -shared` does
- Why static and shared builds need different `.o` files and how to manage that
- How to create output directories from your Makefile

`man ar`, `man g++`, and `man ld` are your starting points.

---

## Testing Your Code

No test cases are provided. You are responsible for writing your own test program
that links against your library and verifies correctness.

Write a `main.cpp` or `test.cpp` that creates graphs, adds and removes edges and
vertices, merges graphs, runs BFS and Dijkstra, and checks results. Test edge cases:

- Out-of-range indices for addEdge, removeEdge, removeVertex, getNeighbors
- removeVertex on the first vertex (index 0) — everything shifts
- removeVertex on the last vertex — nothing shifts but edges to it disappear
- removeVertex followed by pathfinding on the mutated graph
- operator+ with an empty graph (0 vertices) on either side
- operator+ followed by pathfinding — no path should exist between the two halves
  unless you manually add a connecting edge
- Graphs where BFS and Dijkstra return different paths (the provided `data/graph2.txt`
  is designed for this — BFS finds a direct expensive edge, Dijkstra finds a longer
  but cheaper path)
- loadFromFile with a non-existent filename
- operator== on graphs with same edges inserted in different order
- Single-vertex graph, empty graph

The grading autograder uses a hidden test suite with 80 tests covering every method,
every operator, and every edge case described above. If you understand the spec,
you can write tests that cover the same ground.


The grading process: I run `make` in your repo to build your library. Then I compile
and run a hidden test suite against both your `.a` and your `.so`. If either
library doesn't build, those tests score zero.


