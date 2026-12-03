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

struct MstEdge {
    int u, v;
    long long w;
};

struct MstDegreeResult {
    bool possible;
    long long total_weight;
};

MstDegreeResult FindMstWithDegreeConstraint(
    int n, int s, int d, const std::vector<MstEdge>& edges
);
struct FlowEdge {
    int to;
    long long capacity;
    long long flow;
    int rev;
};

long long MaxFlow(int n, int source, int sink, const std::vector<std::vector<int>>& edges, const std::vector<long long>& caps);

class SegmentTree {
private:
    int n;
    std::vector<long long> tree;
    void build(const std::vector<long long>& a, int v, int tl, int tr);
    void update(int v, int tl, int tr, int pos, long long val);
    long long query(int v, int tl, int tr, int l, int r);

public:
    SegmentTree(const std::vector<long long>& a);
    void Update(int pos, long long val); 
    long long Query(int l, int r);       
};

class LcaTree {
private:
    int n;
    int max_log;
    std::vector<int> depth;
    std::vector<std::vector<int>> up;

public:
    LcaTree(int vertices, const std::vector<std::vector<int>>& adj);
    int GetLca(int u, int v);
    int GetDistance(int u, int v);
};
