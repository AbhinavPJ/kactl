/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Polynomial rolling hash mod a single prime.
 * get(l, r) is the hash of s[l, r). Equal substrings give equal hashes;
 * different ones collide with probability about $n/M$ per comparison.
 * Time: O(n) build, O(1) query
 */
#pragma once
struct Hash {
  static const long long M = 1000000007, B = 911382323;
  vector<long long> h, p;
  Hash(const string& s) : h(s.size() + 1), p(s.size() + 1) {
    p[0] = 1;
    for (size_t i = 0; i < s.size(); i++)
      h[i + 1] = (h[i] * B + s[i]) % M, p[i + 1] = p[i] * B % M;
  }
  long long get(int l, int r) { return ((h[r] - h[l] * p[r - l]) % M + M) % M; } // [l, r)
};
