/**
 * Author: chilli, SJTU, pajenegod
 * Date: 2020-03-04
 * License: CC0
 * Source: own
 * Description: Pollard-rho randomized factorization algorithm. Returns prime
 * factors of a number, in arbitrary order (e.g. 2299 -> \{11, 19, 11\}).
 * Time: $O(n^{1/4})$, less for numbers with small factors.
 * Status: stress-tested
 *
 * Details: This implementation uses the improvement described here
 * (https://en.wikipedia.org/wiki/Pollard%27s_rho_algorithm#Variants), where
 * one can accumulate gcd calls by some factor (40 chosen here through
 * exhaustive testing). This improves performance by approximately 6-10x
 * depending on the inputs and speed of gcd. Benchmark found here:
 * (https://ideone.com/nGGD9T)
 *
 * GCD can be improved by a factor of 1.75x using Binary GCD
 * (https://lemire.me/blog/2013/12/26/fastest-way-to-compute-the-greatest-common-divisor/).
 * However, with the gcd accumulation the bottleneck moves from the gcd calls
 * to the modmul. As GCD only constitutes ~12% of runtime, speeding it up
 * doesn't matter so much.
 *
 * This code can probably be sped up by using a faster mod mul - potentially
 * montgomery reduction on 128 bit integers.
 * Alternatively, one can use a quadratic sieve for an asymptotic improvement,
 * which starts being faster in practice around 1e13.
 *
 * Brent's cycle finding algorithm was tested, but doesn't reduce modmul calls
 * significantly.
 *
 * Subtle implementation notes:
 * - prd starts off as 2 to handle the case n = 4; it's harmless for other n
 *   since we're guaranteed that n > 2. (Pollard rho has problems with prime
 *   powers in general, but all larger ones happen to work.)
 * - t starts off as 30 to make the first gcd check come earlier, as an
 *   optimization for small numbers.
 * - we vary f between restarts because the cycle finding algorithm does not
 *   find the first element in the cycle but rather one at distance k*|cycle|
 *   from the start, and that can result in continual failures if all cycles
 *   have the same size for all prime factors. E.g. fixing f(x) = x^2 + 1 would
 *   loop infinitely for n = 352523 * 352817, where all cycles have size 821.
 * - we operate on residues in [i, n + i) which modmul is not designed to
 *   handle, but specifically modmul(x, x) still turns out to work for small
 *   enough i. (With reference to the proof in modmul-proof.tex, the argument
 *   for "S is in [-c, 2c)" goes through unchanged, while S < 2^63 now follows
 *   from S < 2c and S = x^2 (mod c) together implying S < c + i^2.)
 */
#pragma once

unsigned long long factorModmul(unsigned long long a, unsigned long long b,
                                unsigned long long M) {
#if defined(__LDBL_MANT_DIG__) && __LDBL_MANT_DIG__ < 64
  return static_cast<unsigned long long>(static_cast<__uint128_t>(a) * b % M);
#else
  long long ret = a * b - M * static_cast<unsigned long long>(1.L / M * a * b);
  return ret + M * (ret < 0) - M * (ret >= (long long)M);
#endif
}
unsigned long long factorModpow(unsigned long long b, unsigned long long e,
                                unsigned long long mod) {
  unsigned long long ans = 1;
  for (; e; b = factorModmul(b, b, mod), e /= 2)
    if (e & 1)
      ans = factorModmul(ans, b, mod);
  return ans;
}
bool factorIsPrime(unsigned long long n) {
  if (n < 2 || n % 6 % 4 != 1)
    return (n | 1) == 3;
  unsigned long long A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
                     s = __builtin_ctzll(n - 1), d = n >> s;
  for (unsigned long long a : A) {
    unsigned long long p = factorModpow(a % n, d, n), i = s;
    while (p != 1 && p != n - 1 && a % n && i--)
      p = factorModmul(p, p, n);
    if (p != n - 1 && i != s)
      return 0;
  }
  return 1;
}

unsigned long long pollard(unsigned long long n) {
  unsigned long long x = 0, y = 0, t = 30, prd = 2, i = 1, q;
  auto f = [&](unsigned long long x) { return factorModmul(x, x, n) + i; };
  while (t++ % 40 || __gcd(prd, n) == 1) {
    if (x == y)
      x = ++i, y = f(x);
    if ((q = factorModmul(prd, max(x, y) - min(x, y), n)))
      prd = q;
    x = f(x), y = f(f(y));
  }
  return __gcd(prd, n);
}
vector<unsigned long long> factor(unsigned long long n) {
  if (n == 1)
    return {};
  if (factorIsPrime(n))
    return {n};
  unsigned long long x = pollard(n);
  auto l = factor(x), r = factor(n / x);
  l.insert(l.end(), begin(r), end(r));
  return l;
}
