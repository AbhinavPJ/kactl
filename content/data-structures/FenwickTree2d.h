/**
 * Author: Simon Lindholm
 * Date: 2017-05-11
 * License: CC0
 * Source: folklore
 * Description: Computes sums a[i,j] for all i<I, j<J, and increases single elements a[i,j].
 *  Requires that the elements to be updated are known in advance (call fakeUpdate() before init()).
 * Time: $O(\log^2 N)$. (Use persistent segment trees for $O(\log N)$.)
 * Status: stress-tested
 */
#pragma once

struct FenwickTree2dFT {
  vector<long long> s;
  FenwickTree2dFT(int n) : s(n) {}
  void update(int pos, long long dif) {
    for (; pos < static_cast<int>(s.size()); pos |= pos + 1)
      s[pos] += dif;
  }
  long long query(int pos) {
    long long res = 0;
    for (; pos > 0; pos &= pos - 1)
      res += s[pos - 1];
    return res;
  }
};

struct FT2 {
  vector<vector<int>> ys;
  vector<FenwickTree2dFT> ft;
  FT2(int limx) : ys(limx) {}
  void fakeUpdate(int x, int y) {
    for (; x < static_cast<int>((ys).size()); x |= x + 1)
      ys[x].push_back(y);
  }
  void init() {
    for (vector<int> &v : ys)
      sort(begin(v), end(v)), ft.emplace_back(static_cast<int>((v).size()));
  }
  int ind(int x, int y) {
    return (int)(lower_bound(begin(ys[x]), end(ys[x]), y) - ys[x].begin());
  }
  void update(int x, int y, long long dif) {
    for (; x < static_cast<int>((ys).size()); x |= x + 1)
      ft[x].update(ind(x, y), dif);
  }
  long long query(int x, int y) {
    long long sum = 0;
    for (; x; x &= x - 1)
      sum += ft[x - 1].query(ind(x - 1, y));
    return sum;
  }
};
