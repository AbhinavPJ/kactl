/**
 * Author: Johan Sannemo
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Binary lifting for LCA queries. Call dfs(root, -1) first. tin[v] is the dfs entry time of v.
 * Time: construction $O(N \log N)$, queries $O(\log N)$
 */
#pragma once
struct BinaryLCA {
  int n, lim; vector<vector<int>> adj;
  vector<int> depth, tin; // tin = dfs entry time
  int T = 0; vector<vector<int>> lca;
  BinaryLCA(int n1, vector<vector<int>> &adjList) {
    n = n1; lim = (int)log2(n)+1;
    adj = adjList; depth.resize(n, 0);
    tin.resize(n); lca.assign(n, vector<int>(lim, -1));
  }
  void dfs(int u, int p) { //starting from node 1
    tin[u] = T++; lca[u][0] = p;
    for (int i = 1; i < lim; ++i)
      if (lca[u][i - 1] != -1)
        lca[u][i] = lca[lca[u][i - 1]][i - 1];
    for (int v : adj[u]) if (v != p)
      depth[v] = depth[u] + 1, dfs(v, u);
  }
  int getLCA(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int i = 0; i < lim; ++i)
      if ((diff >> i) & 1) u = lca[u][i];
    if (u == v) return u;
    for (int i = lim - 1; i >= 0; --i)
      if (lca[u][i]!=-1&&lca[u][i]!=lca[v][i])
        u = lca[u][i], v = lca[v][i];
    return lca[u][0];
  }
};
