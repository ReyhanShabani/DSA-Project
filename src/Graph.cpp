#include "Graph.hpp"
#include <iostream>

bool Graph::addNode(int number) {
    if (nodes_.find(number) != nullptr)
        return false;

    Node* node = new Node(number);
    nodes_.insert(node);
    allNodes_.pushBack(node);

    if (start_ == nullptr)
        start_ = node;

    return true;
}

bool Graph::addEdge(int a, int b, int cost) {
    Node* u = nodes_.find(a);
    Node* v = nodes_.find(b);

    if (u == nullptr || v == nullptr || u == v || cost < 0)
        return false;

    for (auto* p = u->edges.head(); p != nullptr; p = p->next) {
        if (p->value.target == v)
            return false;
    }

    u->edges.pushBack(Edge{v, cost, false});
    v->edges.pushBack(Edge{u, cost, false});
    invalidateDijkstraCache();
    return true;
}

bool Graph::updateEdge(int /*a*/, int /*b*/, int /*cost*/) {
    // TODO: keep open/closed state; invalidate cache on real change.
    return false;
}

bool Graph::closeEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::openEdge(int /*a*/, int /*b*/) {
    // TODO: keep cost; invalidate cache on real change.
    return false;
}

bool Graph::hasNode(int number) const {
    return nodes_.find(number) != nullptr;
}

void Graph::printDfsOrder() {
    if (start_ != nullptr)
        dfs(start_);
    std::cout << '\n';

    for (auto* p = visitedNodes_.head(); p != nullptr; p = p->next)
        p->value->visited = false;
    visitedNodes_.clear();
}

void Graph::printFairMeetingNodes(const DynamicList<int>& /*participants*/) {
    // TODO: skip cafes unreachable for anyone; print all best cafes
    // in ascending order (ties within kScoreTolerance), else "None".
    // Use cached distances when the version matches.
}

void Graph::setFairMode() {
    // TODO
}

bool Graph::setWeightedMode(double /*alpha*/) {
    // TODO: alpha must be in [0, 1].
    return false;
}

void Graph::invalidateDijkstraCache() {
    ++graphVersion_;
}

void Graph::dfs(Node* node) {
    node->visited = true;
    visitedNodes_.pushBack(node);

    if (node != start_)
        std::cout << ' ';
    std::cout << node->number;

    for (auto* p = node->edges.head(); p != nullptr; p = p->next) {
        if (!p->value.closed && !p->value.target->visited)
            dfs(p->value.target);
    }
}

void Graph::computeDijkstra(Node* source) {
    if (source->dijkstraCacheVersion == graphVersion_)
        return;

    for (auto* p = allNodes_.head(); p != nullptr; p = p->next) {
        p->value->tentativeDistance = kInfinity;
        p->value->settled = false;
    }
    source->tentativeDistance = 0;

    while (true) {
        Node* closest = nullptr;

        for (auto* p = allNodes_.head(); p != nullptr; p = p->next) {
            Node* node = p->value;
            if (!node->settled && node->tentativeDistance != kInfinity &&
                (closest == nullptr ||
                 node->tentativeDistance < closest->tentativeDistance)) {
                closest = node;
            }
        }

        if (closest == nullptr)
            break;

        closest->settled = true;

        for (auto* p = closest->edges.head(); p != nullptr; p = p->next) {
            const Edge& edge = p->value;
            Node* target = edge.target;
            if (edge.closed || target->settled)
                continue;

            if (closest->tentativeDistance > kInfinity - edge.cost)
                continue;

            long long distance = closest->tentativeDistance + edge.cost;
            if (distance < target->tentativeDistance)
                target->tentativeDistance = distance;
        }
    }

    source->dijkstraResults.clear();
    for (auto* p = allNodes_.head(); p != nullptr; p = p->next) {
        Node* node = p->value;
        if (node->tentativeDistance != kInfinity) {
            source->dijkstraResults.pushBack(
                DijkstraResult{node->number, node->tentativeDistance});
        }
    }
    source->dijkstraCacheVersion = graphVersion_;
}

long long Graph::distanceFrom(Node* source, int destination) {
    if (source == nullptr)
        return kInfinity;

    computeDijkstra(source);
    for (auto* p = source->dijkstraResults.head(); p != nullptr; p = p->next) {
        if (p->value.destination == destination)
            return p->value.distance;
    }
    return kInfinity;
}
