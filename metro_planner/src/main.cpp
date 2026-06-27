#include "Graph.h"
#include "DataLoader.h"
#include "CLI.h"
#include <iostream>

int main() {
    try {
        Graph metro;
        DataLoader::loadMetroNetwork(metro);
        CLI cli(metro);
        cli.run();
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
