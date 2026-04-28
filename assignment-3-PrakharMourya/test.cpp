#include "Graph.h"
#include "PathFinder.h"

#include <cassert>
#include <cmath>
#include <sstream>

namespace {
bool sameDouble(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

void testGraphBasics() {
    Graph graph(4);
    graph.addEdge(0, 1, 1.5);
    graph.addEdge(0, 2, 2.5);
    graph.addEdge(1, 3, 4.0);
    graph.addEdge(-1, 2, 5.0);
    graph.addEdge(1, 8, 5.0);

    assert(graph.getVertexCount() == 4);
    assert(graph.getNeighbors(0).size() == 2);
    assert(graph.getNeighbors(1).size() == 1);
    assert(graph.getNeighbors(2).empty());
    assert(graph.getNeighbors(-1).empty());
    assert(graph.getNeighbors(9).empty());

    Graph empty;
    assert(empty.getVertexCount() == 0);
    assert(empty.getNeighbors(0).empty());

    empty.addEdge(0, 0, 1.0);
    empty.removeEdge(0, 0);
    empty.removeVertex(0);
    assert(empty.getVertexCount() == 0);
}

void testLoadAndEquality() {
    Graph loaded = Graph::loadFromFile("data/graph1.txt");
    assert(loaded.getVertexCount() == 5);
    assert(loaded.getNeighbors(0).size() == 2);
    assert(loaded.getNeighbors(3).size() == 2);
    assert(loaded.getNeighbors(4).size() == 1);

    Graph a(3);
    a.addEdge(0, 1, 3.0);
    a.addEdge(0, 2, 1.5);
    a.addEdge(1, 2, 2.0);

    Graph b(3);
    b.addEdge(1, 2, 2.0);
    b.addEdge(0, 2, 1.5);
    b.addEdge(0, 1, 3.0);

    assert(a == b);
    assert(!(a != b));
    b.addEdge(2, 1, 9.0);
    assert(a != b);
    assert(!(a == b));
    assert(Graph::loadFromFile("does_not_exist.txt").getVertexCount() == 0);
}

void testRemoveEdgeAndVertex() {
    Graph graph(4);
    graph.addEdge(0, 1, 1.0);
    graph.addEdge(0, 1, 5.0);
    graph.addEdge(0, 2, 2.0);
    graph.addEdge(2, 3, 3.0);
    graph.addEdge(3, 1, 4.0);

    graph.removeEdge(0, 1);
    assert(graph.getNeighbors(0).size() == 1);
    assert(graph.getNeighbors(0)[0].destination == 2);

    graph.removeEdge(-1, 2);
    graph.removeEdge(2, 9);
    graph.removeEdge(3, 0);
    assert(graph.getNeighbors(3).size() == 1);

    Graph firstShift(4);
    firstShift.addEdge(0, 1, 1.0);
    firstShift.addEdge(1, 2, 2.0);
    firstShift.addEdge(2, 3, 3.0);
    firstShift.addEdge(3, 0, 4.0);
    firstShift.removeVertex(0);
    assert(firstShift.getVertexCount() == 3);
    assert(firstShift.getNeighbors(0).size() == 1);
    assert(firstShift.getNeighbors(0)[0].destination == 1);
    assert(firstShift.getNeighbors(1).size() == 1);
    assert(firstShift.getNeighbors(1)[0].destination == 2);
    assert(firstShift.getNeighbors(2).empty());

    Graph lastShift(4);
    lastShift.addEdge(0, 3, 1.0);
    lastShift.addEdge(2, 3, 2.0);
    lastShift.addEdge(3, 1, 3.0);
    lastShift.removeVertex(3);
    assert(lastShift.getVertexCount() == 3);
    assert(lastShift.getNeighbors(0).empty());
    assert(lastShift.getNeighbors(2).empty());
    lastShift.removeVertex(2);
    assert(lastShift.getVertexCount() == 2);
    assert(lastShift.getNeighbors(0).empty());

    Graph middle(4);
    middle.addEdge(0, 1, 1.0);
    middle.addEdge(0, 2, 2.0);
    middle.addEdge(2, 3, 3.0);
    middle.removeVertex(1);
    assert(middle.getVertexCount() == 3);
    assert(middle.getNeighbors(0).size() == 1);
    assert(middle.getNeighbors(0)[0].destination == 1);
    assert(middle.getNeighbors(1).size() == 1);
    assert(middle.getNeighbors(1)[0].destination == 2);

    middle.removeVertex(-1);
    middle.removeVertex(7);
    assert(middle.getVertexCount() == 3);

    Graph single(1);
    single.removeVertex(0);
    assert(single.getVertexCount() == 0);
}

void testMerge() {
    Graph left(3);
    left.addEdge(0, 1, 1.0);
    left.addEdge(1, 2, 2.0);

    Graph right(2);
    right.addEdge(0, 1, 3.0);

    Graph merged = left + right;
    assert(merged.getVertexCount() == 5);
    assert(merged.getNeighbors(0).size() == 1);
    assert(merged.getNeighbors(1).size() == 1);
    assert(merged.getNeighbors(3).size() == 1);
    assert(merged.getNeighbors(3)[0].destination == 4);
    assert(merged.getNeighbors(2).empty());
    assert(merged.getNeighbors(4).empty());

    Graph empty(0);
    assert((left + empty).getVertexCount() == 3);
    assert((empty + right).getVertexCount() == 2);
    assert((empty + empty).getVertexCount() == 0);
}

void testPrinting() {
    Graph graph(4);
    graph.addEdge(0, 1, 3.5);
    graph.addEdge(0, 3, 7.0);
    graph.addEdge(2, 0, 4.25);

    std::ostringstream output;
    output << graph;

    const std::string expected = "0: -> 1 (3.50) -> 3 (7.00)\n2: -> 0 (4.25)\n";
    assert(output.str() == expected);

    Graph empty(3);
    std::ostringstream emptyOutput;
    emptyOutput << empty;
    assert(emptyOutput.str().empty());
}

void testBfs() {
    BFSPathFinder finder;

    Graph graph = Graph::loadFromFile("data/graph2.txt");
    PathResult result = finder.findPath(graph, 0, 4);
    assert(result.found());
    assert((result.path == std::vector<int>{0, 4}));
    assert(sameDouble(result.total_cost, 50.0));

    Graph mutated(4);
    mutated.addEdge(0, 1, 1.0);
    mutated.addEdge(1, 2, 1.0);
    mutated.addEdge(2, 3, 1.0);
    mutated.removeVertex(1);
    PathResult shifted = finder.findPath(mutated, 0, 2);
    assert(shifted.found());
    assert((shifted.path == std::vector<int>{0, 1, 2}));
    assert(sameDouble(shifted.total_cost, 2.0));
    assert(shifted.path.front() == 0);
    assert(shifted.path.back() == 2);

    Graph single(1);
    PathResult self = finder.findPath(single, 0, 0);
    assert((self.path == std::vector<int>{0}));
    assert(sameDouble(self.total_cost, 0.0));

    Graph disconnected(3);
    disconnected.addEdge(0, 1, 1.0);
    PathResult none = finder.findPath(disconnected, 0, 2);
    assert(!none.found());
    assert(sameDouble(none.total_cost, -1.0));

    PathResult invalid = finder.findPath(disconnected, -1, 2);
    assert(!invalid.found());
    assert(sameDouble(invalid.total_cost, -1.0));

    PathResult invalidDestination = finder.findPath(disconnected, 0, 9);
    assert(!invalidDestination.found());
    assert(sameDouble(invalidDestination.total_cost, -1.0));

    Graph empty(0);
    PathResult emptyResult = finder.findPath(empty, 0, 0);
    assert(!emptyResult.found());
    assert(sameDouble(emptyResult.total_cost, -1.0));
}

void testDijkstra() {
    DijkstraPathFinder finder;

    Graph graph = Graph::loadFromFile("data/graph2.txt");
    PathResult result = finder.findPath(graph, 0, 4);
    assert(result.found());
    assert((result.path == std::vector<int>{0, 5, 4}));
    assert(sameDouble(result.total_cost, 5.0));
    assert(result.path.size() == 3);

    Graph mergedLeft(2);
    mergedLeft.addEdge(0, 1, 1.0);
    Graph mergedRight(2);
    mergedRight.addEdge(0, 1, 1.0);
    Graph merged = mergedLeft + mergedRight;
    PathResult none = finder.findPath(merged, 0, 3);
    assert(!none.found());
    assert(sameDouble(none.total_cost, -1.0));

    Graph weighted(5);
    weighted.addEdge(0, 1, 10.0);
    weighted.addEdge(0, 2, 1.0);
    weighted.addEdge(2, 1, 1.0);
    weighted.addEdge(1, 3, 1.0);
    weighted.addEdge(2, 3, 10.0);
    weighted.addEdge(3, 4, 2.0);
    PathResult weightedResult = finder.findPath(weighted, 0, 4);
    assert(weightedResult.found());
    assert((weightedResult.path == std::vector<int>{0, 2, 1, 3, 4}));
    assert(sameDouble(weightedResult.total_cost, 5.0));

    Graph single(1);
    PathResult self = finder.findPath(single, 0, 0);
    assert((self.path == std::vector<int>{0}));
    assert(sameDouble(self.total_cost, 0.0));

    PathResult invalid = finder.findPath(weighted, 9, 0);
    assert(!invalid.found());
    assert(sameDouble(invalid.total_cost, -1.0));
}

void testCostCompare() {
    CostCompare compare;
    assert(compare({5.0, 1}, {2.0, 2}));
    assert(!compare({2.0, 1}, {5.0, 2}));
    assert(!compare({3.0, 1}, {3.0, 2}));
}

void testPathResultFound() {
    PathResult missing{{}, -1.0};
    assert(!missing.found());

    PathResult present{{1, 2, 3}, 7.5};
    assert(present.found());
    assert(present.path.size() == 3);
    assert(sameDouble(present.total_cost, 7.5));
}

void testAdditionalEdgeCases() {
    Graph graph(5);
    graph.addEdge(0, 1, 1.0);
    graph.addEdge(1, 2, 2.0);
    graph.addEdge(2, 3, 3.0);
    graph.addEdge(3, 4, 4.0);
    graph.removeVertex(4);
    assert(graph.getVertexCount() == 4);
    assert(graph.getNeighbors(3).empty());

    graph.removeVertex(0);
    assert(graph.getVertexCount() == 3);
    assert(graph.getNeighbors(0).size() == 1);
    assert(graph.getNeighbors(0)[0].destination == 1);

    Graph sameA(2);
    sameA.addEdge(0, 1, 2.0);
    Graph sameB(2);
    sameB.addEdge(0, 1, 2.0);
    assert(sameA == sameB);

    sameB.removeEdge(0, 1);
    assert(sameA != sameB);

    BFSPathFinder bfs;
    DijkstraPathFinder dijkstra;
    Graph split = sameA + sameB;
    assert(!bfs.findPath(split, 0, 3).found());
    assert(!dijkstra.findPath(split, 0, 3).found());
}
}

int main() {
    testGraphBasics();
    testLoadAndEquality();
    testRemoveEdgeAndVertex();
    testMerge();
    testPrinting();
    testBfs();
    testDijkstra();
    testCostCompare();
    testPathResultFound();
    testAdditionalEdgeCases();
    return 0;
}
