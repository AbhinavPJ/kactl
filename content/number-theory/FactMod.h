/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: For prime $p$, returns $\{n! \bmod p$ with all factors of $p$ removed, multiplicity of $p$ in $n!\}$.
 * Time: O(p + \log_p n)
 */
#pragma once

// assumes p is prime uses (p-1)!modp = -1 instead of powmod((p-1)!,(n/p),p) returns {n!modp,multiplicity of p in n!} 
pair<ll,ll> factmod(ll n, ll p) {
    vector<ll> f(p);
    f[0] = 1;
    for(ll i = 1; i < p; i++) f[i] = f[i-1] * i % p;    // not possible if p is too big
    ll res = 1;
    for (ll m = n; m > 1; m /= p) { // copy: n is still needed for the count
        if ((m/p) % 2) res = p - res;
        res = res * f[m%p] % p;
    }
    ll count = 0;
    do {
        n /= p;
        count += n;
    } while (n);
    return {res,count};
}
