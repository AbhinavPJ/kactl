/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Z-function of s[l..r]: z[i] = length of the longest common prefix of s[l+i..r] and s[l..r], with z[0] = r-l+1 (abacaba $\to$ 7010301).
 * Time: O(n)
 */
#pragma once

vector<int> z_function(const string &s, int l, int r) {
    int n = r - l + 1;
    vector<int> z(n);
    int L = 0, R = 0; // range [L,R] has been matched to [0,R-L]
    for (int i = 1; i < n; i++) {
        if (i <= R) z[i] = min(R - i + 1, z[i - L]);
        while (i + z[i] < n && s[l + z[i]] == s[l + i + z[i]]) z[i]++; // Push R
        if (i + z[i] - 1 > R) L = i, R = i + z[i] - 1; // Reset L
    }
    z[0] = n;
    return z;
}
