/**
 * Author: Stjepan Glavina, chilli
 * Date: 2019-05-05
 * License: Unlicense
 * Source: https://github.com/stjepang/snippets/blob/master/convex_hull.cpp
 * Description:
\\\begin{minipage}{75mm}
Returns a vector of the points of the convex hull in counter-clockwise order.
Points on the edge of the hull between two other points are not considered part of the hull.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-6mm}
\includegraphics[width=\textwidth]{content/geometry/ConvexHull}
\vspace{-6mm}
\end{minipage}
 * Time: O(n \log n)
 * Status: stress-tested, tested with kattis:convexhull
*/
#pragma once

using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline long long cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline long long cross(P a, P b, P c) { return cross(subLL(b, a), subLL(c, a)); }

vector<P> convexHull(vector<P> pts) {
  if (static_cast<int>((pts).size()) <= 1)
    return pts;
  sort(begin(pts), end(pts));
  vector<P> h(static_cast<int>((pts).size()) + 1);
  int s = 0, t = 0;
  for (int it = 2; it--; s = --t, reverse(begin(pts), end(pts)))
    for (P p : pts) {
      while (t >= s + 2 && cross(h[t - 2], h[t - 1], p) <= 0)
        t--;
      h[t++] = p;
    }
  return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}
