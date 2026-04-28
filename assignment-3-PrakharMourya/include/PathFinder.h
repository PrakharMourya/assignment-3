#ifndef PATHFINDER_H
#define PATHFINDER_H

#include "Graph.h"

#include <utility>
#include <vector>

struct PathResult {
    std::vector<int> path;
    double total_cost;

    bool found() const;
};

class PathFinder {
public:
    virtual ~PathFinder() = default;
    virtual PathResult findPath(const Graph& graph, int source, int destination) const = 0;
};

class BFSPathFinder : public PathFinder {
public:
    PathResult findPath(const Graph& graph, int source, int destination) const override;
};

class DijkstraPathFinder : public PathFinder {
public:
    PathResult findPath(const Graph& graph, int source, int destination) const override;
};

struct CostCompare {
    bool operator()(const std::pair<double, int>& a, const std::pair<double, int>& b) const;
};

#endif
