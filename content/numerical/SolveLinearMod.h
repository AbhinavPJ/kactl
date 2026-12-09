/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Gauss-Jordan elimination mod a prime M. a is $n \times (m+1)$: columns $0..m-1$ are A, column m is B; solves $AX = B$ into ans. Returns 0 (no solution), 1 (unique) or 2 (infinitely many; ans is one of them).
 * Time: O(n^2 m)
 */
#pragma once

#include "../number-theory/ModPow.h"

// O(n^3) solving AX = B where A = 0 to m-1th coloumn of a is nxm, X = ans is mx1 and B = mth coloumn of a is nx1
int gauss(vector<vector<ll>>& a, vector<ll> & ans, ll M) {
    int n = a.size();
    int m = a[0].size() - 1;
    vector<int> where (m, -1);
    for (int col=0, row=0; col<m && row<n; ++col) {
        int sel = row;
        for(int i = row; i < n; ++i) if(a[i][col] > a[sel][col]) sel = i;
        if (!a[sel][col]) continue;
        for(int i = col; i <= m; ++i) swap(a[sel][i], a[row][i]);
        where[col] = row;
        for (int i=0; i<n; ++i)
        if (i != row) {
                ll c = (a[i][col] * invmod(a[row][col],M))%M;
                for (int j=col; j<=m; ++j){
                    a[i][j] += M-(a[row][j] * c)%M;
                    a[i][j] %= M;
                }
            }
        ++row;
    }
    ans.assign(m, 0);
    for(int i=0; i<m; ++i) if (where[i] != -1) ans[i] = (a[where[i]][m] * invmod(a[where[i]][i],M))%M;
    for(int i=0; i<n; ++i) {
        ll sum = 0;
        for (int j=0; j<m; ++j) sum = (sum+(ans[j] * a[i][j])%M)%M;
        if (sum - a[i][m]) return 0;  // no solution //
    }
    for (int i=0; i<m; ++i) if (where[i] == -1) return 2; // infinite solution //
    return 1; // unique solution //
}
