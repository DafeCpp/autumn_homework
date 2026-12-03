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
class DSU {
public:
    std::vector<int> parent, rank;
    DSU(int n) {
        parent.resize(n + 1);
        rank.resize(n + 1, 0);
        for (int i = 1; i <= n; ++i) parent[i] = i;
    }
    int Find(int v) {
        if (parent[v] == v) return v;
        return parent[v] = Find(parent[v]);
    }
    bool Union(int a, int b) {
        a = Find(a);
        b = Find(b);
        if (a == b) return false;
        if (rank[a] < rank[b]) std::swap(a, b);
        parent[b] = a;
        if (rank[a] == rank[b]) rank[a]++;
        return true;
    }
};

MstDegreeResult FindMstWithDegreeConstraint(
    int n, int s, int d, const std::vector<MstEdge>& edges
) {
    if (n == 1) return {true, 0};

    std::vector<MstEdge> valid_edges;
    for (const auto& e : edges) {
        if (e.u != e.v) valid_edges.push_back(e);
    }

    std::sort(valid_edges.begin(), valid_edges.end(), [](const MstEdge& a, const MstEdge& b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    long long total_weight = 0;
    int s_degree = 0;
    int edges_count = 0;

    std::vector<MstEdge> s_edges;

    for (const auto& e : valid_edges) {
        if (dsu.Union(e.u, e.v)) {
            total_weight += e.w;
            edges_count++;
            if (e.u == s || e.v == s) {
                s_degree++;
                s_edges.push_back(e);
            }
        }
    }

    if (edges_count != n - 1) return {false, 0};

    if (s_degree <= d) {
        return {true, total_weight};
    }

    while (s_degree > d) {
        long long min_delta = 1e18;
        int best_s_edge_idx = -1;

        for (int i = 0; i < (int)s_edges.size(); ++i) {
            DSU temp_dsu(n);
            long long temp_weight = 0;
            int temp_edges = 0;
            
            for (const auto& e : valid_edges) {
                if ((e.u == s_edges[i].u && e.v == s_edges[i].v && e.w == s_edges[i].w) ||
                    (e.u == s_edges[i].v && e.v == s_edges[i].u && e.w == s_edges[i].w)) {
                    continue;
                }
                
                if (temp_dsu.Union(e.u, e.v)) {
                    temp_weight += e.w;
                    temp_edges++;
                }
            }
            
            if (temp_edges == n - 1) {
                long long delta = temp_weight - total_weight;
                if (delta < min_delta) {
                    min_delta = delta;
                    best_s_edge_idx = i;
                }
            }
        }
        
        if (best_s_edge_idx == -1) {
            return {false, 0};
        }
        
        MstEdge to_remove = s_edges[best_s_edge_idx];
        s_edges.erase(s_edges.begin() + best_s_edge_idx);
        
        for (auto it = valid_edges.begin(); it != valid_edges.end(); ++it) {
            if ((it->u == to_remove.u && it->v == to_remove.v && it->w == to_remove.w) ||
                (it->u == to_remove.v && it->v == to_remove.u && it->w == to_remove.w)) {
                valid_edges.erase(it);
                break;
            }
        }

        DSU new_dsu(n);
        total_weight = 0;
        edges_count = 0;
        s_degree = 0;
        std::vector<MstEdge> new_s_edges;
        
        for (const auto& e : valid_edges) {
            if (new_dsu.Union(e.u, e.v)) {
                total_weight += e.w;
                edges_count++;
                if (e.u == s || e.v == s) {
                    s_degree++;
                    new_s_edges.push_back(e);
                }
            }
        }
        
        if (edges_count != n - 1) {
            return {false, 0};
        }
        
        s_edges = new_s_edges;
    }

    return {true, total_weight};
}
struct DinicEdge {
    int to;
    long long cap;
    int rev;
};

long long MaxFlow(int n, int source, int sink, const std::vector<std::vector<int>>& edges, const std::vector<long long>& caps) {
    if (source == sink) return 0;

    std::vector<std::vector<DinicEdge>> adj(n + 1);

    for (size_t i = 0; i < edges.size(); ++i) {
        int u = edges[i][0];
        int v = edges[i][1];
        long long c = caps[i];

        DinicEdge a{v, c, (int)adj[v].size()};
        DinicEdge b{u, 0, (int)adj[u].size()};
        adj[u].push_back(a);
        adj[v].push_back(b);
    }

    long long max_flow = 0;
    std::vector<int> level(n + 1);
    std::vector<int> ptr(n + 1);

    auto bfs = [&]() -> bool {
        std::fill(level.begin(), level.end(), -1);
        level[source] = 0;
        std::queue<int> q;
        q.push(source);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const auto& e : adj[v]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[sink] != -1;
    };

    auto dfs = [&](auto& self, int v, long long pushed) -> long long {
        if (pushed == 0) return 0;
        if (v == sink) return pushed;

        for (int& cid = ptr[v]; cid < (int)adj[v].size(); ++cid) {
            auto& e = adj[v][cid];
            if (level[e.to] != level[v] + 1 || e.cap == 0) continue;

            long long tr = self(self, e.to, std::min(pushed, e.cap));
            if (tr == 0) continue;

            e.cap -= tr;
            adj[e.to][e.rev].cap += tr;
            return tr;
        }
        return 0;
    };

    while (bfs()) {
        std::fill(ptr.begin(), ptr.end(), 0);
        while (long long pushed = dfs(dfs, source, 1e18)) {
            max_flow += pushed;
        }
    }

    return max_flow;
}

SegmentTree::SegmentTree(const std::vector<long long>& a) {
    n = a.size() - 1; // a хранит элементы с 1 по n
    tree.assign(4 * n + 1, INF);
    if (n > 0) {
        build(a, 1, 1, n);
    }
}

void SegmentTree::build(const std::vector<long long>& a, int v, int tl, int tr) {
    if (tl == tr) {
        tree[v] = a[tl];
    } else {
        int tm = (tl + tr) / 2;
        build(a, v * 2, tl, tm);
        build(a, v * 2 + 1, tm + 1, tr);
        tree[v] = std::min(tree[v * 2], tree[v * 2 + 1]);
    }
}

void SegmentTree::update(int v, int tl, int tr, int pos, long long val) {
    if (tl == tr) {
        tree[v] = val;
    } else {
        int tm = (tl + tr) / 2;
        if (pos <= tm) {
            update(v * 2, tl, tm, pos, val);
        } else {
            update(v * 2 + 1, tm + 1, tr, pos, val);
        }
        tree[v] = std::min(tree[v * 2], tree[v * 2 + 1]);
    }
}

long long SegmentTree::query(int v, int tl, int tr, int l, int r) {
    if (l > r) return INF;
    if (l == tl && r == tr) {
        return tree[v];
    }
    int tm = (tl + tr) / 2;
    return std::min(query(v * 2, tl, tm, l, std::min(r, tm)),
                    query(v * 2 + 1, tm + 1, tr, std::max(l, tm + 1), r));
}

void SegmentTree::Update(int pos, long long val) {
    update(1, 1, n, pos, val);
}

long long SegmentTree::Query(int l, int r) {
    return query(1, 1, n, l, r);
}

LcaTree::LcaTree(int vertices, const std::vector<std::vector<int>>& adj) {
    n = vertices;
    max_log = 1;
    while ((1 << max_log) <= n) max_log++;
    
    depth.assign(n + 1, 0);
    up.assign(n + 1, std::vector<int>(max_log, 1));
    
    std::queue<int> q;
    q.push(1);
    std::vector<bool> visited(n + 1, false);
    visited[1] = true;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int to : adj[v]) {
            if (!visited[to]) {
                visited[to] = true;
                depth[to] = depth[v] + 1;
                up[to][0] = v;
                q.push(to);
            }
        }
    }
    
    for (int j = 1; j < max_log; ++j) {
        for (int i = 1; i <= n; ++i) {
            up[i][j] = up[up[i][j - 1]][j - 1];
        }
    }
}

int LcaTree::GetLca(int u, int v) {
    if (depth[u] < depth[v]) std::swap(u, v);
    
    for (int j = max_log - 1; j >= 0; --j) {
        if (depth[u] - (1 << j) >= depth[v]) {
            u = up[u][j];
        }
    }
    
    if (u == v) return u;
    
    for (int j = max_log - 1; j >= 0; --j) {
        if (up[u][j] != up[v][j]) {
            u = up[u][j];
            v = up[v][j];
        }
    }
    
    return up[u][0];
}

int LcaTree::GetDistance(int u, int v) {
    int lca = GetLca(u, v);
    return depth[u] + depth[v] - 2 * depth[lca];
}
