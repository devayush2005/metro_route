#include "DataLoader.h"

/*
 * Metro Network: 5 Lines, 50 Stations
 *
 * RED Line    (1-10):  East-West main corridor
 * BLUE Line   (11-20): North-South spine
 * GREEN Line  (21-30): Orbital/ring route
 * YELLOW Line (31-40): Airport/express
 * PURPLE Line (41-50): University/suburban
 *
 * Edge weights = travel time in minutes
 * Interchange stations connect two or more lines
 */

void DataLoader::loadMetroNetwork(Graph& graph) {
    loadStations(graph);
    loadEdges(graph);
}

void DataLoader::loadStations(Graph& graph) {
    // RED Line (stations 1-10)
    graph.addStation({1,  "Central",         "Red",    true});   // Red+Blue interchange
    graph.addStation({2,  "City Hall",        "Red",    false});
    graph.addStation({3,  "Market Square",    "Red",    true});   // Red+Green interchange
    graph.addStation({4,  "Riverside",        "Red",    false});
    graph.addStation({5,  "Old Port",         "Red",    false});
    graph.addStation({6,  "East Junction",    "Red",    true});   // Red+Yellow interchange
    graph.addStation({7,  "Tech Park",        "Red",    false});
    graph.addStation({8,  "Stadium",          "Red",    false});
    graph.addStation({9,  "East Terminal",    "Red",    false});
    graph.addStation({10, "Sunrise Gate",     "Red",    false});

    // BLUE Line (stations 11-20)
    graph.addStation({11, "North Gate",       "Blue",   false});
    graph.addStation({12, "University",       "Blue",   true});   // Blue+Purple interchange
    graph.addStation({13, "Museum",           "Blue",   false});
    graph.addStation({14, "Parliament",       "Blue",   false});
    graph.addStation({15, "Central",          "Blue",   true});   // = station 1 (Red+Blue)
    graph.addStation({16, "Business Hub",     "Blue",   true});   // Blue+Green interchange
    graph.addStation({17, "Harbourfront",     "Blue",   false});
    graph.addStation({18, "South Cross",      "Blue",   true});   // Blue+Yellow interchange
    graph.addStation({19, "Greenfield",       "Blue",   false});
    graph.addStation({20, "South Terminal",   "Blue",   false});

    // GREEN Line (stations 21-30)
    graph.addStation({21, "West Loop",        "Green",  false});
    graph.addStation({22, "Botanical Garden", "Green",  false});
    graph.addStation({23, "Market Square",    "Green",  true});   // = station 3 (Red+Green)
    graph.addStation({24, "Arts District",    "Green",  false});
    graph.addStation({25, "Business Hub",     "Green",  true});   // = station 16 (Blue+Green)
    graph.addStation({26, "Industrial Zone",  "Green",  false});
    graph.addStation({27, "Lakeside",         "Green",  false});
    graph.addStation({28, "Expo Center",      "Green",  true});   // Green+Purple interchange
    graph.addStation({29, "Northview",        "Green",  false});
    graph.addStation({30, "North Loop",       "Green",  false});

    // YELLOW Line (stations 31-40)
    graph.addStation({31, "Airport T1",       "Yellow", false});
    graph.addStation({32, "Airport T2",       "Yellow", false});
    graph.addStation({33, "Cargo Hub",        "Yellow", false});
    graph.addStation({34, "Logistics Park",   "Yellow", false});
    graph.addStation({35, "East Junction",    "Yellow", true});   // = station 6 (Red+Yellow)
    graph.addStation({36, "Convention Ctr",   "Yellow", false});
    graph.addStation({37, "Finance District", "Yellow", true});   // Yellow+Purple interchange
    graph.addStation({38, "South Cross",      "Yellow", true});   // = station 18 (Blue+Yellow)
    graph.addStation({39, "Docklands",        "Yellow", false});
    graph.addStation({40, "Waterfront",       "Yellow", false});

    // PURPLE Line (stations 41-50)
    graph.addStation({41, "Suburbia West",    "Purple", false});
    graph.addStation({42, "Pinewood",         "Purple", false});
    graph.addStation({43, "University",       "Purple", true});   // = station 12 (Blue+Purple)
    graph.addStation({44, "Campus",           "Purple", false});
    graph.addStation({45, "Expo Center",      "Purple", true});   // = station 28 (Green+Purple)
    graph.addStation({46, "Research Park",    "Purple", false});
    graph.addStation({47, "Finance District", "Purple", true});   // = station 37 (Yellow+Purple)
    graph.addStation({48, "Heritage Quarter", "Purple", false});
    graph.addStation({49, "Riverside South",  "Purple", false});
    graph.addStation({50, "Suburbia East",    "Purple", false});
}

void DataLoader::loadEdges(Graph& graph) {
    // ── RED Line (sequential, east-west) ──
    graph.addEdge(1,  2,  3);
    graph.addEdge(2,  3,  4);
    graph.addEdge(3,  4,  3);
    graph.addEdge(4,  5,  5);
    graph.addEdge(5,  6,  4);
    graph.addEdge(6,  7,  3);
    graph.addEdge(7,  8,  4);
    graph.addEdge(8,  9,  3);
    graph.addEdge(9,  10, 5);

    // ── BLUE Line (sequential, north-south) ──
    graph.addEdge(11, 12, 4);
    graph.addEdge(12, 13, 3);
    graph.addEdge(13, 14, 4);
    graph.addEdge(14, 1,  3);   // 14 -> Central (shared with Red as ID 1)
    graph.addEdge(1,  16, 4);   // Central -> Business Hub
    graph.addEdge(16, 17, 3);
    graph.addEdge(17, 18, 4);
    graph.addEdge(18, 19, 3);
    graph.addEdge(19, 20, 5);

    // ── GREEN Line (orbital) ──
    graph.addEdge(21, 22, 4);
    graph.addEdge(22, 3,  3);   // -> Market Square (Red+Green)
    graph.addEdge(3,  24, 4);
    graph.addEdge(24, 16, 3);   // -> Business Hub (Blue+Green)
    graph.addEdge(16, 26, 5);
    graph.addEdge(26, 27, 4);
    graph.addEdge(27, 28, 3);
    graph.addEdge(28, 29, 4);
    graph.addEdge(29, 30, 3);
    graph.addEdge(30, 21, 6);   // closes the loop

    // ── YELLOW Line (airport express) ──
    graph.addEdge(31, 32, 5);
    graph.addEdge(32, 33, 6);
    graph.addEdge(33, 34, 4);
    graph.addEdge(34, 6,  5);   // -> East Junction (Red+Yellow)
    graph.addEdge(6,  36, 4);
    graph.addEdge(36, 37, 3);
    graph.addEdge(37, 18, 4);   // -> South Cross (Blue+Yellow)
    graph.addEdge(18, 39, 3);
    graph.addEdge(39, 40, 4);

    // ── PURPLE Line (university/suburban) ──
    graph.addEdge(41, 42, 5);
    graph.addEdge(42, 12, 4);   // -> University (Blue+Purple)
    graph.addEdge(12, 44, 3);
    graph.addEdge(44, 28, 5);   // -> Expo Center (Green+Purple)
    graph.addEdge(28, 46, 4);
    graph.addEdge(46, 37, 3);   // -> Finance District (Yellow+Purple)
    graph.addEdge(37, 48, 4);
    graph.addEdge(48, 49, 3);
    graph.addEdge(49, 50, 5);

    // ── Cross-line shortcut connections ──
    graph.addEdge(5,  17, 6);   // Old Port <-> Harbourfront
    graph.addEdge(10, 50, 7);   // Sunrise Gate <-> Suburbia East
    graph.addEdge(30, 11, 5);   // North Loop <-> North Gate
    graph.addEdge(40, 20, 4);   // Waterfront <-> South Terminal
}
