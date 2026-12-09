/**
 * Author: Simon Lindholm
 * Date: 2019-04-17
 * License: CC0
 * Source: https://codeforces.com/blog/entry/58747
 * Description: Finds the closest pair of points.
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

using P = pair<long long, long long>;
inline P addLL(P a, P b) { return {a.first + b.first, a.second + b.second}; }
inline long long norm(P a) { return a.first * a.first + a.second * a.second; }
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }

pair<P, P> closest(vector<P> v) {
  assert(static_cast<int>((v).size()) > 1);
  set<P> S;
  sort(begin(v), end(v), [](P a, P b) { return a.second < b.second; });
  pair<long long, pair<P, P>> ret{LLONG_MAX, {P(), P()}};
  int j = 0;
  for (P p : v) {
    P d{1 + (long long)sqrt(ret.first), 0};
    while (v[j].second <= p.second - d.first)
      S.erase(v[j++]);
    auto lo = S.lower_bound(subLL(p, d)), hi = S.upper_bound(addLL(p, d));
    for (; lo != hi; ++lo)
      ret = min(ret, {norm(subLL(*lo, p)), {*lo, p}});
    S.insert(p);
  }
  return ret.second;
}
