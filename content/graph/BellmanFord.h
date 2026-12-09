/**
 * Author: Simon Lindholm
 * Date: 2015-02-23
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Bellman-Ford_algorithm
 * Description: Shortest paths from $s$ with possibly negative weights. edges holds \{w, u, v\} on nodes 0..n-1.
 * Returns d: d[v] = inf if unreachable, -inf if reachable through a negative cycle. par[v] is the previous node on a shortest path.
 * Assumes $V^2 \max |w_i| < \tilde{} 2^{63}$.
 * Time: O(VE)
 * Status: Tested on kattis:shortestpath3
 */
#pragma once
const long long inf = LLONG_MAX;
vector<long long> bellmanFord(int n, vector<array<long long, 3>> edges, int s, vector<int>& par) {
  vector<long long> d(n, inf); par.assign(n, -1); d[s] = 0;
  auto key = [](auto& e) { return e[1] < e[2] ? e[1] : -e[1]; };
  sort(edges.begin(), edges.end(), [&](auto& a, auto& b) { return key(a) < key(b); });
  int lim = n / 2 + 2; // /3+100 with shuffled vertices
  for (int i = 0; i < lim; i++)
    for (auto [w, u, v] : edges) {
      if (abs(d[u]) == inf) continue;
      long long nd = d[u] + w;
      if (nd < d[v]) par[v] = u, d[v] = i < lim - 1 ? nd : -inf;
    }
  for (int i = 0; i < lim; i++)
    for (auto [w, u, v] : edges)
      if (d[u] == -inf) d[v] = -inf;
  return d;
}
