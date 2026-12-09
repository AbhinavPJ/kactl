/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: In-place FFT (size must be a power of 2); invert = true for the inverse transform. convolution(a, b) returns c with $c[x] = \sum a[i]b[x-i]$ (padded to a power of 2). Rounding is safe while results stay below about $10^{15}$.
 * Time: O(N \log N)
 */
#pragma once

using cd = complex<double>;
const double PI = acos(-1);

void fft(vector<cd> & a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if(i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * PI / len * (invert ? -1 : 1);
        cd wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            cd w(1);
            for (int j = 0; j < len / 2; j++) {
                cd u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }
    if(invert) for (cd & x : a) x /= n;
}

vector<ll> convolution(vector<int> const& a, vector<int> const& b) {
    vector<cd> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < a.size() + b.size()-1)  n <<= 1;
    fa.resize(n);
    fb.resize(n);
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa, true); // inverse
    vector<ll> result(n);
    for(int i = 0; i < n; i++) result[i] = round(fa[i].real());
    return result;
}
