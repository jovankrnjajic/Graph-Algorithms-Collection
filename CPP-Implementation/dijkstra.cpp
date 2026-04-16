#include <iostream>
#include <vector>
#include <algorithm>
#include "impq.hpp"

struct Edge {
    int to, weight;
};

int INF = 1e9;

std::vector<int> dijkstra(std::vector<std::vector<Edge>>& graph, int start, int end) {
    int n = graph.size();
    IndexedMinPQ ipq;
    std::vector<int> dist(n, INF);
    dist[start] = 0;
    std::vector<int> prev(n, -1);
    ipq.insert(start, 0);

    while (!ipq.empty()) {
        auto [currDist, node] = ipq.extractMin();
        
        if (dist[node] < currDist) continue;

        for (auto [neighbour, weight] : graph[node]) {
            int newDist = dist[node] + weight;
            if (newDist < dist[neighbour]) {
                prev[neighbour] = node;
                dist[neighbour] = newDist;
                (ipq.contains(neighbour))? ipq.decreaseKey(neighbour, newDist): ipq.insert(neighbour, newDist);
            }
        }
        if (node == end) break;
    }
    std::vector<int> path = {};
    if (dist[end] == INF) return path;
    for (int at = end; at != -1; at = prev[at]) path.push_back(at);
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    std::vector<std::vector<Edge>> graph(6);

    graph[0].push_back({1, 4});
    graph[0].push_back({2, 1});
    graph[1].push_back({3, 1});
    graph[2].push_back({1, 2});
    graph[2].push_back({3, 5});
    graph[3].push_back({4, 3});
    graph[4].push_back({5, 2});
    
    int start = 0, end = 5;
    std::vector<int> path = dijkstra(graph, start, end);

    std::cout << "Najkraci put od " << start << " do " << end << ": ";
    for (int node : path) {
        std::cout << node << " ";
    }
    std::cout << std::endl;

    return 0;
}
