/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi[x] computes the length of the longest prefix of s that ends at x,
 * other than s[0...x] itself (abacaba -> 0010123).
 * Can be used to find all occurrences of a string.
 * Time: O(n)
 * Status: Tested on kattis:stringmatching
 */
#pragma once

vector<int> pi(const string &s) {
  vector<int> p(static_cast<int>((s).size()));
  for (int i = 1; i < (static_cast<int>((s).size())); ++i) {
    int g = p[i - 1];
    while (g && s[i] != s[g])
      g = p[g - 1];
    p[i] = g + (s[i] == s[g]);
  }
  return p;
}

vector<int> match(const string &s, const string &pat) {
  vector<int> p = pi(pat + '\0' + s), res;
  for (int i = static_cast<int>((p).size()) - static_cast<int>((s).size());
       i < (static_cast<int>((p).size())); ++i)
    if (p[i] == static_cast<int>((pat).size()))
      res.push_back(i - 2 * static_cast<int>((pat).size()));
  return res;
}
