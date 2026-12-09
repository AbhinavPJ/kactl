/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Finds $x$, $y$ with $ax+by=\gcd(a,b)$ and returns $\gcd(a,b)$. If $a$ and $b$ are coprime, $x$ is the inverse of $a \pmod b$.
 * Time: O(\log \min(a,b))
 */
#pragma once

// a*x + b*y = gcd(a,b) can be used to find inverse
ll extended_gcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll d = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}
