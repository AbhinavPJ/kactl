/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Deterministic Miller-Rabin primality test, correct for all 64-bit n.
 * Time: 7 modular exponentiations
 */
#pragma once

#include "ModPow.h"

bool check_composite(ll n, ll a, ll d, int s) {
    a %= n;
    if (a == 0) // n divides the base, so this base can say nothing about n
        return false;
    ll x = powmod(a, d, n);
    if (x == 1 || x == n - 1) return false;
    for (int r = 1; r < s; r++) {
        x = (__uint128_t)x * x % n;
        if (x == n - 1) return false;
    }
    return true;
};

bool MillerRabin(ll n) { // returns true if n is prime, else returns false.
    if (n < 2) return false;
    int s = 0;
    ll d = n - 1;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for(ll a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) if(check_composite(n, a, d, s)) return false;
    return true;
}
