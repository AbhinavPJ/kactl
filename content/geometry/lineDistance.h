/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source: Basic math
 * Description:\\
\begin{minipage}{75mm}
Returns the signed distance between point p and the line containing points a and b.
Positive value on left side and negative on right as seen from a towards b. a==b gives nan.
The 2D overload uses PointD and returns a signed distance; the 3D overload uses Point3D and returns a non-negative distance.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/lineDistance}
\end{minipage}
 * Status: tested
 */
#pragma once

using PointD = pair<double, double>;
using Point3D = array<double, 3>;
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double norm(PointD a) { return a.first * a.first + a.second * a.second; }
inline Point3D sub3(Point3D a, Point3D b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
inline double dot3(Point3D a, Point3D b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline Point3D cross3(Point3D a, Point3D b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

double lineDist(PointD a, PointD b, PointD p) {
  return cross(subD(b, a), subD(p, a)) / sqrt(norm(subD(b, a)));
}

double lineDist(Point3D a, Point3D b, Point3D p) {
  Point3D c = cross3(sub3(b, a), sub3(p, a));
  return sqrt(dot3(c, c)) / sqrt(dot3(sub3(b, a), sub3(b, a)));
}
