#include "AdjacencyList.h"
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>

void PrintResult(std::string name, Result r) {
    std::cout << name;
    if (r.found)
        std::cout << "distance " << r.distance << ", " << r.path.size() << " vertices on path, ";
    else
        std::cout << "no route, ";
    std::cout << r.expanded << " vertices expanded, " << r.ms << " ms" << std::endl;
}

// Runs both algorithms on one start/end std::pair and compares them.
void AdjacencyList::Compare(long long from, long long to) {
    Result d = Dsearch(from, to);
    Result a = ASearch(from, to);

    PrintResult("Dijkstra: ", d);
    PrintResult("A*:       ", a);

    bool same = (d.found == a.found) && std::fabs(d.distance - a.distance) < 0.001;
    std::cout << "Same distance: " << (same ? "YES" : "NO") << std::endl;

    history.push_back(std::to_string(from) + " -> " + std::to_string(to) +
                      " | Dijkstra expanded " + std::to_string(d.expanded) +
                      " | A* expanded " + std::to_string(a.expanded));
}

// Runs both algorithms on many random pairs and saves the results to a CSV file.
void AdjacencyList::Bmark(std::string filename, int queries) {
    std::ofstream out(filename);
    out << "query,from,to,algorithm,found,distance,expanded,ms" << std::endl;

    std::srand(3530);   // fixed seed so the same pairs are picked every run
    double dExpanded = 0, aExpanded = 0, dTime = 0, aTime = 0;
    int agree = 0;

    for (int q = 1; q <= queries; q++) {
        long long from = vertices[std::rand() % vertices.size()];
        long long to = vertices[std::rand() % vertices.size()];

        Result d = Dsearch(from, to);
        Result a = ASearch(from, to);

        out << q << "," << from << "," << to << ",dijkstra," << d.found << "," << d.distance << "," << d.expanded << "," << d.ms << std::endl;
        out << q << "," << from << "," << to << ",astar," << a.found << "," << a.distance << "," << a.expanded << "," << a.ms << std::endl;

        dExpanded += d.expanded;  aExpanded += a.expanded;
        dTime += d.ms;            aTime += a.ms;
        if (d.found == a.found && std::fabs(d.distance - a.distance) < 0.001) agree++;

        std::cout << "Query " << q << "/" << queries << " done" << std::endl;
    }

    std::cout << std::endl << "Average vertices expanded: Dijkstra " << dExpanded / queries << ", A* " << aExpanded / queries << std::endl;
    std::cout << "Average time (ms): Dijkstra " << dTime / queries << ", A* " << aTime / queries << std::endl;
    std::cout << "Same distance on " << agree << "/" << queries << " queries" << std::endl;
    std::cout << "Saved to " << filename << std::endl;
}
