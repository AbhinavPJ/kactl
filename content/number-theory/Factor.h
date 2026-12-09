/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Pollard-rho (Brent) factorization. factorize(n, f) appends the prime factors of n to f with multiplicity, sorted (e.g. 2299 $\to$ \{11, 11, 19\}).
 * Time: O(n^{1/4})
 */
#pragma once

#include "MillerRabin.h"

// @return a random integer between 0 and MAX_VAL 
long long rng(long long MAX_VAL) {
	static std::mt19937_64 gen(
	    std::chrono::steady_clock::now().time_since_epoch().count());
	return std::uniform_int_distribution<long long>(0, MAX_VAL)(gen);
}

ll brent(ll n) {
    if ((n & 1) == 0) return 2;
    ll x = rng(n - 3) + 2; // [2, n - 1]
    ll c = rng(n - 2) + 1; // [1, n - 1]
    ll y = x, g = 1, r = 1, q = 1, ys = 0;
    const ll m = 128;
    while (g == 1) {
        x = y;
        for (ll i = 0; i < r; i++) 
            y = ((__uint128_t)y * y + c) % n;
        ll k = 0;
        while (k < r && g == 1) {
            ys = y;
            for (ll i = 0; i < min(m, r - k); i++) {
                y = ((__uint128_t)y * y + c) % n;
                q = (__uint128_t)q * abs(x - y) % n;
            }
            g = std::gcd(q, n);
            k += m;
        }
        r <<= 1;
    }

    if (g == n) {
        do {
            ys = ((__uint128_t)ys * ys + c) % n;
            g = std::gcd(abs(x - ys), n);
        } while (g == 1);
    }
    return g == n ? brent(n) : g;
}

void factorize(ll n, vector<ll>& factors) {
    if (n <= 1) return;
    static const int small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    for (int p : small_primes) {
        if ((ll)p * p > n) break;
        while (n % p == 0) {
            factors.push_back(p);
            n /= p;
        }
    }
    if(n == 1) return;
    auto dfs = [&](auto& self, ll cur) -> void {
        if (cur == 1) return;
        if (MillerRabin(cur)) {
            factors.push_back(cur);
            return;
        }
        ll d = brent(cur);
        self(self, d);
        self(self, cur / d);
    };
    dfs(dfs, n);
    sort(factors.begin(), factors.end());
}
