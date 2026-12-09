/**
 * Author: Johan Sannemo, Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Description: Finds a minimum vertex cover in a bipartite graph.
 *  The size is the same as the size of a maximum matching, and
 *  the complement is a maximum independent set.
 * Status: stress-tested
 */
#pragma once
#include "DFSMatching.h"
vector<int> cover(vector<vector<int>> &adj, int n, int m) {
  vector<int> match(m, -1);
  int res = dfsMatching(adj, match);
  vector<bool> lfound(n, true), seen(m);
  for (int u : match)
    if (u != -1) lfound[u] = false;
  vector<int> q, cover;
  for (int u = 0; u < n; u++)
    if (lfound[u]) q.push_back(u);
  while (!q.empty()) {
    int u = q.back(); q.pop_back();
    lfound[u] = 1;
    for (int v : adj[u])
      if (!seen[v] && match[v] != -1)
        seen[v] = true, q.push_back(match[v]);
  }
  for (int u = 0; u < n; u++)
    if (!lfound[u]) cover.push_back(u);
  for (int v = 0; v < m; v++)
    if (seen[v]) cover.push_back(n + v);
  assert((int)cover.size() == res);
  return cover;
}
