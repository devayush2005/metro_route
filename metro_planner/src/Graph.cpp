#include "Graph.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <set>

Graph::Graph() {}

void Graph::addStation(const Station& station) {
    int idx = (int)stations.size();
    stations.push_back(station);
    adjList.push_back({});
    idToIndex[station.id] = idx;

    // Store lowercase name for case-insensitive lookup
    std::string lower = station.name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    nameToId[lower] = station.id;
}

void Graph::addEdge(int fromId, int toId, int weight) {
    int fi = indexOf(fromId);
    int ti = indexOf(toId);
    adjList[fi].push_back(Edge(toId, weight));
    adjList[ti].push_back(Edge(fromId, weight));
}

bool Graph::hasStation(int id) const {
    return idToIndex.count(id) > 0;
}

const Station& Graph::getStation(int id) const {
    return stations[indexOf(id)];
}

int Graph::getStationCount() const {
    return (int)stations.size();
}

int Graph::findStationByName(const std::string& name) const {
    std::string lower = name;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    auto it = nameToId.find(lower);
    if (it == nameToId.end()) return -1;
    return it->second;
}

int Graph::indexOf(int id) const {
    auto it = idToIndex.find(id);
    if (it == idToIndex.end())
        throw std::runtime_error("Station ID not found: " + std::to_string(id));
    return it->second;
}

// BFS: fewest stops (unweighted)
PathResult Graph::bfsShortestPath(int srcId, int destId) {
    PathResult result;
    if (srcId == destId) {
        result.found = true;
        result.path.push_back(srcId);
        return result;
    }

    int n = (int)stations.size();
    std::vector<bool> visited(n, false);
    std::vector<int> parent(n, -1);

    std::queue<int> q;
    int srcIdx = indexOf(srcId);
    visited[srcIdx] = true;
    q.push(srcId);

    while (!q.empty()) {
        int curId = q.front(); q.pop();
        int curIdx = indexOf(curId);

        if (curId == destId) {
            // Reconstruct path
            for (int at = destId; at != -1; ) {
                result.path.push_back(at);
                int atIdx = indexOf(at);
                int parId = parent[atIdx];
                at = parId;
            }
            std::reverse(result.path.begin(), result.path.end());
            result.stopCount = (int)result.path.size() - 1;
            // Calculate total time along BFS path
            result.totalTime = 0;
            for (int i = 0; i + 1 < (int)result.path.size(); i++) {
                int fromIdx = indexOf(result.path[i]);
                for (auto& e : adjList[fromIdx]) {
                    if (e.to == result.path[i+1]) {
                        result.totalTime += e.weight;
                        break;
                    }
                }
            }
            result.found = true;
            return result;
        }

        for (auto& edge : adjList[curIdx]) {
            int nbrIdx = indexOf(edge.to);
            if (!visited[nbrIdx]) {
                visited[nbrIdx] = true;
                parent[nbrIdx] = curId;
                q.push(edge.to);
            }
        }
    }
    return result; // not found
}

// Dijkstra: shortest travel time (weighted)
PathResult Graph::dijkstraShortestPath(int srcId, int destId) {
    PathResult result;
    if (srcId == destId) {
        result.found = true;
        result.path.push_back(srcId);
        return result;
    }

    int n = (int)stations.size();
    const int INF = std::numeric_limits<int>::max();
    std::vector<int> dist(n, INF);
    std::vector<int> parent(n, -1);

    // min-heap: (distance, stationId)
    std::priority_queue<std::pair<int,int>,
                        std::vector<std::pair<int,int>>,
                        std::greater<>> pq;

    int srcIdx = indexOf(srcId);
    dist[srcIdx] = 0;
    pq.push({0, srcId});

    while (!pq.empty()) {
        auto [d, curId] = pq.top(); pq.pop();
        int curIdx = indexOf(curId);

        if (d > dist[curIdx]) continue; // stale entry

        if (curId == destId) break;

        for (auto& edge : adjList[curIdx]) {
            int nbrIdx = indexOf(edge.to);
            int newDist = dist[curIdx] + edge.weight;
            if (newDist < dist[nbrIdx]) {
                dist[nbrIdx] = newDist;
                parent[nbrIdx] = curId;
                pq.push({newDist, edge.to});
            }
        }
    }

    int destIdx = indexOf(destId);
    if (dist[destIdx] == INF) return result; // not reachable

    // Reconstruct path
    for (int at = destId; at != -1; ) {
        result.path.push_back(at);
        int atIdx = indexOf(at);
        at = parent[atIdx];
    }
    std::reverse(result.path.begin(), result.path.end());
    result.totalTime = dist[destIdx];
    result.stopCount = (int)result.path.size() - 1;
    result.found = true;
    return result;
}

void Graph::printAllStations() const {
    std::cout << "\n  ID  | Station Name                  | Line         | Interchange\n";
    std::cout << "  ----|-------------------------------|--------------|------------\n";
    for (auto& s : stations) {
        std::cout << "  " << std::setw(3) << s.id << " | "
                  << std::left << std::setw(29) << s.name << " | "
                  << std::setw(12) << s.line << " | "
                  << (s.isInterchange ? "YES" : "-") << "\n";
    }
}

void Graph::printStationsByLine(const std::string& line) const {
    std::cout << "\n  Stations on " << line << " Line:\n";
    std::cout << "  "; std::cout.width(40); std::cout.fill('-'); std::cout << "-\n"; std::cout.fill(' ');
    for (auto& s : stations) {
        if (s.line == line) {
            std::cout << "  [" << std::setw(2) << s.id << "] " << s.name;
            if (s.isInterchange) std::cout << " *";
            std::cout << "\n";
        }
    }
    std::cout << "  (* = interchange station)\n";
}

std::vector<std::string> Graph::getLines() const {
    std::set<std::string> lineSet;
    for (auto& s : stations) lineSet.insert(s.line);
    return std::vector<std::string>(lineSet.begin(), lineSet.end());
}
