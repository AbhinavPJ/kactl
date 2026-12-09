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

bool minVertexCoverFind(int j, vector<vector<int>> &g, vector<int> &btoa, vector<int> &vis) {
  if (btoa[j] == -1)
    return 1;
  vis[j] = 1;
  int di = btoa[j];
  for (int e : g[di])
    if (!vis[e] && minVertexCoverFind(e, g, btoa, vis)) {
      btoa[e] = di;
      return 1;
    }
  return 0;
}
int minVertexCoverMatching(vector<vector<int>> &g, vector<int> &btoa) {
  vector<int> vis;
  for (int i = 0; i < static_cast<int>(g.size()); ++i) {
    vis.assign(static_cast<int>(btoa.size()), 0);
    for (int j : g[i])
      if (minVertexCoverFind(j, g, btoa, vis)) {
        btoa[j] = i;
        break;
      }
  }
  return static_cast<int>(btoa.size()) - (int)count(begin(btoa), end(btoa), -1);
}

vector<int> cover(vector<vector<int>> &g, int n, int m) {
  vector<int> match(m, -1);
  int res = minVertexCoverMatching(g, match);
  vector<bool> lfound(n, true), seen(m);
  for (int it : match)
    if (it != -1)
      lfound[it] = false;
  vector<int> q, cover;
  for (int i = 0; i < (n); ++i)
    if (lfound[i])
      q.push_back(i);
  while (!q.empty()) {
    int i = q.back();
    q.pop_back();
    lfound[i] = 1;
    for (int e : g[i])
      if (!seen[e] && match[e] != -1) {
        seen[e] = true;
        q.push_back(match[e]);
      }
  }
  for (int i = 0; i < (n); ++i)
    if (!lfound[i])
      cover.push_back(i);
  for (int i = 0; i < (m); ++i)
    if (seen[i])
      cover.push_back(n + i);
  assert(static_cast<int>((cover).size()) == res);
  return cover;
}
