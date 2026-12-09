/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Single-source shortest paths with non-negative weights.
 * adj[u] holds (v, w) pairs. Unreachable nodes get LLONG\_MAX.
 * Time: O((V + E) \log V)
 */
#pragma once
vector<long long> dijkstra(vector<vector<pair<int, long long>>>& adj, int s) {
  vector<long long> d(adj.size(), LLONG_MAX);
  priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
  d[s] = 0; pq.push({0, s});
  while (!pq.empty()) {
    auto [du, u] = pq.top(); pq.pop();
    if (du != d[u]) continue; // stale entry
    for (auto [v, w] : adj[u])
      if (du + w < d[v]) d[v] = du + w, pq.push({d[v], v});
  }
  return d;
}
