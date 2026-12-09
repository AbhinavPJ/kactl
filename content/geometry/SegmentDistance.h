/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source:
 * Description:\\
\begin{minipage}{75mm}
Returns the shortest distance between point p and the line segment from point s to e.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-10mm}
\includegraphics[width=\textwidth]{content/geometry/SegmentDistance}
\end{minipage}
 * Usage: 
 * 	pair<double, double> a, b{2,2}, p{1,1};
 * 	bool onSegment = segDist(a,b,p) < 1e-10;
 * Status: tested
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P scaleD(P a, double k) { return {a.first * k, a.second * k}; }
inline double dot(P a, P b) { return a.first * b.first + a.second * b.second; }
inline double norm(P a) { return dot(a, a); }

double segDist(P s, P e, P p) {
  if (s == e)
    return sqrt(norm(subD(p, s)));
  auto d = norm(subD(e, s)), t = min(d, max(.0, dot(subD(p, s), subD(e, s))));
  return sqrt(norm(subD(scaleD(subD(p, s), d), scaleD(subD(e, s), t)))) / d;
}
