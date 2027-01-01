#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "HashTable.hpp"
#include <limits>

// Mutators return false on invalid input and leave the graph unchanged.
class Graph {
public:
    bool addNode(int number);
    bool addEdge(int a, int b, int cost);
    bool updateEdge(int a, int b, int cost);
    bool closeEdge(int a, int b);
    bool openEdge(int a, int b);
    // TODO: declare removeEdge.

    bool hasNode(int number) const;

    void printDfsOrder();
    void printFairMeetingNodes(const DynamicList<int>& participants);

    void setFairMode();
    bool setWeightedMode(long double alpha);

private:
    HashTable nodes_;
    Node* start_ = nullptr;

    long double alpha_ = 1.0L;     // 1.0 = fair mode
    int graphVersion_ = 0;

    static constexpr long double kScoreTolerance = 1e-6L;

    void dfs(Node* node);
    void invalidateDijkstraCache();

    static constexpr long long kInfinity = std::numeric_limits<long long>::max();
    void computeDijkstra(Node* source);
    long long distanceFrom(Node* source, int destination);
    long long cachedDistance(const Node* source, int destination) const;

    DynamicList<Node*> allNodes_;
    DynamicList<Node*> visitedNodes_;
};

#endif