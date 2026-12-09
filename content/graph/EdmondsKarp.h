/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Max flow by Ford-Fulkerson with BFS (Edmonds-Karp): repeatedly
 * find a shortest s-t path in the residual graph using only edges with
 * remaining capacity c > 0, push its bottleneck capacity along it, update
 * the residual (reverse) edges, and stop when t is unreachable.
 * addEdge(u, v, c) adds u $\to$ v with capacity c (rc = reverse capacity, set rc = c for an undirected edge).
 * After calc, leftOfMinCut(u) tells which side of a min cut u is on.
 * Time: O(V E^2)
 */
#pragma once
struct EdmondsKarp {
  struct Edge { int v, rev; long long c; };
  vector<vector<Edge>> adj;
  vector<pair<int, int>> par; // par[v] = {u, index of edge u->v} in the last BFS
  EdmondsKarp(int n) : adj(n) {}
  void addEdge(int u, int v, long long c, long long rc = 0) {
    adj[u].push_back({v, (int)adj[v].size(), c});
    adj[v].push_back({u, (int)adj[u].size() - 1, rc});
  }
  long long calc(int s, int t) {
    assert(s != t);
    long long flow = 0; int n = adj.size();
    while (true) {
      // BFS in the residual graph
      par.assign(n, {-1, -1}); par[s] = {s, -1};
      queue<int> q; q.push(s);
      while (!q.empty() && par[t].first == -1) {
        int u = q.front(); q.pop();
        for (int i = 0; i < (int)adj[u].size(); i++) {
          Edge& e = adj[u][i];
          if (e.c > 0 && par[e.v].first == -1) par[e.v] = {u, i}, q.push(e.v);
        }
      }
      if (par[t].first == -1) return flow; // no augmenting path left
      long long f = LLONG_MAX; // bottleneck of the path
      for (int v = t; v != s; v = par[v].first)
        f = min(f, adj[par[v].first][par[v].second].c);
      for (int v = t; v != s; v = par[v].first) {
        Edge& e = adj[par[v].first][par[v].second];
        e.c -= f, adj[v][e.rev].c += f;
      }
      flow += f;
    }
  }
  // after calc: true iff u is on the s side of a minimum cut
  bool leftOfMinCut(int u) { return par[u].first != -1; }
};
