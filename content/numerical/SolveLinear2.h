/**
 * Author: Simon Lindholm
 * Date: 2016-09-06
 * License: CC0
 * Source: me
 * Description: Like SolveLinear, but returns each uniquely determined coordinate of $x$.
 *  Coordinates that are not uniquely determined are set to NaN. Returns the rank, or -1
 *  if no solutions exist. Data in $A$ and $b$ is lost.
 * Status: tested on kattis:equationsolverplus, stress-tested
 */
#pragma once

#include <limits>

const double eps = 1e-12;

int solveLinear2(vector<vector<double>> &A, vector<double> &b, vector<double> &x) {
  int n = static_cast<int>(A.size()), m = static_cast<int>(x.size()), rank = 0, br, bc;
  if (n)
    assert(static_cast<int>(A[0].size()) == m);
  vector<int> col(m);
  iota(begin(col), end(col), 0);

  for (int i = 0; i < n; ++i) {
    double v, bv = 0;
    for (int r = i; r < n; ++r)
      for (int c = i; c < m; ++c)
        if ((v = fabs(A[r][c])) > bv)
          br = r, bc = c, bv = v;
    if (bv <= eps) {
      for (int j = i; j < n; ++j)
        if (fabs(b[j]) > eps)
          return -1;
      break;
    }
    swap(A[i], A[br]);
    swap(b[i], b[br]);
    swap(col[i], col[bc]);
    for (int j = 0; j < n; ++j)
      swap(A[j][i], A[j][bc]);

    bv = 1 / A[i][i];
    for (int j = 0; j < n; ++j) {
      if (j == i)
        continue;
      double fac = A[j][i] * bv;
      b[j] -= fac * b[i];
      for (int k = i + 1; k < m; ++k)
        A[j][k] -= fac * A[i][k];
      A[j][i] = 0;
    }
    rank++;
  }

  x.assign(m, numeric_limits<double>::quiet_NaN());
  for (int i = 0; i < rank; ++i) {
    bool uniquelyDetermined = true;
    for (int j = rank; j < m; ++j)
      if (fabs(A[i][j]) > eps)
        uniquelyDetermined = false;
    if (uniquelyDetermined)
      x[col[i]] = b[i] / A[i][i];
  }
  return rank;
}
