/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: Wikipedia
 * Description: Recovers any $n$-order linear recurrence relation from the first
 * $2n$ terms of the recurrence.
 * Useful for guessing linear recurrences after brute-forcing the first terms.
 * Should work on any field, but numerical stability for floats is not guaranteed.
 * Output will have size $\le n$.
 * Usage: berlekampMassey({0, 1, 1, 3, 5, 11}) // {1, 2}
 * Time: O(N^2)
 * Status: bruteforce-tested mod 5 for n <= 5 and all s
 */
#pragma once

const long long berlekampMasseyMod = 1000000007;
long long berlekampMasseyPow(long long b, long long e) {
  long long ans = 1;
  for (; e; b = b * b % berlekampMasseyMod, e /= 2)
    if (e & 1)
      ans = ans * b % berlekampMasseyMod;
  return ans;
}

vector<long long> berlekampMassey(vector<long long> s) {
  int n = static_cast<int>((s).size()), L = 0, m = 0;
  vector<long long> C(n), B(n), T;
  C[0] = B[0] = 1;

  long long b = 1;
  for (int i = 0; i < (n); ++i) {
    ++m;
    long long d = s[i] % berlekampMasseyMod;
    for (int j = 1; j < (L + 1); ++j)
      d = (d + C[j] * s[i - j]) % berlekampMasseyMod;
    if (!d)
      continue;
    T = C;
    long long coef = d * berlekampMasseyPow(b, berlekampMasseyMod - 2) % berlekampMasseyMod;
    for (int j = m; j < (n); ++j)
      C[j] = (C[j] - coef * B[j - m]) % berlekampMasseyMod;
    if (2 * L > i)
      continue;
    L = i + 1 - L;
    B = T;
    b = d;
    m = 0;
  }

  C.resize(L + 1);
  C.erase(C.begin());
  for (long long &x : C)
    x = (berlekampMasseyMod - x) % berlekampMasseyMod;
  return C;
}
