// Tests for A* (Asort.cpp).
//
// Part 1 builds small maps where the right answer is known and checks A* on each.
// Part 2 (optional) runs random start/end pairs on a real map and checks that A*
// matches Dijkstra and returns a valid route every time.
//
// Build from the project folder:
//   g++ -std=c++14 -O2 -I. tests/test_astar.cpp AdjacencyList.cpp Dsort.cpp Asort.cpp Benchmark.cpp -o test_astar
// Run:
//   ./test_astar                                              (part 1 only)
//   ./test_astar data/synthetic_city.co data/synthetic_city.gr 200   (part 1, then 200 random pairs)

#include "AdjacencyList.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

static int passed = 0, failed = 0;

static void Check(bool ok, const std::string& what) {
    if (ok) passed++;
    else {
        failed++;
        std::cout << "  FAILED: " << what << std::endl;
    }
}

static bool Same(double a, double b) { return std::fabs(a - b) < 1e-6; }

// Three points about 556 m apart going north from Gainesville, plus a fourth
// vertex (4) with no roads into it.
static const char* COORDS =
    "c test map\n"
    "p aux sp co 4\n"
    "v 1 -82300000 29600000\n"
    "v 2 -82300000 29605000\n"
    "v 3 -82300000 29610000\n"
    "v 4 -82290000 29605000\n";

// Writes a small map to two files, loads it, then deletes the files.
static AdjacencyList MakeMap(const std::string& roads) {
    { std::ofstream co("test_astar_map.co"); co << COORDS; }
    { std::ofstream gr("test_astar_map.gr"); gr << "p sp 4 0\n" << roads; }
    AdjacencyList map;
    map.LoadCoordinates("test_astar_map.co");
    map.LoadGraph("test_astar_map.gr");
    std::remove("test_astar_map.co");
    std::remove("test_astar_map.gr");
    return map;
}

static void KnownAnswers() {
    std::cout << "Part 1: small maps with known answers" << std::endl;

    // A long direct road and a shorter detour: A* must take the detour.
    AdjacencyList detour = MakeMap("a 1 3 3000\na 1 2 600\na 2 3 600\n");
    Result r = detour.ASearch(1, 3);
    Check(r.found && Same(r.distance, 1200), "detour: shortest distance is 1200");
    Check(r.path == std::vector<long long>({1, 2, 3}), "detour: route is 1 -> 2 -> 3");
    Check(detour.ValidRoute(1, 3, r), "detour: route is valid");

    // Roads shorter than the straight line between their ends (like the DIMACS data).
    // Without the scale factor, vertex 2's guess (556 m) would push it behind the direct
    // 800 m road, and A* would wrongly return 800. With the scale it returns 600.
    AdjacencyList shortRoads = MakeMap("a 1 3 800\na 1 2 300\na 2 3 300\n");
    r = shortRoads.ASearch(1, 3);
    Check(r.found && Same(r.distance, 600), "short roads: shortest distance is 600");
    Check(Same(r.distance, shortRoads.Dsearch(1, 3).distance), "short roads: A* matches Dijkstra");

    // One-way road: 1 -> 2 exists, 2 -> 1 does not.
    AdjacencyList oneWay = MakeMap("a 1 2 600\n");
    Check(oneWay.ASearch(1, 2).found, "one-way: 1 -> 2 is reachable");
    r = oneWay.ASearch(2, 1);
    Check(!r.found && r.path.empty() && r.distance < 0, "one-way: 2 -> 1 is not reachable");

    // No road leads to vertex 4.
    AdjacencyList noRoad = MakeMap("a 1 2 600\na 2 3 600\n");
    r = noRoad.ASearch(1, 4);
    Check(!r.found && noRoad.ValidRoute(1, 4, r), "unreachable: reported as no route");

    // Start and end are the same vertex.
    r = noRoad.ASearch(2, 2);
    Check(r.found && Same(r.distance, 0) && r.path == std::vector<long long>({2}), "same start and end: distance 0");

    // Two parallel roads between the same vertices: the shorter one must be used.
    AdjacencyList parallel = MakeMap("a 1 2 700\na 1 2 650\na 2 3 600\n");
    r = parallel.ASearch(1, 3);
    Check(r.found && Same(r.distance, 1250), "parallel roads: shorter road used (1250)");
    Check(parallel.ValidRoute(1, 3, r), "parallel roads: route is valid");
}

static void RandomPairs(const std::string& co, const std::string& gr, int pairs) {
    std::cout << "Part 2: " << pairs << " random pairs on " << co << std::endl;
    AdjacencyList map;
    map.LoadCoordinates(co);
    map.LoadGraph(gr);
    if (map.VertexCount() == 0) {
        Check(false, "could not load " + co);
        return;
    }
    std::mt19937 rng(2026);
    const auto count = static_cast<std::mt19937::result_type>(map.VertexCount());
    long long fewer = 0, total = 0;
    for (int i = 0; i < pairs; i++) {
        long long from = 1 + static_cast<long long>(rng() % count);   // map IDs run from 1 to the vertex count
        long long to = 1 + static_cast<long long>(rng() % count);
        if (!map.HasVertex(from) || !map.HasVertex(to)) continue;
        Result d = map.Dsearch(from, to), a = map.ASearch(from, to);
        std::string pair = std::to_string(from) + " -> " + std::to_string(to);
        Check(d.found == a.found && (!d.found || Same(d.distance, a.distance)), "A* matches Dijkstra on " + pair);
        Check(map.ValidRoute(from, to, a), "A* route is valid on " + pair);
        fewer += d.expanded - a.expanded;
        total += d.expanded;
    }
    if (total > 0)
        std::cout << "  A* expanded " << std::fixed << std::setprecision(1)
                  << 100.0 * static_cast<double>(fewer) / static_cast<double>(total)
                  << "% fewer vertices than Dijkstra overall" << std::endl;
}

int main(int argc, char* argv[]) {
    KnownAnswers();
    if (argc >= 3) RandomPairs(argv[1], argv[2], argc >= 4 ? std::atoi(argv[3]) : 100);
    std::cout << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}
