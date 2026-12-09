/**
 * Author: chilli, Takanori MAEHARA
 * Date: 2019-10-31
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/geometry/_geom.cc#L744
 * Description: Returns the area of the intersection of a circle with a
 * ccw polygon.
 * Time: O(n)
 * Status: Tested on GNYR 2019 Gerrymandering, stress-tested
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline double dot(P a, P b) { return a.first * b.first + a.second * b.second; }
inline double norm(P a) { return dot(a, a); }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }

double circlePoly(P c, double r, vector<P> ps) {
  auto angle = [](P p, P q) { return atan2(cross(p, q), dot(p, q)); };
  auto tri = [&](P p, P q) {
    auto r2 = r * r / 2;
    P d = subD(q, p);
    auto a = dot(d, p) / norm(d), b = (norm(p) - r * r) / norm(d);
    auto det = a * a - b;
    if (det <= 0)
      return angle(p, q) * r2;
    auto s = max(0., -a - sqrt(det)), t = min(1., -a + sqrt(det));
    if (t < 0 || 1 <= s)
      return angle(p, q) * r2;
    P u = addD(p, scaleD(d, s)), v = addD(q, scaleD(d, t - 1));
    return angle(p, u) * r2 + cross(u, v) / 2 + angle(v, q) * r2;
  };
  auto sum = 0.0;
  for (int i = 0; i < (static_cast<int>((ps).size())); ++i)
    sum += tri(subD(ps[i], c), subD(ps[(i + 1) % static_cast<int>((ps).size())], c));
  return sum;
}
