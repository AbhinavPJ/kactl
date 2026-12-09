/**
 * Author: Lukas Polacek
 * Date: 2009-10-26
 * License: CC0
 * Source: folklore
 * Description: Disjoint-set data structure (1-indexed, smaller index becomes the root).
 * Time: $O(\log N)$ amortized
 */
#pragma once

struct DSU{
vi parent;
DSU(int n) {
    parent.resize(n+1);
    loop1(i,n)
    parent[i]=i;
}
int find_set(int v) {
    if (v == parent[v])
        return v;
    return parent[v]=find_set(parent[v]);
}

void union_sets(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a != b)
    { if(a>b) swap(a,b);
        parent[b] = a;
}}
};
