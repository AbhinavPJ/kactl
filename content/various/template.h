/**
 * Author: VectorVirtuoso
 * Date: 2026-01-30
 * License: CC0
 * Source: me
 * Description: My Template for competitive programming (modpow, modinv, sieve, factorials, nCr, gcd).
 * Status: tested
 */
#pragma once
#include <bits/stdc++.h>  /** keep-include */
using namespace std;

using ll = long long;
using ld = long double;
#define MOD 1000000007
#define MOD2 998244353

#define int long long
#define double long double
#define endl '\n'

const long long md = 998244353;
long long modpow(long long a, long long b) {
    long long res = 1;
    a %= md;
    while (b > 0) {
        if (b & 1) res = (res * a) % md;
        a = (a * a) % md;
        b >>= 1;
    }
    return res;
}

long long modinv(long long q) {
    return modpow(q, md - 2);
}

vector<int> sieve(int n) {
    vector<char> is_prime(n + 1, 1);
    vector<int> primes;
    if (n < 2) return primes;
    is_prime[0] = is_prime[1] = 0;
    for (int i = 2; 1LL * i * i <= n; i++) {
        if (is_prime[i]) {
            for (long long j = 1LL * i * i; j <= n; j += i)
                is_prime[j] = 0;
        }
    }
    for (int i = 2; i <= n; i++)
        if (is_prime[i]) primes.push_back(i);
    return primes;
}

vector<long long> fact, invfact;

void init_factorials(int n) {
    fact.resize(n + 1);
    invfact.resize(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++)
        fact[i] = fact[i - 1] * i % md;
    invfact[n] = modinv(fact[n]);
    for (int i = n - 1; i >= 0; i--)
        invfact[i] = invfact[i + 1] * (i + 1) % md;
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % md * invfact[n - r] % md;
}
long long nCr_big(long long n, int r) {
    if (r < 0 || r > n) return 0;
    long long num = 1;
    for (int i = 0; i < r; i++) num = num * ((n - i) % md) % md;
    return num * invfact[r] % md;
}

long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

void solve()
{//std::cout << std::fixed << std::setprecision(3) << small_num;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // your code goes here
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}
