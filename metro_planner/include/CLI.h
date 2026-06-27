#pragma once
#include "Graph.h"
#include <string>

class CLI {
public:
    explicit CLI(Graph& graph);
    void run();

private:
    Graph& graph;

    void showWelcome() const;
    void showMainMenu() const;
    void handleRouteQuery();
    void handleListStations();
    void handleListLines();
    void handleStationInfo();
    void printPath(const PathResult& result, const std::string& algorithm) const;

    // Input helpers
    int promptStation(const std::string& prompt) const;
    std::string toLower(const std::string& s) const;
    void clearScreen() const;
    void pressEnterToContinue() const;
};
