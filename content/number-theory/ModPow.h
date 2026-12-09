/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: $a^b \bmod p$ and the inverse of $a$ mod a prime $p$. Safe for $p$ up to $2^{63}$.
 * Time: O(\log b)
 */
#pragma once

ll powmod(ll a, ll b, ll p){ 
    a %= p; 
    if (a == 0) return 0;
    ll product = 1;
    while(b > 0){
        if (b&1){    
            product = (__uint128_t)product * a % p;
            product %= p;
            --b;
        }
        a = (__uint128_t)a * a % p;
        a %= p;
        b /= 2;    
    }
    return product;
}

ll invmod(ll a, ll p){ 
    return powmod(a, p-2, p);
}

// used by NumberTheoreticTransform, BerlekampMassey, MatrixInverse-mod
const ll mod = 1000000007;
ll modpow(ll b, ll e) { return powmod(b, e, mod); }
