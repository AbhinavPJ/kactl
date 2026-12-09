/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Euler's totient $\phi(i)$ and M\"obius $\mu(i)$ for all $0 \le i \le n$, where n = phi.size()-1.
 * $\phi(n) = n \prod_{p|n}(1-1/p)$, $\sum_{d|n} \phi(d) = n$.
 * Euler's theorem: $\gcd(a,n)=1 \Rightarrow a^{\phi(n)} \equiv 1 \pmod n$.
 * Time: O(n \log \log n)
 */
#pragma once
void phi_mu_1_to_n(vector<int>& phi, vector<int>& mu){
  int n = phi.size()-1;
  mu.assign(n+1, 1); mu[0] = 0;
  for(int i = 0; i <= n; i++) phi[i] = i;
  for(int i = 2; i <= n; i++) if(phi[i] == i){ // i is prime
    for(int j = i; j <= n; j += i) phi[j] -= phi[j]/i, mu[j] = -mu[j];
    for(long long j = 1LL*i*i; j <= n; j += 1LL*i*i) mu[j] = 0;
  }
}
