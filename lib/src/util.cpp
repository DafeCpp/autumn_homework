#include "util.hpp"
#include <queue>
#include <algorithm>
#include <vector>
#include <set>

std::vector<int> TopologicalSort(int n,
                                  const std::vector<std::pair<int,int>>& edges) {
    std::vector<std::vector<int>> graph(n);
    std::vector<int> indeg(n, 0);

    for (auto [a, b] : edges) {
        graph[b].push_back(a);
        ++indeg[a];
    }

    std::queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    std::vector<int> result;
    result.reserve(n);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        result.push_back(v);
        for (int u : graph[v]) {
            if (--indeg[u] == 0) q.push(u);
        }
    }

    if ((int)result.size() != n) return {};
    return result;
}

int MinEdgesToMakeStronglyConnected(int n, const std::vector<std::pair<int,int>>& edges) {
    if (n <= 1) return 0;

    std::vector<std::vector<int>> adj(n + 1);
    std::vector<std::vector<int>> radj(n + 1);
    for (auto [a, b] : edges) {
        adj[a].push_back(b);
        radj[b].push_back(a);
    }

    std::vector<bool> used(n + 1, false);
    std::vector<int> order;
    order.reserve(n);

    for (int i = 1; i <= n; ++i) {
        if (used[i]) continue;
        std::vector<std::pair<int, int>> st;
        st.push_back({i, 0});
        used[i] = true;
        while (!st.empty()) {
            int v = st.back().first;
            int& idx = st.back().second;
            if (idx < (int)adj[v].size()) {
                int u = adj[v][idx++];
                if (!used[u]) {
                    used[u] = true;
                    st.push_back({u, 0});
                }
            } else {
                order.push_back(v);
                st.pop_back();
            }
        }
    }

    std::vector<int> comp(n + 1, -1);
    int comp_count = 0;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        if (comp[v] != -1) continue;
        std::vector<int> st = {v};
        comp[v] = comp_count;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int w : radj[u]) {
                if (comp[w] == -1) {
                    comp[w] = comp_count;
                    st.push_back(w);
                }
            }
        }
        comp_count++;
    }

    if (comp_count == 1) return 0;

    std::vector<bool> has_in(comp_count, false);
    std::vector<bool> has_out(comp_count, false);

    for (int a = 1; a <= n; ++a) {
        for (int b : adj[a]) {
            if (comp[a] != comp[b]) {
                has_out[comp[a]] = true;
                has_in[comp[b]] = true;
            }
        }
    }

    int sources = 0, sinks = 0;
    for (int i = 0; i < comp_count; ++i) {
        if (!has_in[i]) sources++;
        if (!has_out[i]) sinks++;
    }

    return std::max(sources, sinks);
}

void DfsBridgesIterative(
    int start, int n,
    const std::vector<std::vector<std::pair<int,int>>>& adj,
    std::vector<int>& tin, std::vector<int>& low,
    std::vector<bool>& is_articulation,
    std::set<std::pair<int,int>>& bridges,
    int& timer)
{
    struct Frame {
        int v;
        int p_edge;
        int parent;
        int next_idx;
        int children;
    };

    std::vector<Frame> stack;
    stack.reserve(n);
    tin[start] = low[start] = timer++;
    stack.push_back({start, -1, -1, 0, 0});

    while (!stack.empty()) {
        Frame& f = stack.back();
        int v = f.v;

        if (f.next_idx < (int)adj[v].size()) {
            auto [to, id] = adj[v][f.next_idx++];
            if (id == f.p_edge) continue;

            if (tin[to] != -1) {
                low[v] = std::min(low[v], tin[to]);
            } else {
                f.children++;
                tin[to] = low[to] = timer++;
                stack.push_back({to, id, v, 0, 0});
            }
        } else {
            int v_local = f.v;
            int parent = f.parent;
            int children = f.children;
            stack.pop_back();

            if (parent == -1) {
                if (children > 1) is_articulation[v_local] = true;
            } else {
                low[parent] = std::min(low[parent], low[v_local]);

                if (low[v_local] > tin[parent]) {
                    int u1 = std::min(parent, v_local);
                    int u2 = std::max(parent, v_local);
                    bridges.insert({u1, u2});
                }

                Frame& pf = stack.back();
                if (pf.p_edge != -1 && low[v_local] >= tin[parent]) {
                    is_articulation[parent] = true;
                }
            }
        }
    }
}

NetworkVulnerabilities FindVulnerabilities(
    int n,
    const std::vector<std::pair<int, int>>& edges
) {
    std::set<std::pair<int,int>> unique_edges;
    for (const auto& e : edges) {
        int u = e.first, v = e.second;
        if (u > v) std::swap(u, v);
        unique_edges.insert({u, v});
    }

    std::vector<std::vector<std::pair<int,int>>> adj(n + 1);
    int id = 0;
    for (const auto& [u, v] : unique_edges) {
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
        ++id;
    }

    std::vector<int> tin(n + 1, -1), low(n + 1, -1);
    std::vector<bool> is_articulation(n + 1, false);
    std::set<std::pair<int,int>> bridges;
    int timer = 0;

    for (int i = 1; i <= n; ++i) {
        if (tin[i] == -1) {
            DfsBridgesIterative(i, n, adj, tin, low, is_articulation, bridges, timer);
        }
    }

    NetworkVulnerabilities result;
    for (int i = 1; i <= n; ++i) {
        if (is_articulation[i]) result.critical_routers.push_back(i);
    }
    for (const auto& b : bridges) {
        result.critical_cables.push_back(b);
    }

    return result;
}

const long long INF = 1e18;

JohnsonResult JohnsonShortestPaths(int n, const std::vector<WeightedEdge>& edges) {
    std::vector<std::vector<std::pair<int, long long>>> adj(n + 1);
    for (const auto& e : edges) {
        adj[e.u].push_back({e.v, e.w});
    }
    for (int i = 1; i <= n; ++i) {
        adj[0].push_back({i, 0});
    }

    std::vector<long long> h(n + 1, INF);
    h[0] = 0;

    for (int i = 0; i < n; ++i) {
        for (int u = 0; u <= n; ++u) {
            if (h[u] == INF) continue;
            for (auto [v, w] : adj[u]) {
                if (h[u] + w < h[v]) {
                    h[v] = h[u] + w;
                }
            }
        }
    }

    for (int u = 0; u <= n; ++u) {
        if (h[u] == INF) continue;
        for (auto [v, w] : adj[u]) {
            if (h[u] + w < h[v]) {
                return {true, {}};
            }
        }
    }

    std::vector<std::vector<long long>> dist(n + 1, std::vector<long long>(n + 1, INF));

    for (int src = 1; src <= n; ++src) {
        std::vector<long long> d(n + 1, INF);
        d[src] = 0;
        
        std::priority_queue<std::pair<long long, int>, 
                            std::vector<std::pair<long long, int>>, 
                            std::greater<std::pair<long long, int>>> pq;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [current_dist, u] = pq.top();
            pq.pop();

            if (current_dist > d[u]) continue;

            for (auto [v, w] : adj[u]) {
                long long w_prime = w + h[u] - h[v];
                if (d[u] + w_prime < d[v]) {
                    d[v] = d[u] + w_prime;
                    pq.push({d[v], v});
                }
            }
        }

        for (int v = 1; v <= n; ++v) {
            if (d[v] != INF) {
                dist[src][v] = d[v] - h[src] + h[v];
            }
        }
    }

    return {false, dist};
}