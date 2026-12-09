/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Solves $Ax = b$ over $\mathbb F_2$. Row i of a holds A in bits $0..m-1$ and b in bit m. Returns 0 (no solution), 1 (unique) or 2 (infinitely many; ans is one of them).
 * Time: O(n^2 m / 64)
 */
#pragma once

const int N = 1e4;
int xor_gauss(vector<bitset<N>>& a, bitset<N>& ans, int n, int m) {
    vector<int> where (m, -1);
    for(int col=0, row=0; col<m && row<n; ++col) {
        for(int i=row; i<n; ++i)
            if(a[i][col]) {
                swap(a[i], a[row]);
                break;
            }
        if(!a[row][col]) continue;
        where[col] = row;
        for(int i = 0; i < n; ++i) if(i != row && a[i][col]) a[i] ^= a[row];
        ++row;
    }
    ans.reset();
    for (int i=0; i<m; ++i) if (where[i] != -1) ans[i] = a[where[i]][m];
    for (int i=0; i<n; ++i) {
        int sum = 0;
        for (int j=0; j<m; ++j)
        sum ^= ans[j]&a[i][j];
        if (sum != a[i][m]) return 0; // no solution //
    }
    for (int i=0; i<m; ++i) if (where[i] == -1) return 2; // infinite solution //
    return 1; // unique solution //
}
