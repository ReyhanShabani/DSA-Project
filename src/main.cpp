#include <iostream>
#include <string>
#include <sstream>

#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

static bool readInteger(std::istringstream& input, int& number) {
    std::string token;
    if (!(input >> token))
        return false;

    std::istringstream value(token);
    return (value >> number) && value.eof();
}

static bool readDouble(std::istringstream& input, long double& number) {
    std::string token;
    if (!(input >> token))
        return false;

    std::istringstream value(token);
    return (value >> number) && value.eof();
}

static bool noExtraArguments(std::istringstream& input) {
    std::string extra;
    return !(input >> extra);
}

static bool readInitialGraph(Graph& graph) {
    std::string line;
    int nodeCount = 0;
    int edgeCount = 0;

    if (!std::getline(std::cin, line)) {
        std::cerr << "Error: missing graph size.\n";
        return false;
    }

    std::istringstream counts(line);
    if (!readInteger(counts, nodeCount) ||
        !readInteger(counts, edgeCount) ||
        !noExtraArguments(counts) ||
        nodeCount < 0 || edgeCount < 0 ||
        (nodeCount == 0 && edgeCount != 0)) {
        std::cerr << "Error: invalid graph size.\n";
        return false;
    }

    if (nodeCount > 0) {
        if (!std::getline(std::cin, line)) {
            std::cerr << "Error: missing cafe numbers.\n";
            return false;
        }

        std::istringstream numbers(line);
        for (int i = 0; i < nodeCount; ++i) {
            int number = 0;
            if (!readInteger(numbers, number) || !graph.addNode(number)) {
                std::cerr << "Error: invalid or duplicate cafe number.\n";
                return false;
            }
        }

        if (!noExtraArguments(numbers)) {
            std::cerr << "Error: extra cafe numbers.\n";
            return false;
        }
    }

    for (int i = 0; i < edgeCount; ++i) {
        if (!std::getline(std::cin, line)) {
            std::cerr << "Error: missing street.\n";
            return false;
        }

        std::istringstream street(line);
        int a = 0, b = 0, cost = 0;
        if (!readInteger(street, a) ||
            !readInteger(street, b) ||
            !readInteger(street, cost) ||
            !noExtraArguments(street) ||
            !graph.addEdge(a, b, cost)) {
            std::cerr << "Error: invalid street.\n";
            return false;
        }
    }

    return true;
}

int main() {
    Graph graph;
    if (!readInitialGraph(graph))
        return 1;

    DynamicList<int> participants;
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command))
            continue;

        if (command == "exit") {
            if (!noExtraArguments(input)) {
                std::cerr << "Error: invalid exit command.\n";
                continue;
            }
            break;
        } else if (command == "test") {
            if (!noExtraArguments(input)) {
                std::cerr << "Error: invalid test command.\n";
                continue;
            }
            graph.printDfsOrder();
        } else if (command == "join") {
            int node = 0;
            if (!readInteger(input, node) ||
                !noExtraArguments(input) || !graph.hasNode(node)) {
                std::cerr << "Error: invalid join command.\n";
                continue;
            }

            participants.pushBack(node);
            graph.printFairMeetingNodes(participants);
        } else if (command == "left") {
            int node = 0;
            if (!readInteger(input, node) || !noExtraArguments(input)) {
                std::cerr << "Error: invalid left command.\n";
                continue;
            }

            if (!participants.removeFirstIf([node](int number) {
                return number == node;
            })) {
                std::cerr << "Error: participant not found.\n";
                continue;
            }

            graph.printFairMeetingNodes(participants);
        } else if (command == "update") {
            int u = 0, v = 0, cost = 0;
            input >> u >> v >> cost;
            // TODO: validate parsing; on success print result.
            graph.updateEdge(u, v, cost);
        } else if (command == "close") {
            int u = 0, v = 0;
            input >> u >> v;
            // TODO
            graph.closeEdge(u, v);
        } else if (command == "open") {
            int u = 0, v = 0;
            input >> u >> v;
            // TODO
            graph.openEdge(u, v);
        } else if (command == "mode") {
            std::string mode;
            input >> mode;
            if (mode == "fair") {
                if (!noExtraArguments(input)) {
                    std::cerr << "Error: invalid fair mode.\n";
                    continue;
                }
                graph.setFairMode();
            } else if (mode == "weighted") {
                long double alpha = 0;
                if (!readDouble(input, alpha) ||
                    !noExtraArguments(input) || !graph.setWeightedMode(alpha)) {
                    std::cerr << "Error: invalid weighted mode.\n";
                    continue;
                }
            } else {
                std::cerr << "Error: unknown mode.\n";
                continue;
            }

            if (!participants.isEmpty())
                graph.printFairMeetingNodes(participants);
        } else {
            // TODO: add and remove street commands.
            std::cerr << "Error: unknown command.\n";
        }
    }
    return 0;
}
