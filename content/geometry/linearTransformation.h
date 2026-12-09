/**
 * Author: Per Austrin, Ulf Lundstrom
 * Date: 2009-04-09
 * License: CC0
 * Source:
 * Description:\\
\begin{minipage}{75mm}
 Apply the linear transformation (translation, rotation and scaling) which takes line p0-p1 to line q0-q1 to point r.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-8mm}
\includegraphics[width=\textwidth]{content/geometry/linearTransformation}
\vspace{-2mm}
\end{minipage}
 * Status: not tested
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline P addD(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline P divD(P a, double k) { return {a.first / k, a.second / k}; }
inline double dot(P a, P b) { return a.first * b.first + a.second * b.second; }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline double norm(P a) { return dot(a, a); }

P linearTransformation(P p0, P p1, P q0, P q1, P r) {
  P dp = subD(p1, p0), dq = subD(q1, q0), num{cross(dp, dq), dot(dp, dq)};
  P v{cross(subD(r, p0), num), dot(subD(r, p0), num)};
  return addD(q0, divD(v, norm(dp)));
}
