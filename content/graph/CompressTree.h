/**
 * Author: Simon Lindholm
 * Date: 2016-01-14
 * License: CC0
 * Description: Given a rooted tree and a subset S of nodes, compute the minimal
 * subtree that contains all the nodes by adding all (at most $|S|-1$)
 * pairwise LCA's and compressing edges.
 * Returns a list of (par, orig\_index) representing a tree rooted at 0.
 * The root points to itself. Uses BinaryLCA (after dfs).
 * Time: $O(|S| \log |S|)$
 * Status: Tested at CodeForces
 */
#pragma once
#include "BinaryLifting.h"
vector<pair<int, int>> compressTree(BinaryLCA &lca, const vector<int> &subset) {
  static vector<int> rev; rev.resize(lca.n);
  vector<int> li = subset, &T = lca.tin;
  auto cmp = [&](int a, int b) { return T[a] < T[b]; };
  sort(begin(li), end(li), cmp);
  int m = (int)li.size() - 1;
  for (int i = 0; i < m; ++i)
    li.push_back(lca.getLCA(li[i],li[i+1]));
  sort(begin(li), end(li), cmp);
  li.erase(unique(begin(li),end(li)),li.end());
  for (int i = 0; i < (int)li.size(); ++i)
    rev[li[i]] = i;
  vector<pair<int, int>> ret = {{0, li[0]}};
  for (int i = 0; i < (int)li.size()-1; ++i)
    ret.emplace_back(rev[lca.getLCA(li[i],li[i+1])], li[i+1]);
  return ret;
}
