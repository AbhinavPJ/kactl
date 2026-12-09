/**
 * Author: Codex
 * Date: 2026-12-09
 * License: CC0
 * Description: Static wavelet tree. query(l, r, x) counts values <= x in the inclusive range [l, r].
 * Usage: WaveletTree wt(a); wt.query(l, r, x);
 * Time: O(log N) per query, O(N log N) construction and memory.
 */
#pragma once

struct WaveletTree {
  struct Node {
    int lo, hi, lc = -1, rc = -1;
    vector<int> pref;
    Node(int lo, int hi) : lo(lo), hi(hi) {}
  };

  vector<int> vals;
  vector<Node> nodes;

  int build(const vector<int> &a, int lo, int hi) {
    int u = static_cast<int>(nodes.size());
    nodes.emplace_back(lo, hi);
    if (lo == hi)
      return u;
    int mid = lo + (hi - lo) / 2;
    vector<int> left, right;
    nodes[u].pref.reserve(a.size() + 1);
    nodes[u].pref.push_back(0);
    for (int x : a) {
      bool goLeft = x <= mid;
      nodes[u].pref.push_back(nodes[u].pref.back() + (goLeft ? 1 : 0));
      (goLeft ? left : right).push_back(x);
    }
    if (!left.empty()) {
      int v = build(left, lo, mid);
      nodes[u].lc = v;
    }
    if (!right.empty()) {
      int v = build(right, mid + 1, hi);
      nodes[u].rc = v;
    }
    return u;
  }

  int countLess(int u, int l, int r, int k) const {
    const Node &node = nodes[u];
    if (l >= r || k <= node.lo)
      return 0;
    if (node.hi < k)
      return r - l;
    int ll = node.pref[l], rr = node.pref[r];
    int res = 0;
    if (node.lc != -1)
      res += countLess(node.lc, ll, rr, k);
    if (node.rc != -1)
      res += countLess(node.rc, l - ll, r - rr, k);
    return res;
  }

  WaveletTree(vector<int> a) {
    vals = a;
    sort(begin(vals), end(vals));
    vals.erase(unique(begin(vals), end(vals)), end(vals));
    if (a.empty())
      return;
    vector<int> rank(a.size());
    for (int i = 0; i < static_cast<int>(a.size()); ++i)
      rank[i] = static_cast<int>(lower_bound(begin(vals), end(vals), a[i]) - begin(vals));
    build(rank, 0, static_cast<int>(vals.size()) - 1);
  }

  int query(int l, int r, int x) const { // count values <= x in [l, r]
    if (nodes.empty())
      return 0;
    int k = static_cast<int>(upper_bound(begin(vals), end(vals), x) - begin(vals));
    return countLess(0, l, r + 1, k);
  }
};
