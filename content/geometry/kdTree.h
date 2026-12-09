/**
 * Author: Stanford
 * Date: Unknown
 * Source: Stanford Notebook
 * Description: KD-tree (2d, can be extended to 3d)
 * Status: Tested on excellentengineers
 */
#pragma once

typedef long long T;
using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline T norm(P a) { return a.first * a.first + a.second * a.second; }
const T INF = numeric_limits<T>::max();

bool on_x(P a, P b) {
  return a.first < b.first;
}
bool on_y(P a, P b) {
  return a.second < b.second;
}

struct Node {
  P pt; // if this is a leaf, the single point in it
  T x0 = INF, x1 = -INF, y0 = INF, y1 = -INF; // bounds
  Node *first = 0, *second = 0;

  T distance(P p) { // min squared distance to a point
    T x = (p.first < x0 ? x0 : p.first > x1 ? x1 : p.first);
    T y = (p.second < y0 ? y0 : p.second > y1 ? y1 : p.second);
    return norm(subLL(P{x, y}, p));
  }

  Node(vector<P> &&vp) : pt(vp[0]) {
    for (P p : vp) {
      x0 = min(x0, p.first);
      x1 = max(x1, p.first);
      y0 = min(y0, p.second);
      y1 = max(y1, p.second);
    }
    if (vp.size() > 1) {
      // split on x if width >= height (not ideal...)
      sort(begin(vp), end(vp), x1 - x0 >= y1 - y0 ? on_x : on_y);
      // divide by taking half the array for each child (not
      // best performance with many duplicates in the middle)
      int half = static_cast<int>((vp).size()) / 2;
      first = new Node({vp.begin(), vp.begin() + half});
      second = new Node({vp.begin() + half, vp.end()});
    }
  }
};

struct KDTree {
  Node *root;
  KDTree(const vector<P> &vp) : root(new Node({begin(vp), end(vp)})) {}

  pair<T, P> search(Node *node, P p) {
    if (!node->first) {
      // uncomment if we should not find the point itself:
      // if (p == node->pt) return {INF, P()};
      return make_pair(norm(subLL(p, node->pt)), node->pt);
    }

    Node *f = node->first, *s = node->second;
    T bfirst = f->distance(p), bsec = s->distance(p);
    if (bfirst > bsec)
      swap(bsec, bfirst), swap(f, s);

    // search closest side first, other side if needed
    auto best = search(f, p);
    if (bsec < best.first) {
      auto candidate = search(s, p);
      if (candidate.first < best.first)
        best = candidate;
    }
    return best;
  }

  // find nearest point to a point, and its squared distance
  // Ties can return any nearest point.
  pair<T, P> nearest(P p) {
    return search(root, p);
  }
};
