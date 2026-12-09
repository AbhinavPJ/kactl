/**
 * Author: Ulf Lundstrom
 * Date: 2009-04-11
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Circumcircle
 * Description:\\
\begin{minipage}{75mm}
The circumcirle of a triangle is the circle intersecting all three vertices. ccRadius returns the radius of the circle going through points A, B and C and ccCenter returns the center of the same circle.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-2mm}
\includegraphics[width=\textwidth]{content/geometry/circumcircle}
\end{minipage}
 * Status: tested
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

double ccRadius(P A, P B, P C) {
  return sqrt(norm(subD(B, A))) * sqrt(norm(subD(C, B))) * sqrt(norm(subD(A, C))) /
         abs(cross(subD(B, A), subD(C, A))) / 2;
}
P ccCenter(P A, P B, P C) {
  P b = subD(C, A), c = subD(B, A);
  P v = subD(scaleD(b, norm(c)), scaleD(c, norm(b)));
  return addD(A, divD(perpD(v), 2 * cross(b, c)));
}
