#pragma once
#include "Station.h"
#include <vector>
#include <unordered_map>
#include <string>

struct PathResult {
    std::vector<int> path;      // station IDs in order
    int totalTime;              // total travel time (minutes)
    int stopCount;              // number of stops
    bool found;

    PathResult() : totalTime(0), stopCount(0), found(false) {}
};

class Graph {
public:
    Graph();

    // Station management
    void addStation(const Station& station);
    void addEdge(int fromId, int toId, int weight);  // bidirectional
    bool hasStation(int id) const;
    const Station& getStation(int id) const;
    int getStationCount() const;
    int findStationByName(const std::string& name) const;  // -1 if not found

    // Algorithms
    PathResult bfsShortestPath(int srcId, int destId);      // unweighted (fewest stops)
    PathResult dijkstraShortestPath(int srcId, int destId); // weighted (fastest time)

    // Display helpers
    void printAllStations() const;
    void printStationsByLine(const std::string& line) const;
    std::vector<std::string> getLines() const;

private:
    std::vector<Station> stations;
    std::vector<std::vector<Edge>> adjList;
    std::unordered_map<std::string, int> nameToId;  // lowercase name -> id
    std::unordered_map<int, int> idToIndex;          // station id -> vector index

    int indexOf(int id) const;
};
