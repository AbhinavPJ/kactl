/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source: tinyKACTL
 * Description: Returns twice the signed area of a polygon.
 *  Clockwise enumeration gives negative area. Integer coordinates use long long products.
 * Status: Stress-tested and tested on kattis:polygonarea
 */
#pragma once

using PointLL = pair<long long, long long>;
using PointD = pair<double, double>;
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }

long long polygonArea2(const vector<PointLL> &v) {
  long long a = cross(v.back(), v[0]);
  for (int i = 0; i < (static_cast<int>((v).size()) - 1); ++i)
    a += cross(v[i], v[i + 1]);
  return a;
}

double polygonArea2(const vector<PointD> &v) {
  double a = cross(v.back(), v[0]);
  for (int i = 0; i < (static_cast<int>((v).size()) - 1); ++i)
    a += cross(v[i], v[i + 1]);
  return a;
}
