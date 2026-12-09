/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Kruskal's minimum spanning tree on nodes 1..n. edges holds
 * \{w, u, v\}. Returns the total weight; the chosen edges go into used.
 * If the graph is disconnected this gives a minimum spanning forest.
 * Time: O(E \log E)
 */
#pragma once
#include "../data-structures/UnionFind.h"
long long kruskal(int n,vector<array<long long,3>> edges,vector<array<long long,3>>& used) {
  sort(edges.begin(), edges.end());
  DSU d(n); long long total = 0;
  for (auto& e : edges)
    if (d.find_set(e[1]) != d.find_set(e[2]))
      d.union_sets(e[1], e[2]), total += e[0], used.push_back(e);
  return total;
}
