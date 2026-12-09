/**
 * Author: chilli, Ramchandra Apte, Noam527, Simon Lindholm
 * Date: 2019-04-24
 * License: CC0
 * Source: https://github.com/RamchandraApte/OmniTemplate/blob/master/src/number_theory/modulo.hpp
 * Description: Calculate $a\cdot b\bmod c$ (or $a^b \bmod c$) for $0 \le a, b \le c \le 7.2\cdot 10^{18}$.
 * Time: O(1) for \texttt{modmul}, O(\log b) for \texttt{modpow}
 * Status: stress-tested, proven correct
 * Details:
 * This runs ~2x faster than the naive (__int128_t)a * b % M.
 * A proof of correctness is in doc/modmul-proof.tex. An earlier version of the proof,
 * from when the code used a * b / (long double)M, is in doc/modmul-proof.md.
 * On platforms where long double has fewer than 64 bits of precision, an exact
 * 128-bit multiplication fallback is used instead.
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
