/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Smallest prime factor sieve on $[0, n]$ where n = sf.size()-1. Afterwards sf[i] = 0 if i is prime (also for 0 and 1), else a prime factor of i.
 * Time: O(n \log \log n)
 */
#pragma once

void spf(vector<int>& sf){
    int n = sf.size()-1;
    fill(sf.begin(),sf.end(),0); // 0 => prime  (note 0 and 1 also have 0)
    for(int p = 2; p * p <= n; p++) if(!sf[p]) for(int i = p*p; i <= n; i += p) sf[i] = p;
}
