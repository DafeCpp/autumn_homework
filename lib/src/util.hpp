#pragma once
#include <vector>
#include <utility>

std::vector<int> TopologicalSort(int n,
                                  const std::vector<std::pair<int,int>>& edges);

int MinEdgesToMakeStronglyConnected(int n, 
                                         const std::vector<std::pair<int,int>>& edges);

struct NetworkVulnerabilities {
    std::vector<int> critical_routers;
    std::vector<std::pair<int, int>> critical_cables;
};

NetworkVulnerabilities FindVulnerabilities(
    int n, 
    const std::vector<std::pair<int, int>>& edges
);

struct WeightedEdge {
    int u, v;
    long long w;
};

struct JohnsonResult {
    bool has_negative_cycle;
    std::vector<std::vector<long long>> dist;
};

JohnsonResult JohnsonShortestPaths(int n, const std::vector<WeightedEdge>& edges);