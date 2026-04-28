#include "PathFinder.h"

#include <algorithm>
#include <limits>
#include <queue>

bool PathResult::found() const {
    return !path.empty();
}

namespace {
PathResult noPath() {
    return {{}, -1.0};
}

PathResult buildPath(int source, int destination, const std::vector<int>& previous, const std::vector<double>& edgeCost) {
    std::vector<int> path;
    double totalCost = 0.0;

    for (int current = destination; current != -1; current = previous[static_cast<std::size_t>(current)]) {
        path.push_back(current);
        if (current != source) {
            totalCost += edgeCost[static_cast<std::size_t>(current)];
        }
    }

    std::reverse(path.begin(), path.end());
    return {path, totalCost};
}
}

PathResult BFSPathFinder::findPath(const Graph& graph, int source, int destination) const {
    const int vertexCount = graph.getVertexCount();
    if (source < 0 || destination < 0 || source >= vertexCount || destination >= vertexCount) {
        return noPath();
    }
    if (source == destination) {
        return {{source}, 0.0};
    }

    std::vector<bool> visited(static_cast<std::size_t>(vertexCount), false);
    std::vector<int> previous(static_cast<std::size_t>(vertexCount), -1);
    std::vector<double> edgeCost(static_cast<std::size_t>(vertexCount), 0.0);
    std::queue<int> toVisit;

    visited[static_cast<std::size_t>(source)] = true;
    toVisit.push(source);

    while (!toVisit.empty()) {
        int current = toVisit.front();
        toVisit.pop();

        for (const Edge& edge : graph.getNeighbors(current)) {
            const std::size_t destinationIndex = static_cast<std::size_t>(edge.destination);
            if (visited[destinationIndex]) {
                continue;
            }

            visited[destinationIndex] = true;
            previous[destinationIndex] = current;
            edgeCost[destinationIndex] = edge.weight;

            if (edge.destination == destination) {
                return buildPath(source, destination, previous, edgeCost);
            }

            toVisit.push(edge.destination);
        }
    }

    return noPath();
}

PathResult DijkstraPathFinder::findPath(const Graph& graph, int source, int destination) const {
    const int vertexCount = graph.getVertexCount();
    if (source < 0 || destination < 0 || source >= vertexCount || destination >= vertexCount) {
        return noPath();
    }
    if (source == destination) {
        return {{source}, 0.0};
    }

    const double infinity = std::numeric_limits<double>::infinity();
    std::vector<double> distance(static_cast<std::size_t>(vertexCount), infinity);
    std::vector<int> previous(static_cast<std::size_t>(vertexCount), -1);
    std::vector<double> edgeCost(static_cast<std::size_t>(vertexCount), 0.0);
    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, CostCompare> frontier;

    distance[static_cast<std::size_t>(source)] = 0.0;
    frontier.push({0.0, source});

    while (!frontier.empty()) {
        const std::pair<double, int> current = frontier.top();
        frontier.pop();

        const double currentCost = current.first;
        const int currentVertex = current.second;
        if (currentCost > distance[static_cast<std::size_t>(currentVertex)]) {
            continue;
        }
        if (currentVertex == destination) {
            break;
        }

        for (const Edge& edge : graph.getNeighbors(currentVertex)) {
            const double nextCost = currentCost + edge.weight;
            const std::size_t destinationIndex = static_cast<std::size_t>(edge.destination);
            if (nextCost >= distance[destinationIndex]) {
                continue;
            }

            distance[destinationIndex] = nextCost;
            previous[destinationIndex] = currentVertex;
            edgeCost[destinationIndex] = edge.weight;
            frontier.push({nextCost, edge.destination});
        }
    }

    if (distance[static_cast<std::size_t>(destination)] == infinity) {
        return noPath();
    }

    return buildPath(source, destination, previous, edgeCost);
}

bool CostCompare::operator()(const std::pair<double, int>& a, const std::pair<double, int>& b) const {
    return a.first > b.first;
}
