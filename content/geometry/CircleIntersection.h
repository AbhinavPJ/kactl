/**
 * Author: Simon Lindholm
 * Date: 2015-09-01
 * License: CC0
 * Description: Computes the pair of points at which two circles intersect.
 * Returns false in case of no intersection.
 * Status: stress-tested
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline P perpD(P a) { return {-a.second, a.first}; }
inline double norm(P a) { return a.first * a.first + a.second * a.second; }
bool circleInter(P a, P b, double r1, double r2, pair<P, P> *out) {
  if (a == b) {
    assert(r1 != r2);
    return false;
  }
  P vec = subD(b, a);
  double d2 = norm(vec), sum = r1 + r2, dif = r1 - r2,
         p = (d2 + r1 * r1 - r2 * r2) / (d2 * 2), h2 = r1 * r1 - p * p * d2;
  if (sum * sum < d2 || dif * dif > d2)
    return false;
  P mid = addD(a, scaleD(vec, p)), per = scaleD(perpD(vec), sqrt(fmax(0, h2) / d2));
  *out = {addD(mid, per), subD(mid, per)};
  return true;
}
