/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Convolution modulo an arbitrary mod (split into $\sqrt{mod}$-sized halves). Returns exactly |a|+|b|-1 values in $[0, mod)$.
 * Time: O(N \log N)
 */
#pragma once

#include "FastFourierTransform.h"

vector<int> convolution_mod(const vector<int>& a, const vector<int>& b, int mod) {
    int n = 1; int sz = a.size() + b.size() - 1;
    while (n < sz) n <<= 1;
    const int S = max(1, (int)ceil(log2((double)mod) / 2)), M = (1 << S) - 1;
    vector<cd> fa(n), fb(n), r0(n), r1(n);
    for (int i = 0; i < (int)a.size(); i++) {
        int x = (a[i] % mod + mod) % mod;
        fa[i] = cd(x & M, x >> S);
    }
    for (int i = 0; i < (int)b.size(); i++) {
        int x = (b[i] % mod + mod) % mod;
        fb[i] = cd(x & M, x >> S);
    }
    fft(fa, false); fft(fb, false);
    for (int i = 0; i < n; i++) {
        int j = (n - i) & (n - 1);
        cd a1 = (fa[i] + conj(fa[j])) * cd(0.5, 0);
        cd a2 = (fa[i] - conj(fa[j])) * cd(0, -0.5);
        cd b1 = (fb[i] + conj(fb[j])) * cd(0.5, 0);
        cd b2 = (fb[i] - conj(fb[j])) * cd(0, -0.5);
        r0[i] = a1 * b1 + a1 * b2 * cd(0, 1);
        r1[i] = a2 * b1 + a2 * b2 * cd(0, 1);
    }
    fft(r0, true); fft(r1, true);
    vector<int> res(sz);
    ll b1 = (1LL << S) % mod, b2 = (1LL << (2 * S)) % mod;
    for (int i = 0; i < sz; i++) {
        ll x0 = llround(r0[i].real()) % mod, x1 = llround(r0[i].imag()) % mod;
        ll y0 = llround(r1[i].real()) % mod, y1 = llround(r1[i].imag()) % mod;
        res[i] = ((x0 + ((x1 + y0) % mod) * b1 + y1 * b2) % mod + mod) % mod;
    }
    return res;
}
