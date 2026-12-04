/**
 * Author: Simon Lindholm
 * Date: 2016-01-14
 * License: CC0
 * Description: Given a rooted tree and a subset S of nodes, compute the minimal
 * subtree that contains all the nodes by adding all (at most $|S|-1$)
 * pairwise LCA's and compressing edges.
 * Returns a list of (par, orig\_index) representing a tree rooted at 0.
 * The root points to itself.
 * Time: $O(|S| \log |S|)$
 * Status: Tested at CodeForces
 */
#pragma once

#include "LCA.h"

vector<pair<int, int>> compressTree(LCA &lca, const vector<int> &subset) {
  static vector<int> rev;
  rev.resize(static_cast<int>((lca.time).size()));
  vector<int> li = subset, &T = lca.time;
  auto cmp = [&](int a, int b) { return T[a] < T[b]; };
  sort(begin(li), end(li), cmp);
  int m = static_cast<int>((li).size()) - 1;
  for (int i = 0; i < (m); ++i) {
    int a = li[i], b = li[i + 1];
    li.push_back(lca.lca(a, b));
  }
  sort(begin(li), end(li), cmp);
  li.erase(unique(begin(li), end(li)), li.end());
  for (int i = 0; i < (static_cast<int>((li).size())); ++i)
    rev[li[i]] = i;
  vector<pair<int, int>> ret = {pair<int, int>(0, li[0])};
  for (int i = 0; i < (static_cast<int>((li).size()) - 1); ++i) {
    int a = li[i], b = li[i + 1];
    ret.emplace_back(rev[lca.lca(a, b)], b);
  }
  return ret;
}
