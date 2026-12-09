/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source:
 * Description:\\
\begin{minipage}{75mm}
 Returns a vector with the vertices of a polygon with everything to the left of the line going from s to e cut away.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-6mm}
\includegraphics[width=\textwidth]{content/geometry/PolygonCut}
\vspace{-6mm}
\end{minipage}
 * Usage:
 * 	vector<P> p = ...;
 * 	p = polygonCut(p, {0,0}, {1,0});
 * Status: tested but not extensively
 */
#pragma once

using P = pair<double, double>;
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline double cross(P a, P b, P c) { return cross(subD(b, a), subD(c, a)); }

vector<P> polygonCut(const vector<P> &poly, P s, P e) {
  vector<P> res;
  for (int i = 0; i < (static_cast<int>((poly).size())); ++i) {
    P cur = poly[i], prev = i ? poly[i - 1] : poly.back();
    auto a = cross(s, e, cur), b = cross(s, e, prev);
    if ((a < 0) != (b < 0))
      res.push_back(addD(cur, scaleD(subD(prev, cur), a / (a - b))));
    if (a < 0)
      res.push_back(cur);
  }
  return res;
}
