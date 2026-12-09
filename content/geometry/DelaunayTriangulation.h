/**
 * Author: Mattias de Zalenski
 * Date: Unknown
 * Source: Geometry in C
 * Description: Computes the Delaunay triangulation of a set of points.
 *  Each circumcircle contains none of the input points.
 *  If any three points are collinear or any four are on the same circle, behavior is undefined.
 * Time: O(n^2)
 * Status: stress-tested
 */
#pragma once

using PointLL = pair<long long, long long>;
inline PointLL subLL(PointLL a, PointLL b) { return {a.first - b.first, a.second - b.second}; }
inline long long norm(PointLL a) { return a.first * a.first + a.second * a.second; }
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline long long cross(PointLL a, PointLL b, PointLL c) { return cross(subLL(b, a), subLL(c, a)); }

using DelaunayPoint3D = array<double, 3>;
inline DelaunayPoint3D delaunaySub3(DelaunayPoint3D a, DelaunayPoint3D b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
inline DelaunayPoint3D delaunayScale3(DelaunayPoint3D a, double k) { return {a[0] * k, a[1] * k, a[2] * k}; }
inline double delaunayDot3(DelaunayPoint3D a, DelaunayPoint3D b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline DelaunayPoint3D delaunayCross3(DelaunayPoint3D a, DelaunayPoint3D b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}
struct DelaunayPR {
  void ins(int x) { (a == -1 ? a : b) = x; }
  void rem(int x) { (a == x ? a : b) = -1; }
  int cnt() { return (a != -1) + (b != -1); }
  int a, b;
};
struct DelaunayFace {
  DelaunayPoint3D q;
  int a, b, c;
};
vector<DelaunayFace> delaunayHull3d(const vector<DelaunayPoint3D> &A) {
  assert(static_cast<int>((A).size()) >= 4);
  vector<vector<DelaunayPR>> E(static_cast<int>((A).size()),
                       vector<DelaunayPR>(static_cast<int>((A).size()), {-1, -1}));
  vector<DelaunayFace> FS;
  auto mf = [&](int i, int j, int k, int l) {
    DelaunayPoint3D q = delaunayCross3(delaunaySub3(A[j], A[i]), delaunaySub3(A[k], A[i]));
    if (delaunayDot3(q, A[l]) > delaunayDot3(q, A[i]))
      q = delaunayScale3(q, -1);
    DelaunayFace f{q, i, j, k};
    E[f.a][f.b].ins(k);
    E[f.a][f.c].ins(j);
    E[f.b][f.c].ins(i);
    FS.push_back(f);
  };
  for (int i = 0; i < 4; ++i)
    for (int j = i + 1; j < 4; ++j)
      for (int k = j + 1; k < 4; ++k)
        mf(i, j, k, 6 - i - j - k);
  for (int i = 4; i < static_cast<int>(A.size()); ++i) {
    for (int j = 0; j < static_cast<int>(FS.size()); ++j) {
      DelaunayFace f = FS[j];
      if (delaunayDot3(f.q, A[i]) > delaunayDot3(f.q, A[f.a])) {
        E[f.a][f.b].rem(f.c);
        E[f.a][f.c].rem(f.b);
        E[f.b][f.c].rem(f.a);
        swap(FS[j--], FS.back());
        FS.pop_back();
      }
    }
    int nw = static_cast<int>(FS.size());
    for (int j = 0; j < nw; ++j) {
      DelaunayFace f = FS[j];
      if (E[f.a][f.b].cnt() != 2)
        mf(f.a, f.b, i, f.c);
      if (E[f.a][f.c].cnt() != 2)
        mf(f.a, f.c, i, f.b);
      if (E[f.b][f.c].cnt() != 2)
        mf(f.b, f.c, i, f.a);
    }
  }
  for (DelaunayFace &it : FS)
    if (delaunayDot3(delaunayCross3(delaunaySub3(A[it.b], A[it.a]), delaunaySub3(A[it.c], A[it.a])), it.q) <= 0)
      swap(it.c, it.b);
  return FS;
}

void delaunay(vector<PointLL>& ps, function<void(int, int, int)> trifun) {
	if (sz(ps) == 3) { int d = (cross(ps[0], ps[1], ps[2]) < 0);
		trifun(0,1+d,2-d); }
	vector<DelaunayPoint3D> p3;
	for (PointLL p : ps) p3.push_back({(double)p.first, (double)p.second, (double)norm(p)});
	if (sz(ps) > 3) for(auto t:delaunayHull3d(p3)) if (delaunayDot3(delaunayCross3(delaunaySub3(p3[t.b], p3[t.a]),
			delaunaySub3(p3[t.c], p3[t.a])), DelaunayPoint3D{0, 0, 1}) < 0)
		trifun(t.a, t.c, t.b);
}
