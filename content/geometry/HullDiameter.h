/**
 * Author: Oleksandr Bacherikov, chilli
 * Date: 2019-05-05
 * License: Boost Software License
 * Source: https://codeforces.com/blog/entry/48868
 * Description: Returns the two points with max distance on a convex hull (ccw,
 * no duplicate/collinear points).
 * Status: stress-tested, tested on kattis:roberthood
 * Time: O(n)
 */
#pragma once
using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline long long norm(P a) { return a.first * a.first + a.second * a.second; }
inline long long cross(P a, P b) { return a.first * b.second - a.second * b.first; }
array<P, 2> hullDiameter(vector<P> S) {
  int n = static_cast<int>((S).size()), j = n < 2 ? 0 : 1;
  pair<long long, array<P, 2>> res({0, {S[0], S[0]}});
  for (int i = 0; i < (j); ++i)
    for (;; j = (j + 1) % n) {
      auto candidate = pair<long long, array<P, 2>>{norm(subLL(S[i], S[j])), {S[i], S[j]}};
      res = max(res, candidate);
      if (cross(subLL(S[(j + 1) % n], S[j]), subLL(S[i + 1], S[i])) >= 0)
        break;
    }
  return res.second;
}
