#pragma once
#include <string>
#include <vector>

struct Station {
    int id;
    std::string name;
    std::string line;     // Metro line color/name
    bool isInterchange;   // true if connects multiple lines

    Station() : id(-1), name(""), line(""), isInterchange(false) {}
    Station(int id, std::string name, std::string line, bool interchange = false)
        : id(id), name(std::move(name)), line(std::move(line)), isInterchange(interchange) {}
};

struct Edge {
    int to;
    int weight;  // travel time in minutes

    Edge(int to, int weight) : to(to), weight(weight) {}
};
