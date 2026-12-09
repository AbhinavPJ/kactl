/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Returns true iff p lies on the line segment from s to e.
 * Use \texttt{(segDist(s,e,p)<=epsilon)} for floating-point coordinates.
 * Status:
 */
#pragma once

using PointLL = pair<long long, long long>;
using PointD = pair<double, double>;
inline PointLL subLL(PointLL a, PointLL b) { return {a.first - b.first, a.second - b.second}; }
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline long long dot(PointLL a, PointLL b) { return a.first * b.first + a.second * b.second; }
inline double dot(PointD a, PointD b) { return a.first * b.first + a.second * b.second; }
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline long long cross(PointLL a, PointLL b, PointLL c) { return cross(subLL(b, a), subLL(c, a)); }
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }

inline bool onSegment(PointLL s, PointLL e, PointLL p) {
  return cross(p, s, e) == 0 && dot(subLL(s, p), subLL(e, p)) <= 0;
}

inline bool onSegment(PointD s, PointD e, PointD p) {
  return cross(p, s, e) == 0 && dot(subD(s, p), subD(e, p)) <= 0;
}
