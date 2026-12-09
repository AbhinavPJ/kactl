/**
 * Author: chilli, pajenegod
 * Date: 2020-02-20
 * License: CC0
 * Source: Folklore
 * Description: Data structure for computing lowest common ancestors in a tree
 * (with 0 as root). C should be an adjacency list of the tree, either directed
 * or undirected.
 * Time: $O(N \log N + Q)$
 * Status: stress-tested
 */
#pragma once

struct LcaRMQ {
  vector<vector<int>> jmp;
  LcaRMQ(const vector<int> &v) : jmp(1, v) {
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

struct LCA {
  int T = 0;
  vector<int> time, path, ret;
  LcaRMQ rmq;

  LCA(vector<vector<int>> &C)
      : time(static_cast<int>((C).size())), rmq((dfs(C, 0, -1), ret)) {}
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
  // dist(a,b){return depth[a] + depth[b] - 2*depth[lca(a,b)];}
};
