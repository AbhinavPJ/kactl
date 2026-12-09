/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Sum over subsets. f has size $2^K$; afterwards
 * f[mask] = sum of the original f[sub] over all sub $\subseteq$ mask.
 * For sums over supersets use \texttt{if (!(mask >> b \& 1))} and \texttt{f[mask | 1 << b]}.
 * Time: O(K 2^K)
 */
#pragma once
void sos(vector<long long>& f, int K) {
  for (int b = 0; b < K; b++)
    for (int mask = 0; mask < 1 << K; mask++)
      if (mask>>b&1) f[mask]+=f[mask^(1<<b)];
}
