/**
 * Author: Simon Lindholm
 * Date: 2016-12-08
 * Source: The regular matrix inverse code
 * Description: Invert matrix $A$ modulo a prime.
 * Returns rank; result is stored in $A$ unless singular (rank < n).
 * For prime powers, repeatedly set $A^{-1} = A^{-1} (2I - AA^{-1})\  (\text{mod }p^k)$ where $A^{-1}$ starts as
 * the inverse of A mod p, and k is doubled in each step.
 * Time: O(n^3)
 * Status: Slightly tested
 */
#pragma once

const long long matrixInverseMod = 1000000007;
long long matrixInversePow(long long b, long long e) {
  long long ans = 1;
  for (; e; b = b * b % matrixInverseMod, e /= 2)
    if (e & 1)
      ans = ans * b % matrixInverseMod;
  return ans;
}

int matInv(vector<vector<ll>>& A) {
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
		ll v = matrixInversePow(A[i][i], matrixInverseMod - 2);
		rep(j,i+1,n) {
			ll f = A[j][i] * v % matrixInverseMod;
			A[j][i] = 0;
			rep(k,i+1,n) A[j][k] = (A[j][k] - f*A[i][k]) % matrixInverseMod;
			rep(k,0,n) tmp[j][k] = (tmp[j][k] - f*tmp[i][k]) % matrixInverseMod;
		}
		rep(j,i+1,n) A[i][j] = A[i][j] * v % matrixInverseMod;
		rep(j,0,n) tmp[i][j] = tmp[i][j] * v % matrixInverseMod;
		A[i][i] = 1;
	}

	for (int i = n-1; i > 0; --i) rep(j,0,i) {
		ll v = A[j][i];
		rep(k,0,n) tmp[j][k] = (tmp[j][k] - v*tmp[i][k]) % matrixInverseMod;
	}

	rep(i,0,n) rep(j,0,n)
		A[col[i]][col[j]] = tmp[i][j] % matrixInverseMod + (tmp[i][j] < 0)*matrixInverseMod;
	return n;
}
