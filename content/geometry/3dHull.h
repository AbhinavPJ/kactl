/**
 * Author: Johan Sannemo
 * Date: 2017-04-18
 * Source: derived from https://gist.github.com/msg555/4963794 by Mark Gordon
 * Description: Computes all faces of the 3-dimension hull of a point set.
 *  *No four points must be coplanar*, or else random results will be returned.
 *  All faces will point outwards.
 * Time: O(n^2)
 * Status: tested on SPOJ CH3D
 */
#pragma once

using P3 = array<double, 3>;
inline P3 sub3(P3 a, P3 b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
inline P3 scale3(P3 a, double k) { return {a[0] * k, a[1] * k, a[2] * k}; }
inline double dot3(P3 a, P3 b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline P3 cross3(P3 a, P3 b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

struct PR {
  void ins(int x) {
    (a == -1 ? a : b) = x;
  }
  void rem(int x) {
    (a == x ? a : b) = -1;
  }
  int cnt() {
    return (a != -1) + (b != -1);
  }
  int a, b;
};

struct F {
  P3 q;
  int a, b, c;
};

vector<F> hull3d(const vector<P3> &A) {
  assert(static_cast<int>((A).size()) >= 4);
  vector<vector<PR>> E(static_cast<int>((A).size()),
                       vector<PR>(static_cast<int>((A).size()), {-1, -1}));
  vector<F> FS;
  auto mf = [&](int i, int j, int k, int l) {
    P3 q = cross3(sub3(A[j], A[i]), sub3(A[k], A[i]));
    if (dot3(q, A[l]) > dot3(q, A[i]))
      q = scale3(q, -1);
    F f{q, i, j, k};
    E[f.a][f.b].ins(k);
    E[f.a][f.c].ins(j);
    E[f.b][f.c].ins(i);
    FS.push_back(f);
  };
  for (int i = 0; i < (4); ++i)
    for (int j = i + 1; j < (4); ++j)
      for (int k = j + 1; k < (4); ++k)
        mf(i, j, k, 6 - i - j - k);

  for (int i = 4; i < (static_cast<int>((A).size())); ++i) {
    for (int j = 0; j < (static_cast<int>((FS).size())); ++j) {
      F f = FS[j];
      if (dot3(f.q, A[i]) > dot3(f.q, A[f.a])) {
        E[f.a][f.b].rem(f.c);
        E[f.a][f.c].rem(f.b);
        E[f.b][f.c].rem(f.a);
        swap(FS[j--], FS.back());
        FS.pop_back();
      }
    }
    int nw = static_cast<int>((FS).size());
    for (int j = 0; j < (nw); ++j) {
      F f = FS[j];
      if (E[f.a][f.b].cnt() != 2)
        mf(f.a, f.b, i, f.c);
      if (E[f.a][f.c].cnt() != 2)
        mf(f.a, f.c, i, f.b);
      if (E[f.b][f.c].cnt() != 2)
        mf(f.b, f.c, i, f.a);
    }
  }
  for (F &it : FS)
    if (dot3(cross3(sub3(A[it.b], A[it.a]), sub3(A[it.c], A[it.a])), it.q) <= 0)
      swap(it.c, it.b);
  return FS;
};
