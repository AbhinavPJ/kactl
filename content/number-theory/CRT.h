/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Chinese Remainder Theorem for pairwise coprime prime moduli. Each pair is (remainder, modulus); returns $x$ with $x \equiv$ remainder (mod modulus) for all pairs, $0 \le x < \prod$ moduli. Product of moduli must fit in a long long. invmod needs prime moduli.
 * Time: O(k \log M)
 */
#pragma once

#include "ModPow.h"

// each p in congruence is s.t. solution%p.second = p.first 
ll chinese_remainder_theorem(vector<pair<ll,ll>> const& congruences) {
    ll M = 1;
    for(auto p : congruences) M *= p.second;
    ll solution = 0;
    for (auto p : congruences) {
        ll M_i = M / p.second;
        ll N_i = invmod(M_i, p.second);
        solution = (solution + (__uint128_t)p.first * M_i % M * N_i) % M;
    }
    return solution;
}
