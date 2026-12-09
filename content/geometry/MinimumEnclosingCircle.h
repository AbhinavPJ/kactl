/**
 * Author: Andrew He, chilli
 * Date: 2019-05-07
 * License: CC0
 * Source: folklore
 * Description: Computes the minimum circle that encloses a set of points.
 * Time: expected O(n)
 * Status: stress-tested
 */
#pragma once

using P = pair<double, double>;
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline P divD(P a, double k) { return {a.first / k, a.second / k}; }
inline P perpD(P a) { return {-a.second, a.first}; }
inline double norm(P a) { return a.first * a.first + a.second * a.second; }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }
P circumcenter(P A, P B, P C) {
  P b = subD(C, A), c = subD(B, A);
  P v = subD(scaleD(b, norm(c)), scaleD(c, norm(b)));
  return addD(A, divD(perpD(v), 2 * cross(b, c)));
}

pair<P, double> mec(vector<P> ps) {
  shuffle(begin(ps), end(ps), mt19937(time(0)));
  P o = ps[0];
  double r = 0, EPS = 1 + 1e-8;
  for (int i = 0; i < (static_cast<int>((ps).size())); ++i)
    if (sqrt(norm(subD(o, ps[i]))) > r * EPS) {
      o = ps[i], r = 0;
      for (int j = 0; j < (i); ++j)
        if (sqrt(norm(subD(o, ps[j]))) > r * EPS) {
          o = scaleD(addD(ps[i], ps[j]), .5);
          r = sqrt(norm(subD(o, ps[i])));
          for (int k = 0; k < (j); ++k)
            if (sqrt(norm(subD(o, ps[k]))) > r * EPS) {
              o = circumcenter(ps[i], ps[j], ps[k]);
              r = sqrt(norm(subD(o, ps[i])));
            }
        }
    }
  return {o, r};
}
