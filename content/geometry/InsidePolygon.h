/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Returns true if p lies within the polygon. If strict is true,
 * it returns false for points on the boundary. The algorithm uses
 * products in intermediate steps so watch out for overflow.
 * Time: O(n)
 * Usage:
 * vector<PointLL> v = {{4,4}, {1,2}, {2,1}};
 * bool in = inPolygon(v, {3, 3}, false);
 * Status: stress-tested and tested on kattis:pointinpolygon
 */
#pragma once

using PointLL = pair<long long, long long>;
using PointD = pair<double, double>;
inline PointLL subLL(PointLL a, PointLL b) { return {a.first - b.first, a.second - b.second}; }
inline long long dot(PointLL a, PointLL b) { return a.first * b.first + a.second * b.second; }
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline long long cross(PointLL a, PointLL b, PointLL c) { return cross(subLL(b, a), subLL(c, a)); }
inline bool onSegment(PointLL s, PointLL e, PointLL p) {
  return cross(p, s, e) == 0 && dot(subLL(s, p), subLL(e, p)) <= 0;
}
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline double dot(PointD a, PointD b) { return a.first * b.first + a.second * b.second; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }
inline bool onSegment(PointD s, PointD e, PointD p) {
  return cross(p, s, e) == 0 && dot(subD(s, p), subD(e, p)) <= 0;
}

inline bool inPolygon(vector<PointLL> &p, PointLL a, bool strict = true) {
  int cnt = 0, n = static_cast<int>((p).size());
  for (int i = 0; i < (n); ++i) {
    PointLL q = p[(i + 1) % n];
    if (onSegment(p[i], q, a))
      return !strict;
    cnt ^= ((a.second < p[i].second) - (a.second < q.second)) * cross(a, p[i], q) > 0;
  }
  return cnt;
}
inline bool inPolygon(vector<PointD> &p, PointD a, bool strict = true) {
  int cnt = 0, n = static_cast<int>((p).size());
  for (int i = 0; i < n; ++i) {
    PointD q = p[(i + 1) % n];
    if (onSegment(p[i], q, a))
      return !strict;
    cnt ^= ((a.second < p[i].second) - (a.second < q.second)) * cross(a, p[i], q) > 0;
  }
  return cnt;
}
