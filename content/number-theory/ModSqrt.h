/**
 * Author: Simon Lindholm
 * Date: 2016-08-31
 * License: CC0
 * Source: http://eli.thegreenplace.net/2009/03/07/computing-modular-square-roots-in-python/
 * Description: Tonelli-Shanks algorithm for modular square roots. Finds $x$ s.t. $x^2 = a \pmod p$ ($-x$ gives the other solution).
 * Time: O(\log^2 p) worst case, O(\log p) for most $p$
 * Status: Tested for all a,p <= 10000
 */
#pragma once

long long modPowMod(long long b, long long e, long long p) {
  long long ans = 1;
  for (; e; b = (__int128)b * b % p, e /= 2)
    if (e & 1)
      ans = (__int128)ans * b % p;
  return ans;
}

long long sqrt(long long a, long long p) {
  a %= p;
  if (a < 0)
    a += p;
  if (a == 0)
    return 0;
  assert(modPowMod(a, (p - 1) / 2, p) == 1); // else no solution
  if (p % 4 == 3)
    return modPowMod(a, (p + 1) / 4, p);
  // a^(n+3)/8 or 2^(n+3)/8 * 2^(n-1)/4 works if p % 8 == 5
  long long s = p - 1, n = 2;
  int r = 0, m;
  while (s % 2 == 0)
    ++r, s /= 2;
  /// find a non-square mod p
  while (modPowMod(n, (p - 1) / 2, p) != p - 1)
    ++n;
  long long x = modPowMod(a, (s + 1) / 2, p);
  long long b = modPowMod(a, s, p), g = modPowMod(n, s, p);
  for (;; r = m) {
    long long t = b;
    for (m = 0; m < r && t != 1; ++m)
      t = t * t % p;
    if (m == 0)
      return x;
    long long gs = modPowMod(g, 1LL << (r - m - 1), p);
    g = gs * gs % p;
    x = x * gs % p;
    b = b * g % p;
  }
}
