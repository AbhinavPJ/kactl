/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Smallest $x \ge 0$ with $a^x \equiv b \pmod m$, or -1 if none. Works for non-coprime a, m. Needs phi and sf precomputed up to m (see MultiplicativeOrder).
 * Time: O(\sqrt{m})
 */
#pragma once

#include "MultiplicativeOrder.h"

// Finds smallest x >= 0 such that a^x = b (mod m), or returns -1 if no solution exists. Assumes phi and sf are precomputed
ll discrete_log(ll a, ll b, ll m, vector<int>& phi, vector<int>& sf) {
    a %= m; b %= m;
    if (m == 1 || b == 1) return 0;
    ll k = 1, add = 0, g;  // Reduce to the coprime case: gcd(a, m) = 1
    while ((g = std::gcd(a, m)) > 1) {
        if (b == k) return add;
        if (b % g != 0) return -1;
        b /= g;
        m /= g;
        ++add;
        k = (k * (a / g)) % m;
    }
    if (b == k) return add;
    int ord = order(a, m, phi, sf);
    int n = sqrt(ord) + 1;
    unordered_map<ll, int> baby;
    ll cur = b;
    for (int q = 0; q < n; ++q) {
        baby[cur] = q;
        cur = (cur * a) % m;
    }
    ll giant_step = powmod(a, n, m);
    cur = k;
    for (int p = 1; p <= n; ++p) {
        cur = (cur * giant_step) % m;
        auto it = baby.find(cur);
        if (it != baby.end()) {
            int ans = p * n - it->second;
            if (ans < ord) return ans + add;
        }
    }
    return -1;
}
