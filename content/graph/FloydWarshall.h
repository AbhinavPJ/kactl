/**
 * Author: Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Floyd–Warshall_algorithm
 * Description: Calculates all-pairs shortest path in a directed graph that might have negative edge weights.
 * Input is an distance matrix $m$, where $m[i][j] = \texttt{inf}$ if $i$ and $j$ are not adjacent.
 * As output, $m[i][j]$ is set to the shortest distance between $i$ and $j$, \texttt{inf} if no path,
 * or \texttt{-inf} if the path goes through a negative-weight cycle.
 * Time: O(N^3)
 * Status: slightly tested
 */
#pragma once
const long long inf = 1LL << 62;
void floydWarshall(vector<vector<long long>> &d) {
  int n = (int)d.size();
  for (int u = 0; u < n; u++)
    d[u][u] = min(d[u][u], 0LL);
  for (int k = 0; k < n; k++)
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++)
      if (d[u][k] != inf && d[k][v] != inf)
        d[u][v] = min(d[u][v], max(d[u][k] + d[k][v], -inf));
  for (int k = 0; k < n; k++) if (d[k][k] < 0)
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++)
      if (d[u][k] != inf && d[k][v] != inf) d[u][v] = -inf;
}
