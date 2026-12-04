/**
 * Author: Works on My Machine - IIT Delhi
 * Date: 2026-10-03
 * License: CC0
 * Description: Computes the Möbius function for every $1 \leq i \leq n$.
 *  The returned vector is indexed from 0 to n, with mu[0] = 0 and mu[1] = 1
 *  when n >= 1. Uses a linear sieve.
 * Time: O(n)
 * Memory: O(n)
 * Status: Tested
 */
#pragma once

vector<int> mobiusSieve(int n) {
  assert(n >= 0);
  vector<int> mu(n + 1), primes;
  vector<char> composite(n + 1);
  if (n >= 1)
    mu[1] = 1;

  for (int i = 2; i <= n; ++i) {
    if (!composite[i]) {
      primes.push_back(i);
      mu[i] = -1;
    }
    for (int p : primes) {
      if (p > n / i)
        break;
      int x = i * p;
      composite[x] = true;
      if (i % p == 0) {
        mu[x] = 0;
        break;
      }
      mu[x] = -mu[i];
    }
  }
  return mu;
}
