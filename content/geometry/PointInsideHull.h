/**
 * Author: chilli
 * Date: 2019-05-17
 * License: CC0
 * Source: https://github.com/ngthanhtrung23/ACM_Notebook_new
 * Description: Determine whether a PointLL t lies inside a convex hull (CCW
 * order, with no collinear points). Returns true if point lies within
 * the hull. If strict is true, points on the boundary aren't included.
 * Usage:
 * Status: stress-tested
 * Time: O(\log N)
 */
#pragma once

using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline long long dot(P a, P b) { return a.first * b.first + a.second * b.second; }
inline long long cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline long long cross(P a, P b, P c) { return cross(subLL(b, a), subLL(c, a)); }
inline int sgn(long long x) { return (x > 0) - (x < 0); }
inline bool onSegment(P s, P e, P p) { return cross(p, s, e) == 0 && dot(subLL(s, p), subLL(e, p)) <= 0; }
inline int sideOf(P s, P e, P p) { return sgn(cross(s, e, p)); }

bool inHull(const vector<P> &l, P p, bool strict = true) {
  int a = 1, b = static_cast<int>((l).size()) - 1, r = !strict;
  if (static_cast<int>((l).size()) < 3)
    return r && onSegment(l[0], l.back(), p);
  if (sideOf(l[0], l[a], l[b]) > 0)
    swap(a, b);
  if (sideOf(l[0], l[a], p) >= r || sideOf(l[0], l[b], p) <= -r)
    return false;
  while (abs(a - b) > 1) {
    int c = (a + b) / 2;
    (sideOf(l[0], l[c], p) > 0 ? b : a) = c;
  }
  return sgn(cross(l[a], l[b], p)) < r;
}
