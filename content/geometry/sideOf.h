/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source:
 * Description: Returns where $p$ is as seen from $s$ towards $e$. 1/0/-1 $\Leftrightarrow$ left/on line/right.
 * If the optional argument $eps$ is given 0 is returned if $p$ is within distance $eps$ from the line.
 * Accepts PointLL or PointD coordinates.
 * It uses products in intermediate steps so watch out for overflow if using int or long long.
 * Usage:
 * 	bool left = sideOf(p1,p2,q)==1;
 * Status: tested
 */
#pragma once

using PointLL = pair<long long, long long>;
using PointD = pair<double, double>;
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline long long cross(PointLL a, PointLL b, PointLL c) {
  return cross(PointLL{b.first - a.first, b.second - a.second},
               PointLL{c.first - a.first, c.second - a.second});
}
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }
inline int sgn(long long x) { return (x > 0) - (x < 0); }
inline int sgn(double x) { return (x > 0) - (x < 0); }
inline double norm(PointD a) { return a.first * a.first + a.second * a.second; }

inline int sideOf(PointLL s, PointLL e, PointLL p) {
  return sgn(cross(s, e, p));
}

inline int sideOf(PointD s, PointD e, PointD p) {
  return sgn(cross(s, e, p));
}

inline int sideOf(PointD s, PointD e, PointD p, double eps) {
  auto a = cross(subD(e, s), subD(p, s));
  double l = sqrt(norm(subD(e, s))) * eps;
  return (a > l) - (a < -l);
}
