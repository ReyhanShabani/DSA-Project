#include "Graph.hpp"
#include <iostream>
#include <cmath>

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

void Graph::printFairMeetingNodes(const DynamicList<int>& participants) {
    if (participants.isEmpty()) {
        std::cout << "None\n";
        return;
    }

    // Resolve each participant once and refresh only stale source caches.
    // Keep duplicate sources: each list entry represents a separate person.
    DynamicList<Node*> sources;
    for (auto* p = participants.head(); p != nullptr; p = p->next) {
        Node* source = nodes_.find(p->value);
        if (source == nullptr) {
            std::cout << "None\n";
            return;
        }
        computeDijkstra(source);
        sources.pushBack(source);
    }

    struct CafeScore {
        int number;
        long double score;
    };

    DynamicList<CafeScore> scores;
    long double bestScore = std::numeric_limits<long double>::infinity();

    for (auto* c = allNodes_.head(); c != nullptr; c = c->next) {
        DynamicList<long long> distances;
        long double totalDistance = 0;
        bool reachable = true;

        for (auto* p = sources.head(); p != nullptr; p = p->next) {
            long long distance = cachedDistance(p->value, c->value->number);
            if (distance == kInfinity) {
                reachable = false;
                break;
            }
            distances.pushBack(distance);
            totalDistance += distance;
        }

        if (!reachable)
            continue;

        long double differenceSum = 0;
        for (auto* i = distances.head(); i != nullptr; i = i->next) {
            for (auto* j = i->next; j != nullptr; j = j->next) {
                long long a = i->value;
                long long b = j->value;
                differenceSum += (a >= b ? a - b : b - a);
            }
        }

        long double n = distances.size();
        long double fairScore = 0;
        if (n > 1)
            fairScore = differenceSum / (n * (n - 1) / 2);

        long double averageDistance = totalDistance / n;
        long double alpha = alpha_;
        long double score = alpha * fairScore +
                            (1 - alpha) * averageDistance;

        scores.pushBack(CafeScore{c->value->number, score});
        if (score < bestScore)
            bestScore = score;
    }

    if (scores.isEmpty()) {
        std::cout << "None\n";
        return;
    }

    DynamicList<int> winners;
    for (auto* p = scores.head(); p != nullptr; p = p->next) {
        long double scale = std::fabs(p->value.score);
        if (std::fabs(bestScore) > scale)
            scale = std::fabs(bestScore);
        if (scale < 1.0L)
            scale = 1.0L;

        long double roundingError =
            8 * std::numeric_limits<long double>::epsilon() * scale;

        if (std::fabs(p->value.score - bestScore) <=
            kScoreTolerance + roundingError)
            winners.pushBack(p->value.number);
    }

    // Sort the winning cafe numbers using the linked list itself.
    for (auto* i = winners.head(); i != nullptr; i = i->next) {
        auto* smallest = i;
        for (auto* j = i->next; j != nullptr; j = j->next) {
            if (j->value < smallest->value)
                smallest = j;
        }
        int temp = i->value;
        i->value = smallest->value;
        smallest->value = temp;
    }

    for (auto* p = winners.head(); p != nullptr; p = p->next) {
        if (p != winners.head())
            std::cout << ' ';
        std::cout << p->value;
    }
    std::cout << '\n';
}

void Graph::setFairMode() {
    alpha_ = 1.0L;
}

bool Graph::setWeightedMode(long double alpha) {
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0)
        return false;

    alpha_ = alpha;
    return true;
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
    return cachedDistance(source, destination);
}

long long Graph::cachedDistance(const Node* source, int destination) const {
    if (source == nullptr || source->dijkstraCacheVersion != graphVersion_)
        return kInfinity;

    for (auto* p = source->dijkstraResults.head(); p != nullptr; p = p->next) {
        if (p->value.destination == destination)
            return p->value.distance;
    }
    return kInfinity;
}
