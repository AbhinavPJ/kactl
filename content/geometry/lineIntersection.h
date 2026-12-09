/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-05-05
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description:\\
\begin{minipage}{75mm}
If a unique intersection point of the lines going through s1,e1 and s2,e2 exists \{1, point\} is returned.
If no intersection point exists \{0, (0,0)\} is returned and if infinitely many exists \{-1, (0,0)\} is returned.
Input points and returned intersections use pair<double, double>.
Floating-point precision limits the accuracy of the returned intersection.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/lineIntersection}
\end{minipage}
 * Usage:
 * 	auto res = lineInter(s1,e1,s2,e2);
 * 	if (res.first == 1)
 * 		cout << "intersection point at " << res.second << endl;
 * Status: stress-tested, and tested through half-plane tests
 */
#pragma once

using PointD = pair<double, double>;
inline PointD addD(PointD a, PointD b) { return {a.first + b.first, a.second + b.second}; }
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline PointD scaleD(PointD a, double k) { return {a.first * k, a.second * k}; }
inline PointD divD(PointD a, double k) { return {a.first / k, a.second / k}; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }

pair<int, PointD> lineInter(PointD s1, PointD e1, PointD s2, PointD e2) {
  auto d = cross(subD(e1, s1), subD(e2, s2));
  if (d == 0) // if parallel
    return {-(cross(s1, e1, s2) == 0), {0, 0}};
  auto p = cross(s2, e1, e2), q = cross(s2, e2, s1);
  return {1, divD(addD(scaleD(s1, p), scaleD(e1, q)), d)};
}
