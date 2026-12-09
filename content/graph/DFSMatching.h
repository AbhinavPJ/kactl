/**
 * Author: Lukas Polacek
 * Date: 2009-10-28
 * License: CC0
 * Source:
 * Description: Simple bipartite matching. adj[u] lists the right-side neighbours v of left node u.
 * match should be a vector of -1's with the size of the right side; afterwards match[v] is the left node matched to v, or -1.
 * Returns the size of the matching.
 * Time: O(VE)
 * Usage: vector<int> match(m, -1); dfsMatching(adj, match);
 * Status: works
 */
#pragma once
bool find(int v, vector<vector<int>> &adj, vector<int> &match, vector<int> &vis) {
  if (match[v] == -1) return 1;
  vis[v] = 1; int u = match[v];
  for (int v2 : adj[u])
    if (!vis[v2] && find(v2, adj, match, vis)) {
      match[v2] = u; return 1;
    }
  return 0;
}
int dfsMatching(vector<vector<int>> &adj, vector<int> &match) {
  vector<int> vis;
  for (int u = 0; u < (int)adj.size(); u++) {
    vis.assign(match.size(), 0);
    for (int v : adj[u])
      if (find(v, adj, match, vis)) {
        match[v] = u; break;
      }
  }
  return (int)match.size() - (int)count(match.begin(), match.end(), -1);
}
