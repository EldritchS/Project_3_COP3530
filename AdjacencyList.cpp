#include "AdjacencyList.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <random>

void AdjacencyList::InsertVertex(long long id, double lat, double lon) {
    Coords[id] = {lat, lon};
    AdjList[id]; // make an empty list of roads for this vertex
    vertices.push_back(id);
}

void AdjacencyList::InsertEdge(long long from, long long to, double weight) {
    AdjList[from].push_back({to, weight});// one-way: from -> to
    edgeCount++;
}

bool AdjacencyList::HasVertex(long long id) { return Coords.count(id) > 0; }
int AdjacencyList::VertexCount() { return vertices.size(); }
int AdjacencyList::EdgeCount() { return edgeCount; }


void AdjacencyList::LoadCoordinates(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] != 'v') continue; // skip comments
        std::stringstream ss(line);
        char type;
        long long id, x, y;
        ss >> type >> id >> x >> y;
        InsertVertex(id, y / 1000000.0, x / 1000000.0);
    }
}


void AdjacencyList::LoadGraph(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Could not open " << filename << std::endl;
        return;
    }
    std::string line;
    bool first = true;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] != 'a') continue;   // skip comments
        std::stringstream ss(line);
        char type;
        long long from, to;
        double weight;
        ss >> type >> from >> to >> weight;
        InsertEdge(from, to, weight);

        // A* needs its guess to never be bigger than the real distance.
        // The file's lengths aren't exactly meters, so we find the smallest
        // (road length / straight-line meters) ratio and multiply the guess by it.
        double meters = Haversine(from, to);
        if (meters > 0 && (first || weight / meters < scale)) {
            scale = weight / meters;
            first = false;
        }
    }
}

void AdjacencyList::DisplayHistory() {
    if (history.empty()) {
        std::cout << "No history yet." << std::endl;
        return;
    }
    for (int i = 0; i < (int)history.size(); i++)
        std::cout << i + 1 << ". " << history[i] << std::endl;
}

void AdjacencyList::Compare(long long from, long long to) {
    Result dRes = Dsearch(from, to);
    Result aRes = ASearch(from, to);

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n--- Comparison (" << from << " -> " << to << ") ---\n";

    if (!dRes.found && !aRes.found) {
        std::cout << "No path exists between " << from << " and " << to << ".\n";
        history.push_back(std::to_string(from) + " -> " + std::to_string(to) + ": No path found");
        return;
    }

    std::cout << std::left << std::setw(12) << "Algorithm"
              << std::setw(15) << "Distance"
              << std::setw(18) << "Vertices Visited"
              << "Time (ms)\n";
    std::cout << std::string(58, '-') << "\n";

    std::cout << std::left << std::setw(12) << "Dijkstra"
              << std::setw(15) << dRes.distance
              << std::setw(18) << dRes.expanded
              << dRes.ms << "\n";

    std::cout << std::left << std::setw(12) << "A*"
              << std::setw(15) << aRes.distance
              << std::setw(18) << aRes.expanded
              << aRes.ms << "\n";

    if (aRes.ms > 0) {
        std::cout << "Speedup: A* was " << std::setprecision(2) << (dRes.ms / aRes.ms) << "x ";
        std::cout << (dRes.ms >= aRes.ms ? "faster" : "slower") << " than Dijkstra.\n";
    }

    // Record summary for DisplayHistory()
    std::ostringstream entry;
    entry << std::fixed << std::setprecision(2)
          << from << " -> " << to
          << " | Dist: " << dRes.distance
          << " | Dijkstra: " << dRes.ms << " ms (" << dRes.expanded << " expanded)"
          << " | A*: " << aRes.ms << " ms (" << aRes.expanded << " expanded)";
    history.push_back(entry.str());
}

void AdjacencyList::Bmark(std::string filename, int queries) {
    if (vertices.empty()) {
        std::cout << "Graph is empty. Load data first.\n";
        return;
    }

    std::ofstream out(filename);
    if (!out.is_open()) {
        std::cout << "Could not open " << filename << " for writing.\n";
        return;
    }

    // Write CSV header
    out << "Query,From,To,Found,Distance,Dijkstra_ms,Dijkstra_Expanded,AStar_ms,AStar_Expanded\n";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, vertices.size() - 1);

    double totalDTime = 0.0, totalATime = 0.0;
    long long totalDExpanded = 0, totalAExpanded = 0;
    int pathsFound = 0;

    std::cout << "Running " << queries << " random queries...\n";

    for (int i = 0; i < queries; ++i) {
        long long from = vertices[dist(gen)];
        long long to = vertices[dist(gen)];

        Result dRes = Dsearch(from, to);
        Result aRes = ASearch(from, to);

        totalDTime += dRes.ms;
        totalATime += aRes.ms;
        totalDExpanded += dRes.expanded;
        totalAExpanded += aRes.expanded;
        if (dRes.found) pathsFound++;

        out << (i + 1) << ","
            << from << ","
            << to << ","
            << (dRes.found ? "true" : "false") << ","
            << dRes.distance << ","
            << dRes.ms << ","
            << dRes.expanded << ","
            << aRes.ms << ","
            << aRes.expanded << "\n";
    }

    out.close();

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "\n--- Benchmark Results (" << queries << " queries, " << pathsFound << " paths found) ---\n";
    std::cout << "Dijkstra | Avg Time: " << (totalDTime / queries) << " ms | Avg Expanded: " << (totalDExpanded / queries) << "\n";
    std::cout << "A*       | Avg Time: " << (totalATime / queries) << " ms | Avg Expanded: " << (totalAExpanded / queries) << "\n";
    std::cout << "Detailed results saved to " << filename << "\n";
}

