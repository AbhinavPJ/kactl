/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-04-27
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description:\\
\begin{minipage}{75mm}
If a unique intersection point between the line segments going from s1 to e1 and from s2 to e2 exists then it is returned.
If no intersection point exists an empty vector is returned.
If infinitely many exist a vector with 2 elements is returned, containing the endpoints of the common line segment.
Input points and returned intersections use pair<double, double>.
Floating-point precision limits the accuracy of the returned intersection.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/SegmentIntersection}
\end{minipage}
 * Usage:
 * vector<PointD> inter = segInter(s1,e1,s2,e2);
 * if (static_cast<int>((inter).size())==1)
 *   cout << "segments intersect at " << inter[0] << endl;
 * Status: stress-tested, tested on kattis:intersection
 */
#pragma once

using PointD = pair<double, double>;
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline PointD scaleD(PointD a, double k) { return {a.first * k, a.second * k}; }
inline PointD divD(PointD a, double k) { return {a.first / k, a.second / k}; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }
inline int sgn(double x) { return (x > 0) - (x < 0); }
inline double dot(PointD a, PointD b) { return a.first * b.first + a.second * b.second; }
inline bool onSegment(PointD s, PointD e, PointD p) {
  return cross(p, s, e) == 0 && dot(subD(s, p), subD(e, p)) <= 0;
}

vector<PointD> segInter(PointD a, PointD b, PointD c, PointD d) {
  auto oa = cross(c, d, a), ob = cross(c, d, b), oc = cross(a, b, c), od = cross(a, b, d);
  // Checks if intersection is single non-endpoint point.
  if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
    return {divD(subD(scaleD(a, ob), scaleD(b, oa)), ob - oa)};
  vector<PointD> s;
  if (onSegment(c, d, a))
    s.push_back(a);
  if (onSegment(c, d, b))
    s.push_back(b);
  if (onSegment(a, b, c))
    s.push_back(c);
  if (onSegment(a, b, d))
    s.push_back(d);
  sort(begin(s), end(s), [](PointD a, PointD b) {
    return tie(a.first, a.second) < tie(b.first, b.second);
  });
  s.erase(unique(begin(s), end(s)), end(s));
  return s;
}
