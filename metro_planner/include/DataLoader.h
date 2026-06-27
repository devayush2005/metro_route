#pragma once
#include "Graph.h"

class DataLoader {
public:
    // Loads all 50 stations and their connections into the graph
    static void loadMetroNetwork(Graph& graph);

private:
    static void loadStations(Graph& graph);
    static void loadEdges(Graph& graph);
};
