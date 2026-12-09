/**
 * Author: Benjamin Qi, Oleksandr Kulkov, chilli
 * Date: 2020-01-12
 * License: CC0
 * Source: https://codeforces.com/blog/entry/53170, https://github.com/bqi343/USACO/blob/master/Implementations/content/graphs%20(12)/Trees%20(10)/HLD%20(10.3).h
 * Description: Decomposes a tree into vertex disjoint heavy paths and light
 * edges such that the path from any leaf to the root contains at most log(n)
 * light edges. Uses LazySegmentTree: range add on paths, range min queries
 * on paths and subtrees (all values start at 0).
 * Takes as input the full adjacency list. VALS\_EDGES being true means that
 * values are stored in the edges, as opposed to the nodes. All values
 * Root must be 0.
 * Time: O((\log N)^2)
 * Status: stress-tested against old HLD
 */
#pragma once
#include "../data-structures/LazySegmentTree.h"
template <bool VALS_EDGES> struct HLD {
  int N, tim = 0; vector<vector<int>> adj;
  vector<int> par, siz, rt, pos, init;
  LazySegmentTree tree;
  HLD(vector<vector<int>> adj_)
    : N(adj_.size()), adj(adj_), par(N, -1),
    siz(N,1),rt(N),pos(N),init(N),tree(init) {
    dfsSz(0); dfsHld(0);
  }
  void dfsSz(int v) {
    for (int &u : adj[v]) {
      adj[u].erase(find(begin(adj[u]), end(adj[u]), v));
      par[u] = v; dfsSz(u); siz[v] += siz[u];
      if (siz[u] > siz[adj[v][0]]) swap(u, adj[v][0]);
    }
  }
  void dfsHld(int v) {
    pos[v] = tim++;
    for (int u : adj[v])
      rt[u]=u==adj[v][0]?rt[v]:u, dfsHld(u);
  }
  template <class B> void process(int u, int v, B op) {
    for (;; v = par[rt[v]]) {
      if (pos[u] > pos[v]) swap(u, v);
      if (rt[u] == rt[v]) break;
      op(pos[rt[v]], pos[v] + 1);
    }
    op(pos[u] + VALS_EDGES, pos[v] + 1);
  }
  void modifyPath(int u, int v, int val) {
    process(u, v, [&](int l, int r) { if (l < r) tree.updateRange(l, r - 1, val); });
  }
  long long queryPath(int u, int v) { // min, like LazySegmentTree
    long long res = LLONG_MAX;
    process(u,v,[&](int l,int r) { if (l<r) res = min(res, tree.queryRange(l, r-1)); });
    return res;
  }
  long long querySubtree(int v) { // modifySubtree is similar
    return tree.queryRange(pos[v] + VALS_EDGES, pos[v] + siz[v] - 1);
  }
};
