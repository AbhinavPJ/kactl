/**
 * Author: Simon Lindholm
 * Date: 2019-05-22
 * License: CC0
 * Description: Chinese Remainder Theorem.
 *
 * \texttt{crt(a, m, b, n)} computes $x$ such that $x\equiv a \pmod m$, $x\equiv b \pmod n$.
 * If $|a| < m$ and $|b| < n$, $x$ will obey $0 \le x < \text{lcm}(m, n)$.
 * Assumes $mn < 2^{62}$.
 * Time: $\log(n)$
 * Status: Works
 */
#pragma once

inline long long euclid(long long a, long long b, long long &x, long long &y) {
  if (!b)
    return x = 1, y = 0, a;
  long long d = euclid(b, a % b, y, x);
  return y -= a / b * x, d;
}

long long crt(long long a, long long m, long long b, long long n) {
  if (n > m)
    swap(a, b), swap(m, n);
  long long x, y, g = euclid(m, n, x, y);
  assert((a - b) % g == 0); // else no solution
  x = (b - a) % n * x % n / g * m + a;
  return x < 0 ? x + m * n / g : x;
}
