/**
 * Author: chilli, c1729, Simon Lindholm
 * Date: 2019-03-28
 * License: CC0
 * Source: Wikipedia, https://miller-rabin.appspot.com/
 * Description: Deterministic Miller-Rabin primality test.
 * Guaranteed to work for numbers up to $7 \cdot 10^{18}$; for larger numbers, use Python and extend A randomly.
 * Time: 7 times the complexity of $a^b \mod c$.
 * Status: Stress-tested
 */
#pragma once

inline unsigned long long modmul(unsigned long long a, unsigned long long b,
                          unsigned long long M) {
#if defined(__LDBL_MANT_DIG__) && __LDBL_MANT_DIG__ < 64
  return static_cast<unsigned long long>(static_cast<__uint128_t>(a) * b % M);
#else
  long long ret = a * b - M * static_cast<unsigned long long>(1.L / M * a * b);
  return ret + M * (ret < 0) - M * (ret >= (long long)M);
#endif
}
inline unsigned long long modpow(unsigned long long b, unsigned long long e,
                          unsigned long long mod) {
  unsigned long long ans = 1;
  for (; e; b = modmul(b, b, mod), e /= 2)
    if (e & 1)
      ans = modmul(ans, b, mod);
  return ans;
}

bool isPrime(unsigned long long n) {
  if (n < 2 || n % 6 % 4 != 1)
    return (n | 1) == 3;
  unsigned long long A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
                     s = __builtin_ctzll(n - 1), d = n >> s;
  for (unsigned long long a : A) { // ^ count trailing zeroes
    unsigned long long p = modpow(a % n, d, n), i = s;
    while (p != 1 && p != n - 1 && a % n && i--)
      p = modmul(p, p, n);
    if (p != n - 1 && i != s)
      return 0;
  }
  return 1;
}
