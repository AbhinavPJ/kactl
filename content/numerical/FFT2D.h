/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: 2D convolution: result[i][j] $= \sum a[x][y]\, b[i-x][j-y]$ (padded to powers of 2).
 * Time: O(HW \log(HW))
 */
#pragma once

#include "FastFourierTransform.h"

vector<vector<ll>> convolution_2D(vector<vector<cd>> const& a, vector<vector<cd>> const& b) {
    int r1 = a.size(), c1 = a[0].size();
    int r2 = b.size(), c2 = b[0].size();
    int H = 1, W = 1;
    while (H < r1 + r2 - 1) H <<= 1;
    while (W < c1 + c2 - 1) W <<= 1;
    vector<vector<cd>> fa(H, vector<cd>(W, 0)), fb(H, vector<cd>(W, 0));
    for (int i = 0; i < r1; i++) for (int j = 0; j < c1; j++) fa[i][j] = a[i][j];
    for (int i = 0; i < r2; i++) for (int j = 0; j < c2; j++) fb[i][j] = b[i][j];
    for (int i = 0; i < H; i++){ // 1. FFT on rows
        fft(fa[i], false);
        fft(fb[i], false);
    }
    vector<cd> colA(H), colB(H);
    for (int j = 0; j < W; j++) { // 2. FFT on columns
        for (int i = 0; i < H; i++) {
            colA[i] = fa[i][j];
            colB[i] = fb[i][j];
        }
        fft(colA, false);
        fft(colB, false);
        for (int i = 0; i < H; i++) fa[i][j] = colA[i] * colB[i]; // 3. Pointwise multiply
    }
    for(int j = 0; j < W; j++) { // 4. Inverse FFT on columns
        for (int i = 0; i < H; i++) colA[i] = fa[i][j];
        fft(colA, true);
        for (int i = 0; i < H; i++) fa[i][j] = colA[i];
    }
    for (int i = 0; i < H; i++) fft(fa[i], true); // 5. Inverse FFT on rows
    vector<vector<ll>> result(H,vector<ll>(W));
    for(int i = 0; i < H; i++) for(int j = 0; j < W; j++) result[i][j] = round(fa[i][j].real());
    return result;
}
