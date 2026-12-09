/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-31
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Finds the external tangents of two circles, or internal if r2 is negated.
 * Can return 0, 1, or 2 tangents -- 0 if one circle contains the other (or overlaps it, in the internal case, or if the circles are the same);
 * 1 if the circles are tangent to each other (in which case .first = .second and the tangent line is perpendicular to the line between the centers).
 * .first and .second give the tangency points at circle 1 and 2 respectively.
 * To find the tangents of a circle with a point set r2 to 0.
 * Status: tested
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline P divD(P a, double k) { return {a.first / k, a.second / k}; }
inline P perpD(P a) { return {-a.second, a.first}; }
inline double norm(P a) { return a.first * a.first + a.second * a.second; }

vector<pair<P, P>> tangents(P c1, double r1, P c2, double r2) {
  P d = subD(c2, c1);
  double dr = r1 - r2, d2 = norm(d), h2 = d2 - dr * dr;
  if (d2 == 0 || h2 < 0)
    return {};
  vector<pair<P, P>> out;
  for (double sign : {-1, 1}) {
    P v = divD(addD(scaleD(d, dr), scaleD(perpD(d), sqrt(h2) * sign)), d2);
    out.push_back({addD(c1, scaleD(v, r1)), addD(c2, scaleD(v, r2))});
  }
  if (h2 == 0)
    out.pop_back();
  return out;
}
