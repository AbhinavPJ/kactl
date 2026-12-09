/**
 * Author: Simon Lindholm
 * Date: 2016-12-09
 * License: CC0
 * Source: http://www.mimuw.edu.pl/~mucha/pub/mucha_sankowski_focs04.pdf
 * Description: Matching for general graphs.
 * Fails with probability $N / mod$.
 * Time: O(N^3)
 * Status: not very well tested
 */
#pragma once

const long long generalMatchingMod = 1000000007;
long long generalMatchingPow(long long b, long long e) {
  long long ans = 1;
  for (; e; b = b * b % generalMatchingMod, e /= 2)
    if (e & 1)
      ans = ans * b % generalMatchingMod;
  return ans;
}
int generalMatchingMatInv(vector<vector<ll>>& A) {
	int n = sz(A); vi col(n);
	vector<vector<ll>> tmp(n, vector<ll>(n));
	rep(i,0,n) tmp[i][i] = 1, col[i] = i;

	rep(i,0,n) {
		int r = i, c = i;
		rep(j,i,n) rep(k,i,n) if (A[j][k]) {
			r = j; c = k; goto found;
		}
		return i;
found:
		A[i].swap(A[r]); tmp[i].swap(tmp[r]);
		rep(j,0,n)
			swap(A[j][i], A[j][c]), swap(tmp[j][i], tmp[j][c]);
		swap(col[i], col[c]);
		ll v = generalMatchingPow(A[i][i], generalMatchingMod - 2);
		rep(j,i+1,n) {
			ll f = A[j][i] * v % generalMatchingMod;
			A[j][i] = 0;
			rep(k,i+1,n) A[j][k] = (A[j][k] - f*A[i][k]) % generalMatchingMod;
			rep(k,0,n) tmp[j][k] = (tmp[j][k] - f*tmp[i][k]) % generalMatchingMod;
		}
		rep(j,i+1,n) A[i][j] = A[i][j] * v % generalMatchingMod;
		rep(j,0,n) tmp[i][j] = tmp[i][j] * v % generalMatchingMod;
		A[i][i] = 1;
	}

	for (int i = n-1; i > 0; --i) rep(j,0,i) {
		ll v = A[j][i];
		rep(k,0,n) tmp[j][k] = (tmp[j][k] - v*tmp[i][k]) % generalMatchingMod;
	}

	rep(i,0,n) rep(j,0,n)
		A[col[i]][col[j]] = tmp[i][j] % generalMatchingMod +
		                     (tmp[i][j] < 0) * generalMatchingMod;
	return n;
}

vector<pair<int, int>> generalMatching(int N, vector<pair<int, int>> &ed) {
  vector<vector<long long>> mat(N, vector<long long>(N)), A;
  for (pair<int, int> pa : ed) {
    int a = pa.first, b = pa.second, r = rand() % generalMatchingMod;
    mat[a][b] = r, mat[b][a] = (generalMatchingMod - r) % generalMatchingMod;
  }

  int r = generalMatchingMatInv(A = mat), M = 2 * N - r, fi, fj;
  assert(r % 2 == 0);

  if (M != N)
    do {
      mat.resize(M, vector<long long>(M));
      for (int i = 0; i < (N); ++i) {
        mat[i].resize(M);
        for (int j = N; j < (M); ++j) {
          int r = rand() % generalMatchingMod;
          mat[i][j] = r, mat[j][i] = (generalMatchingMod - r) % generalMatchingMod;
        }
      }
    } while (generalMatchingMatInv(A = mat) != M);

  vector<int> has(M, 1);
  vector<pair<int, int>> ret;
  for (int it = 0; it < (M / 2); ++it) {
    for (int i = 0; i < (M); ++i)
      if (has[i])
        for (int j = i + 1; j < (M); ++j)
          if (A[i][j] && mat[i][j]) {
            fi = i;
            fj = j;
            goto done;
          }
    assert(0);
  done:
    if (fj < N)
      ret.emplace_back(fi, fj);
    has[fi] = has[fj] = 0;
    for (int sw = 0; sw < (2); ++sw) {
      long long a = generalMatchingPow(A[fi][fj], generalMatchingMod - 2);
      for (int i = 0; i < (M); ++i)
        if (has[i] && A[i][fj]) {
        long long b = A[i][fj] * a % generalMatchingMod;
          for (int j = 0; j < (M); ++j)
          A[i][j] = (A[i][j] - A[fi][j] * b) % generalMatchingMod;
        }
      swap(fi, fj);
    }
  }
  return ret;
}
