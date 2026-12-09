/**
 * Author: chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://cp-algorithms.com/graph/dinic.html
 * Description: Max flow from s to t. addEdge(u, v, c) adds an edge u $\to$ v with capacity c (rc = reverse capacity, set rc = c for an undirected edge).
 * Complexity $O(VE\log U)$ where $U = \max |\text{c}|$.
 * $O(\min(E^{1/2}, V^{2/3})E)$ if $U = 1$; $O(\sqrt{V}E)$ for bipartite matching.
 * Status: Tested on SPOJ FASTFLOW and SPOJ MATCHING, stress-tested
 */
#pragma once
struct Dinic {
  struct Edge {
    int v, rev; long long c, oc;
    long long flow() { return max(oc - c, 0LL); } // if you need flows
  };
  vector<int> lvl, ptr, q;
  vector<vector<Edge>> adj;
  Dinic(int n) : lvl(n), ptr(n), q(n), adj(n) {}
  void addEdge(int u, int v, long long c, long long rc = 0) {
    adj[u].push_back({v, (int)adj[v].size(), c, c});
    adj[v].push_back({u, (int)adj[u].size() - 1, rc, rc});
  }
  long long dfs(int u, int t, long long f) {
    if (u == t || !f) return f;
    for (int& i = ptr[u]; i < (int)adj[u].size(); i++) {
      Edge& e = adj[u][i];
      if (lvl[e.v] == lvl[u] + 1)
        if (long long p = dfs(e.v, t, min(f, e.c))) {
          e.c -= p, adj[e.v][e.rev].c += p;
          return p;
        }
    }
    return 0;
  }
  long long calc(int s, int t) {
    long long flow = 0; q[0] = s;
    for (int L = 0; L < 31; L++) do { // 'int L=30' maybe faster for random data
      lvl = ptr = vector<int>(q.size());
      int qi = 0, qe = lvl[s] = 1;
      while (qi < qe && !lvl[t]) {
        int u = q[qi++];
        for (Edge e : adj[u])
          if (!lvl[e.v] && e.c >> (30 - L))
            q[qe++] = e.v, lvl[e.v] = lvl[u] + 1;
      }
      while (long long p = dfs(s, t, LLONG_MAX)) flow += p;
    } while (lvl[t]);
    return flow;
  }
  bool leftOfMinCut(int u) { return lvl[u] != 0; }
};
