/**
 * Author: VectorVirtuoso
 * Date: 2026-01-30
 * License: CC0
 * Source: me
 * Description: My Template for competitive programming.
 * Status: tested
 */
#pragma once
#include <bits/stdc++.h>  /** keep-include */
#include <ext/pb_ds/assoc_container.hpp>  /** keep-include */
#include <ext/pb_ds/tree_policy.hpp>  /** keep-include */
using namespace std;
using namespace __gnu_pbds;
#define int ll
#define endl '\n'
#define fast_io ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr)
#define pb push_back
#define re resize
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define all1(x) (x).begin() + 1, (x).end()
#define loop(i, n) for (int i = 0; i < n; i++)
#define loop1(i, n) for (int i = 1; i <= n; i++)
#define print(x) cout << #x << ": " << x << endl << flush
typedef long long ll;
typedef vector<int> vi;
typedef array<int, 2> ii;
typedef array<int, 3> ti;
typedef vector<ii> vii;
typedef vector<ti> vti;
typedef vector<vi> vvi;
typedef priority_queue<int> pq;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> oset;	   // ordered set
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> oms; // ordered multiset
const int inf = 1e17;
const int mod = 1e9 + 7;
void solve() {}
signed main() {
	fast_io;
	int t = 1;
	cin >> t;
	while (t--)
		solve();
	return 0; }