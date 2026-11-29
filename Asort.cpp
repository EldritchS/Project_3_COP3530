#include "AdjacencyList.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <queue>
#include <unordered_set>

// Straight-line (great-circle) distance between two vertices on the Earth, in meters.
double AdjacencyList::Haversine(long long a, long long b) {
    auto A = Coords.find(a);
    auto B = Coords.find(b);
    if (A == Coords.end() || B == Coords.end()) return 0;   // no coordinates, so no guess

    double R = 6371000;                  // Earth radius in meters
    double toRad = 3.14159265358979 / 180;
    double lat1 = A->second.first * toRad, lon1 = A->second.second * toRad;
    double lat2 = B->second.first * toRad, lon2 = B->second.second * toRad;

    double h = std::pow(std::sin((lat2 - lat1) / 2), 2) +
               std::cos(lat1) * std::cos(lat2) * std::pow(std::sin((lon2 - lon1) / 2), 2);
    return 2 * R * std::asin(std::min(1.0, std::sqrt(h)));
}

// A*: same as Dijkstra, but the queue is ordered by
// (distance so far + straight-line guess to the destination),
// so it heads toward the goal instead of spreading out in every direction.
//
// Why A* still finds the true shortest route: the guess is h(v) = scale * Haversine(v, to),
// and LoadGraph sets scale to the smallest (road length / straight-line meters) of any road.
// So every road satisfies length(u,v) >= scale * Haversine(u,v), and by the triangle
// inequality h(u) <= length(u,v) + h(v). A guess with this property ("consistent") never
// overestimates, so the first time the destination comes off the queue its distance is the
// shortest possible, and no vertex ever needs to be expanded twice.
//
// Running time: O((V + E) log V), the same as Dijkstra plus one Haversine call per push.
Result AdjacencyList::ASearch(long long from, long long to) {
    auto start = std::chrono::steady_clock::now();
    Result result;

    std::unordered_map<long long, double> dist;      // shortest distance found so far
    std::unordered_map<long long, long long> prev;   // the vertex we came from
    std::unordered_set<long long> visited;

    // min-heap of (distance + guess, vertex)
    std::priority_queue<std::pair<double, long long>, std::vector<std::pair<double, long long>>, std::greater<std::pair<double, long long>>> pq;
    dist[from] = 0;
    pq.push({scale * Haversine(from, to), from});

    while (!pq.empty()) {
        long long u = pq.top().second;
        pq.pop();

        if (visited.count(u)) continue;   // already done with this vertex
        visited.insert(u);
        result.expanded++;

        if (u == to) {                    // reached the destination
            result.found = true;
            result.distance = dist[u];
            break;
        }

        auto roads = AdjList.find(u);     // find() so searching never changes the graph
        if (roads == AdjList.end()) continue;
        for (const Edge& e : roads->second) {
            double newDist = dist[u] + e.weight;
            if (dist.count(e.to) == 0 || newDist < dist[e.to]) {
                dist[e.to] = newDist;
                prev[e.to] = u;
                double guess = scale * Haversine(e.to, to);   // the only difference from Dijkstra
                pq.push({newDist + guess, e.to});
            }
        }
    }

    // Rebuild the path by walking backwards from the destination
    if (result.found) {
        long long v = to;
        while (v != from) {
            result.path.push_back(v);
            v = prev[v];
        }
        result.path.push_back(from);
        std::reverse(result.path.begin(), result.path.end());
    }

    auto end = std::chrono::steady_clock::now();
    result.ms = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}
