#include "CLI.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <limits>

CLI::CLI(Graph& graph) : graph(graph) {}

void CLI::run() {
    showWelcome();
    int choice = 0;
    while (true) {
        showMainMenu();
        std::cout << "  > ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: handleRouteQuery();    break;
            case 2: handleListStations();  break;
            case 3: handleListLines();     break;
            case 4: handleStationInfo();   break;
            case 5:
                std::cout << "\n  Goodbye! Safe travels.\n\n";
                return;
            default:
                std::cout << "  Invalid choice. Please try again.\n";
        }
        pressEnterToContinue();
    }
}

void CLI::showWelcome() const {
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════╗\n";
    std::cout << "  ║         METRO ROUTE PLANNER  v1.0                ║\n";
    std::cout << "  ║   Graph Algorithms: BFS + Dijkstra               ║\n";
    std::cout << "  ║   Network: 50 Stations  |  5 Lines               ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════╝\n\n";
}

void CLI::showMainMenu() const {
    std::cout << "\n";
    std::cout << "  ┌─────────────────────────────────┐\n";
    std::cout << "  │           MAIN MENU             │\n";
    std::cout << "  ├─────────────────────────────────┤\n";
    std::cout << "  │  1. Find Route                  │\n";
    std::cout << "  │  2. List All Stations           │\n";
    std::cout << "  │  3. Browse by Line              │\n";
    std::cout << "  │  4. Station Info                │\n";
    std::cout << "  │  5. Exit                        │\n";
    std::cout << "  └─────────────────────────────────┘\n";
}

void CLI::handleRouteQuery() {
    std::cout << "\n  ── FIND ROUTE ──────────────────────────────────────\n";
    int srcId = promptStation("  Enter SOURCE station");
    if (srcId == -1) return;
    int destId = promptStation("  Enter DESTINATION station");
    if (destId == -1) return;

    if (srcId == destId) {
        std::cout << "\n  Source and destination are the same station.\n";
        return;
    }

    std::cout << "\n  Computing routes...\n";

    // Time the algorithms
    auto t1 = std::chrono::high_resolution_clock::now();
    PathResult bfsResult = graph.bfsShortestPath(srcId, destId);
    auto t2 = std::chrono::high_resolution_clock::now();
    PathResult dijkResult = graph.dijkstraShortestPath(srcId, destId);
    auto t3 = std::chrono::high_resolution_clock::now();

    double bfsMs = std::chrono::duration<double, std::milli>(t2 - t1).count();
    double dijkMs = std::chrono::duration<double, std::milli>(t3 - t2).count();

    if (!bfsResult.found && !dijkResult.found) {
        std::cout << "\n  No route found between these stations.\n";
        return;
    }

    std::cout << "\n  Route from [" << graph.getStation(srcId).name
              << "] to [" << graph.getStation(destId).name << "]\n";
    std::cout << "  ────────────────────────────────────────────────────\n";

    if (bfsResult.found) {
        std::cout << "\n  ★ FEWEST STOPS  (BFS)   [" << std::fixed << std::setprecision(3)
                  << bfsMs << " ms]\n";
        printPath(bfsResult, "BFS");
    }

    if (dijkResult.found) {
        std::cout << "\n  ★ FASTEST ROUTE (Dijkstra) [" << std::fixed << std::setprecision(3)
                  << dijkMs << " ms]\n";
        printPath(dijkResult, "Dijkstra");
    }

    // Compare
    if (bfsResult.found && dijkResult.found) {
        if (bfsResult.path == dijkResult.path) {
            std::cout << "\n  ✓ Both algorithms agree on the same route.\n";
        } else {
            std::cout << "\n  ℹ  Routes differ: BFS minimizes stops, Dijkstra minimizes time.\n";
        }
    }
}

void CLI::printPath(const PathResult& result, const std::string& algorithm) const {
    std::cout << "  ┌──────────────────────────────────────────────────┐\n";
    for (int i = 0; i < (int)result.path.size(); i++) {
        const Station& s = graph.getStation(result.path[i]);
        std::string marker = (i == 0 || i == (int)result.path.size()-1) ? "●" : "○";
        if (s.isInterchange) marker = "◆";
        std::cout << "  │  " << marker << " " << std::left << std::setw(30) << s.name
                  << " [" << std::setw(6) << s.line << "]";
        if (s.isInterchange && i != 0 && i != (int)result.path.size()-1)
            std::cout << " ↔";
        else
            std::cout << "  ";
        std::cout << "│\n";

        if (i + 1 < (int)result.path.size()) {
            std::cout << "  │  │                                              │\n";
        }
    }
    std::cout << "  └──────────────────────────────────────────────────┘\n";
    std::cout << "     Stops: " << result.stopCount
              << "   |   Travel time: " << result.totalTime << " min"
              << "   |   " << algorithm << "\n";
}

void CLI::handleListStations() {
    std::cout << "\n  ── ALL STATIONS (" << graph.getStationCount() << ") ─────────────────────────\n";
    graph.printAllStations();
    std::cout << "  (◆ = interchange station connecting multiple lines)\n";
}

void CLI::handleListLines() {
    auto lines = graph.getLines();
    std::cout << "\n  ── BROWSE BY LINE ─────────────────────────────────\n";
    for (int i = 0; i < (int)lines.size(); i++)
        std::cout << "  " << (i+1) << ". " << lines[i] << " Line\n";
    std::cout << "  Select line (0 to cancel): ";
    int choice;
    if (!(std::cin >> choice) || choice == 0 || choice > (int)lines.size()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    graph.printStationsByLine(lines[choice-1]);
}

void CLI::handleStationInfo() {
    std::cout << "\n  ── STATION INFO ───────────────────────────────────\n";
    int id = promptStation("  Enter station");
    if (id == -1) return;
    const Station& s = graph.getStation(id);
    std::cout << "\n  Station  : " << s.name << "\n";
    std::cout << "  Line     : " << s.line << "\n";
    std::cout << "  ID       : " << s.id << "\n";
    std::cout << "  Type     : " << (s.isInterchange ? "Interchange (multi-line)" : "Regular") << "\n";
}

int CLI::promptStation(const std::string& prompt) const {
    std::string input;
    std::cout << prompt << " (name or ID): ";
    std::getline(std::cin, input);
    if (input.empty()) return -1;

    // Try parsing as integer ID
    try {
        int id = std::stoi(input);
        if (graph.hasStation(id)) return id;
        std::cout << "  No station with ID " << id << ".\n";
        return -1;
    } catch (...) {}

    // Try name lookup
    int id = graph.findStationByName(input);
    if (id == -1) {
        std::cout << "  Station \"" << input << "\" not found.\n";
    }
    return id;
}

std::string CLI::toLower(const std::string& s) const {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

void CLI::pressEnterToContinue() const {
    std::cout << "\n  Press Enter to continue...";
    std::cin.get();
}
