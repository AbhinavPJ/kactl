/**
 * Author: chilli
 * Date: 2019-04-25
 * License: CC0
 * Source: http://neerc.ifmo.ru/trains/toulouse/2017/fft2.pdf
 * Description: Higher precision FFT, can be used for convolutions modulo arbitrary integers
 * as long as $N\log_2N\cdot \text{mod} < 8.6 \cdot 10^{14}$ (in practice $10^{16}$ or higher).
 * Inputs must be in $[0, \text{mod})$.
 * Time: O(N \log N), where $N = |A|+|B|$ (twice as slow as NTT or FFT)
 * Status: stress-tested
 * Details: An in-depth examination of precision for both FFT and FFTMod can be found
 * here (https://github.com/simonlindholm/fft-precision/blob/master/fft-precision.md)
 */
#pragma once
using C = pair<double, double>;
using CL = pair<long double, long double>;
C fftModAdd(C a, C b) { return {a.first + b.first, a.second + b.second}; }
C fftModSub(C a, C b) { return {a.first - b.first, a.second - b.second}; }
C fftModMul(C a, C b) {
  return {a.first * b.first - a.second * b.second, a.first * b.second + a.second * b.first};
}
C fftModScale(C a, double k) { return {a.first * k, a.second * k}; }
C fftModConj(C a) { return {a.first, -a.second}; }
CL fftModMulL(CL a, CL b) {
  return {a.first * b.first - a.second * b.second, a.first * b.second + a.second * b.first};
}
void fftMod(vector<C> &a) {
  int n = static_cast<int>((a).size()), L = 31 - __builtin_clz(n);
  static vector<CL> R(2, CL{1, 0});
  static vector<C> rt(2, C{1, 0});
  for (static int k = 2; k < n; k *= 2) {
    R.resize(n);
    rt.resize(n);
    long double angle = acos(-1.0L) / k;
    CL x{cos(angle), sin(angle)};
    for (int i = k; i < 2 * k; ++i) {
      R[i] = i & 1 ? fftModMulL(R[i / 2], x) : R[i / 2];
      rt[i] = {(double)R[i].first, (double)R[i].second};
    }
  }
  vector<int> rev(n);
  for (int i = 0; i < n; ++i)
    rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
  for (int i = 0; i < n; ++i)
    if (i < rev[i])
      swap(a[i], a[rev[i]]);
  for (int k = 1; k < n; k *= 2)
    for (int i = 0; i < n; i += 2 * k)
      for (int j = 0; j < k; ++j) {
        C z = fftModMul(rt[j + k], a[i + j + k]);
        a[i + j + k] = fftModSub(a[i + j], z);
        a[i + j] = fftModAdd(a[i + j], z);
      }
}

template <int M>
vector<long long> convMod(const vector<long long> &a, const vector<long long> &b) {
  if (a.empty() || b.empty())
    return {};
  vector<long long> res(static_cast<int>((a).size()) + static_cast<int>((b).size()) -
                        1);
  int B = 32 - __builtin_clz(static_cast<int>((res).size())), n = 1 << B,
      cut = int(sqrt(M));
  vector<C> L(n), R(n), outs(n), outl(n);
  for (int i = 0; i < (static_cast<int>((a).size())); ++i)
    L[i] = {(int)a[i] / cut, (int)a[i] % cut};
  for (int i = 0; i < (static_cast<int>((b).size())); ++i)
    R[i] = {(int)b[i] / cut, (int)b[i] % cut};
  fftMod(L), fftMod(R);
  for (int i = 0; i < (n); ++i) {
    int j = -i & (n - 1);
    outl[j] = fftModScale(fftModMul(fftModAdd(L[i], fftModConj(L[j])), R[i]), 1.0 / (2.0 * n));
    C z = fftModScale(fftModMul(fftModSub(L[i], fftModConj(L[j])), R[i]), 1.0 / (2.0 * n));
    outs[j] = {z.second, -z.first};
  }
  fftMod(outl), fftMod(outs);
  for (int i = 0; i < (static_cast<int>((res).size())); ++i) {
    long long av = static_cast<long long>(outl[i].first + .5),
              cv = static_cast<long long>(outs[i].second + .5);
    long long bv = static_cast<long long>(outl[i].second + .5) +
                   static_cast<long long>(outs[i].first + .5);
    res[i] = ((av % M * cut + bv) % M * cut + cv) % M;
  }
  return res;
}
