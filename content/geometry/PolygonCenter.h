/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-08
 * License: CC0
 * Source:
 * Description: Returns the center of mass for a polygon.
 * Time: O(n)
 * Status: Tested
 */
#pragma once

using P = pair<double, double>;
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline P divD(P a, double k) { return {a.first / k, a.second / k}; }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }

P polygonCenter(const vector<P> &v) {
  P res{0, 0};
  double A = 0;
  for (int i = 0, j = static_cast<int>((v).size()) - 1;
       i < static_cast<int>((v).size()); j = i++) {
    res = addD(res, scaleD(addD(v[i], v[j]), cross(v[j], v[i])));
    A += cross(v[j], v[i]);
  }
  return divD(divD(res, A), 3);
}
