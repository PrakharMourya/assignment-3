#include "Graph.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <ostream>
#include <tuple>

Graph::Graph(int n) : adjacency_(n > 0 ? static_cast<std::size_t>(n) : 0) {
}

void Graph::addEdge(int src, int dst, double weight) {
    if (src < 0 || dst < 0 || src >= getVertexCount() || dst >= getVertexCount()) {
        return;
    }

    adjacency_[static_cast<std::size_t>(src)].push_back({dst, weight});
}

int Graph::getVertexCount() const {
    return static_cast<int>(adjacency_.size());
}

const std::vector<Edge>& Graph::getNeighbors(int vertex) const {
    static const std::vector<Edge> empty;

    if (vertex < 0 || vertex >= getVertexCount()) {
        return empty;
    }

    return adjacency_[static_cast<std::size_t>(vertex)];
}

Graph Graph::loadFromFile(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) {
        return Graph(0);
    }

    int vertexCount = 0;
    if (!(input >> vertexCount) || vertexCount < 0) {
        return Graph(0);
    }

    Graph graph(vertexCount);
    int src = 0;
    int dst = 0;
    double weight = 0.0;
    while (input >> src >> dst >> weight) {
        graph.addEdge(src, dst, weight);
    }

    return graph;
}

bool Graph::operator==(const Graph& other) const {
    if (adjacency_.size() != other.adjacency_.size()) {
        return false;
    }

    for (std::size_t i = 0; i < adjacency_.size(); ++i) {
        std::vector<std::tuple<int, double>> left;
        std::vector<std::tuple<int, double>> right;

        left.reserve(adjacency_[i].size());
        right.reserve(other.adjacency_[i].size());

        for (const Edge& edge : adjacency_[i]) {
            left.emplace_back(edge.destination, edge.weight);
        }
        for (const Edge& edge : other.adjacency_[i]) {
            right.emplace_back(edge.destination, edge.weight);
        }

        std::sort(left.begin(), left.end());
        std::sort(right.begin(), right.end());

        if (left != right) {
            return false;
        }
    }

    return true;
}

bool Graph::operator!=(const Graph& other) const {
    return !(*this == other);
}

void Graph::removeEdge(int src, int dst) {
    if (src < 0 || dst < 0 || src >= getVertexCount() || dst >= getVertexCount()) {
        return;
    }

    std::vector<Edge>& neighbors = adjacency_[static_cast<std::size_t>(src)];
    neighbors.erase(
        std::remove_if(neighbors.begin(), neighbors.end(), [dst](const Edge& edge) {
            return edge.destination == dst;
        }),
        neighbors.end());
}

void Graph::removeVertex(int v) {
    if (v < 0 || v >= getVertexCount()) {
        return;
    }

    adjacency_.erase(adjacency_.begin() + v);

    for (std::vector<Edge>& neighbors : adjacency_) {
        neighbors.erase(
            std::remove_if(neighbors.begin(), neighbors.end(), [v](const Edge& edge) {
                return edge.destination == v;
            }),
            neighbors.end());

        for (Edge& edge : neighbors) {
            if (edge.destination > v) {
                --edge.destination;
            }
        }
    }
}

Graph operator+(const Graph& lhs, const Graph& rhs) {
    Graph result(lhs.getVertexCount() + rhs.getVertexCount());

    for (int src = 0; src < lhs.getVertexCount(); ++src) {
        for (const Edge& edge : lhs.getNeighbors(src)) {
            result.addEdge(src, edge.destination, edge.weight);
        }
    }

    const int offset = lhs.getVertexCount();
    for (int src = 0; src < rhs.getVertexCount(); ++src) {
        for (const Edge& edge : rhs.getNeighbors(src)) {
            result.addEdge(src + offset, edge.destination + offset, edge.weight);
        }
    }

    return result;
}

std::ostream& operator<<(std::ostream& os, const Graph& graph) {
    std::streamsize previousPrecision = os.precision();
    std::ios::fmtflags previousFlags = os.flags();

    os << std::fixed << std::setprecision(2);
    for (int vertex = 0; vertex < graph.getVertexCount(); ++vertex) {
        const std::vector<Edge>& neighbors = graph.getNeighbors(vertex);
        if (neighbors.empty()) {
            continue;
        }

        os << vertex << ":";
        for (const Edge& edge : neighbors) {
            os << " -> " << edge.destination << " (" << edge.weight << ")";
        }
        os << '\n';
    }

    os.flags(previousFlags);
    os.precision(previousPrecision);
    return os;
}
