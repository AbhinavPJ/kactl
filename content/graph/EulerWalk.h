/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: folklore
 * Description: Euler path/cycle (uses every edge exactly once) by Hierholzer's algorithm.
 * adj[u] holds (v, edge id), ids 0..m-1. Undirected: add {v, i} to adj[u] and {u, i} to adj[v];
 * directed: only to adj[u]. Returns the nodes of the walk starting at s, or an empty list if none exists.
 * For a path (not cycle) s must be an odd-degree node (undirected) or have out-deg = in-deg + 1 (directed).
 * Time: O(V + E)
 */
#pragma once
vector<int> eulerWalk(vector<vector<pair<int, int>>> &adj, int m, int s = 0) {
  int n = adj.size();
  vector<int> deg(n), it(n), used(m), ret, st = {s};
  deg[s]++; // to allow Euler paths, not just cycles
  while (!st.empty()) {
    int u = st.back();
    if (it[u] == (int)adj[u].size()) { ret.push_back(u); st.pop_back(); continue; }
    auto [v, id] = adj[u][it[u]++];
    if (!used[id]) deg[u]--, deg[v]++, used[id] = 1, st.push_back(v);
  }
  for (int x : deg) if (x < 0 || (int)ret.size() != m + 1) return {};
  return {ret.rbegin(), ret.rend()};
}
