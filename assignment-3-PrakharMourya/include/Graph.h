#ifndef GRAPH_H
#define GRAPH_H

#include <iosfwd>
#include <string>
#include <vector>

struct Edge {
    int destination;
    double weight;
};

class Graph {
public:
    explicit Graph(int n = 0);

    void addEdge(int src, int dst, double weight);
    int getVertexCount() const;
    const std::vector<Edge>& getNeighbors(int vertex) const;
    static Graph loadFromFile(const std::string& filename);
    bool operator==(const Graph& other) const;
    bool operator!=(const Graph& other) const;
    void removeEdge(int src, int dst);
    void removeVertex(int v);

    friend Graph operator+(const Graph& lhs, const Graph& rhs);
    friend std::ostream& operator<<(std::ostream& os, const Graph& graph);

private:
    std::vector<std::vector<Edge>> adjacency_;
};

#endif
