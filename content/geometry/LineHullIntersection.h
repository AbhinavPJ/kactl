/**
 * Author: Oleksandr Bacherikov, chilli
 * Date: 2019-05-07
 * License: Boost Software License
 * Source: https://github.com/AlCash07/ACTL/blob/master/include/actl/geometry/algorithm/intersect/line_convex_polygon.hpp
 * Description: Line-convex polygon intersection. The polygon must be ccw and have no collinear points.
 * lineHull(line, poly) returns a pair describing the intersection of a line with the polygon:
 *  \begin{itemize*}
 *    \item $(-1, -1)$ if no collision,
 *    \item $(i, -1)$ if touching the corner $i$,
 *    \item $(i, i)$ if along side $(i, i+1)$,
 *    \item $(i, j)$ if crossing sides $(i, i+1)$ and $(j, j+1)$.
 *  \end{itemize*}
 *  In the last case, if a corner $i$ is crossed, this is treated as happening on side $(i, i+1)$.
 *  The points are returned in the same order as the line hits the polygon.
 * \texttt{extrVertex} returns the point of a hull with the max projection onto a line.
 * Time: O(\log n)
 * Status: stress-tested
 */
#pragma once

using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P perpLL(P a) { return {-a.second, a.first}; }
inline long long cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline long long cross(P a, P b, P c) { return cross(subLL(b, a), subLL(c, a)); }
inline int sgn(long long x) { return (x > 0) - (x < 0); }

int extrVertex(vector<P> &poly, P dir) {
  int n = static_cast<int>((poly).size()), lo = 0, hi = n;
  auto cmp = [&](int i, int j) {
    return sgn(cross(perpLL(dir), subLL(poly[i % n], poly[j % n])));
  };
  auto isExtrVertex = [&](int i) {
    return cmp(i + 1, i) >= 0 && cmp(i, i - 1 + n) < 0;
  };
  if (isExtrVertex(0))
    return 0;
  while (lo + 1 < hi) {
    int m = (lo + hi) / 2;
    if (isExtrVertex(m))
      return m;
    int ls = cmp(lo + 1, lo), ms = cmp(m + 1, m);
    (ls < ms || (ls == ms && ls == cmp(lo, m)) ? hi : lo) = m;
  }
  return lo;
}

array<int, 2> lineHull(P a, P b, vector<P> &poly) {
  int endA = extrVertex(poly, perpLL(subLL(a, b)));
  int endB = extrVertex(poly, perpLL(subLL(b, a)));
  auto cmpLine = [&](int i) { return sgn(cross(a, poly[i], b)); };
  if (cmpLine(endA) < 0 || cmpLine(endB) > 0)
    return {-1, -1};
  array<int, 2> res;
  for (int i = 0; i < (2); ++i) {
    int lo = endB, hi = endA, n = static_cast<int>((poly).size());
    while ((lo + 1) % n != hi) {
      int m = ((lo + hi + (lo < hi ? 0 : n)) / 2) % n;
      (cmpLine(m) == cmpLine(endB) ? lo : hi) = m;
    }
    res[i] = (lo + !cmpLine(hi)) % n;
    swap(endA, endB);
  }
  if (res[0] == res[1])
    return {res[0], -1};
  if (!cmpLine(res[0]) && !cmpLine(res[1]))
    switch ((res[0] - res[1] + static_cast<int>((poly).size()) + 1) %
            static_cast<int>((poly).size())) {
    case 0:
      return {res[0], res[0]};
    case 2:
      return {res[1], res[1]};
    }
  return res;
}
