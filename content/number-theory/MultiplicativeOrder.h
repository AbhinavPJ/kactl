/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Smallest $o > 0$ with $g^o \equiv 1 \pmod p$, or -1 if $\gcd(g,p) > 1$. Needs phi (phi\_1\_to\_n) and sf (spf) computed up to at least p.
 * Time: O(\log^2 p)
 */
#pragma once

#include "ModPow.h"

// smallest o s.t. g^o = 1 mod p, input requires phi function and spf 
int order(int g, int p, vector<int>& phi, vector<int>& sf){
    if(gcd(g,p) > 1) return -1;
    vector<int> pf;
    int x = phi[p];
    while(sf[x]){
        if(pf.empty() || pf.back() != sf[x]) pf.push_back(sf[x]);
        x /= sf[x];
    }
    if(x > 1 && (pf.empty() || pf.back() != x)) pf.push_back(x);
    int ans = phi[p];
    for(int y : pf){
        while(ans%y == 0){
            if(powmod(g,ans/y,p) == 1) ans /= y;
            else break;
        }
    }
    return ans;
}
