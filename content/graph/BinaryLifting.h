/**
 * Author: Johan Sannemo
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Binary lifting for LCA queries. Call dfs(root, -1) first.
 * Time: construction $O(N \log N)$, queries $O(\log N)$
 */
#pragma once

struct BinaryLCA {
    int n, lim;
    vvi adj;
    vi depth;
    vvi lca;
    
    BinaryLCA(int n1, vvi &adjList) {
        n = n1;
        lim = (int)log2(n)+1;
        adj = adjList;
        depth.resize(n, 0);
        lca.assign(n, vi(lim, -1));
    }
    void dfs(int v, int p) { //starting from node 1
        lca[v][0] = p;
        for (int i = 1; i < lim; ++i) {
            if (lca[v][i - 1] != -1) {
                lca[v][i] = lca[lca[v][i - 1]][i - 1];
            }
        }
        for (int u : adj[v]) {
            if (u != p) {
                depth[u] = depth[v] + 1;
                dfs(u, v);
            }
        }
    }
    int getLCA(int a, int b) {
        if (depth[a] < depth[b])
            swap(a, b);

        int diff = depth[a] - depth[b];
        for (int i = 0; i < lim; ++i) {
            if ((diff >> i) & 1)
                a = lca[a][i];
        }
        if (a == b)
            return a;
        for (int i = lim - 1; i >= 0; --i) {
            if (lca[a][i] != -1 && lca[a][i] != lca[b][i]) {
                a = lca[a][i];
                b = lca[b][i];
            }
        }
        return lca[a][0];
    }
};
