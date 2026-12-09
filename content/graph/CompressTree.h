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

struct CompressTreeRMQ {
  vector<vector<int>> jmp;
  CompressTreeRMQ(const vector<int> &v) : jmp(1, v) {
    for (int pw = 1, k = 1; pw * 2 <= static_cast<int>(v.size()); pw *= 2, ++k) {
      jmp.emplace_back(static_cast<int>(v.size()) - pw * 2 + 1);
      for (int j = 0; j < static_cast<int>(jmp[k].size()); ++j)
        jmp[k][j] = min(jmp[k - 1][j], jmp[k - 1][j + pw]);
    }
  }
  int query(int a, int b) {
    assert(a < b);
    int dep = 31 - __builtin_clz(b - a);
    return min(jmp[dep][a], jmp[dep][b - (1 << dep)]);
  }
};
struct CompressTreeLCA {
  int T = 0;
  vector<int> time, path, ret;
  CompressTreeRMQ rmq;
  CompressTreeLCA(vector<vector<int>> &C)
      : time(static_cast<int>(C.size())), rmq((dfs(C, 0, -1), ret)) {}
  void dfs(vector<vector<int>> &C, int v, int par) {
    time[v] = T++;
    for (int y : C[v])
      if (y != par) {
        path.push_back(v), ret.push_back(time[v]);
        dfs(C, y, v);
      }
  }
  int lca(int a, int b) {
    if (a == b)
      return a;
    tie(a, b) = minmax(time[a], time[b]);
    return path[rmq.query(a, b)];
  }
};

vector<pair<int, int>> compressTree(CompressTreeLCA &lca, const vector<int> &subset) {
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
