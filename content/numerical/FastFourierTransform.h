/**
 * Author: Ludo Pulles, chilli, Simon Lindholm
 * Date: 2019-01-09
 * License: CC0
 * Source: http://neerc.ifmo.ru/trains/toulouse/2017/fft2.pdf (do read, it's excellent)
   Accuracy bound from http://www.daemonology.net/papers/fft.pdf
 * Description: fft(a) computes $\hat f(k) = \sum_x a[x] \exp(2\pi i \cdot k x / N)$ for all $k$. N must be a power of 2.
   Useful for convolution:
   \texttt{conv(a, b) = c}, where $c[x] = \sum a[i]b[x-i]$.
   For convolution of real/imaginary pairs or more than two vectors: FFT, multiply
   pointwise, divide by n, reverse(start+1, end), FFT back.
   Rounding is safe if $(\sum a_i^2 + \sum b_i^2)\log_2{N} < 9\cdot10^{14}$
   (in practice $10^{16}$; higher for random inputs).
   Otherwise, use NTT/FFTMod.
 * Time: O(N \log N) with $N = |A|+|B|$ ($\tilde 1s$ for $N=2^{22}$)
 * Status: somewhat tested
 * Details: An in-depth examination of precision for both FFT and FFTMod can be found
 * here (https://github.com/simonlindholm/fft-precision/blob/master/fft-precision.md)
 */
#pragma once

using C = pair<double, double>;
using CL = pair<long double, long double>;
C fftAdd(C a, C b) { return {a.first + b.first, a.second + b.second}; }
C fftSub(C a, C b) { return {a.first - b.first, a.second - b.second}; }
C fftMul(C a, C b) {
  return {a.first * b.first - a.second * b.second, a.first * b.second + a.second * b.first};
}
C fftScale(C a, double k) { return {a.first * k, a.second * k}; }
C fftConj(C a) { return {a.first, -a.second}; }
CL fftMulL(CL a, CL b) {
  return {a.first * b.first - a.second * b.second, a.first * b.second + a.second * b.first};
}
void fft(vector<C> &a) {
  int n = static_cast<int>((a).size()), L = 31 - __builtin_clz(n);
  static vector<CL> R(2, CL{1, 0});
  static vector<C> rt(2, C{1, 0});
  for (static int k = 2; k < n; k *= 2) {
    R.resize(n);
    rt.resize(n);
    long double angle = acos(-1.0L) / k;
    CL x{cos(angle), sin(angle)};
    for (int i = k; i < (2 * k); ++i) {
      R[i] = i & 1 ? fftMulL(R[i / 2], x) : R[i / 2];
      rt[i] = {(double)R[i].first, (double)R[i].second};
    }
  }
  vector<int> rev(n);
  for (int i = 0; i < (n); ++i)
    rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
  for (int i = 0; i < (n); ++i)
    if (i < rev[i])
      swap(a[i], a[rev[i]]);
  for (int k = 1; k < n; k *= 2)
    for (int i = 0; i < n; i += 2 * k)
      for (int j = 0; j < (k); ++j) {
        C z = fftMul(rt[j + k], a[i + j + k]);
        a[i + j + k] = fftSub(a[i + j], z);
        a[i + j] = fftAdd(a[i + j], z);
      }
}
vector<double> conv(const vector<double> &a, const vector<double> &b) {
  if (a.empty() || b.empty())
    return {};
  vector<double> res(static_cast<int>((a).size()) + static_cast<int>((b).size()) - 1);
  int L = 32 - __builtin_clz(static_cast<int>((res).size())), n = 1 << L;
  vector<C> in(n), out(n);
  for (int i = 0; i < static_cast<int>(a.size()); ++i)
    in[i] = {a[i], 0};
  for (int i = 0; i < (static_cast<int>((b).size())); ++i)
    in[i].second = b[i];
  fft(in);
  for (C &x : in)
    x = fftMul(x, x);
  for (int i = 0; i < (n); ++i)
    out[i] = fftSub(in[-i & (n - 1)], fftConj(in[i]));
  fft(out);
  for (int i = 0; i < (static_cast<int>((res).size())); ++i)
    res[i] = out[i].second / (4 * n);
  return res;
}
