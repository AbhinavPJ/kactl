/**
 * Author: Simon Lindholm
 * Date: 2016-10-08
 * License: CC0
 * Source: me
 * Description: Zero-indexed segment tree with range add and range min query. Bounds are inclusive [l, r].
 * For range sum instead: func = a + b, neutral 0, and in push use tree[node] += lazy[node] * (end - start + 1).
 * Time: O(\log N).
 */
#pragma once

struct LazySegmentTree {
    int n;
    vector<long long> tree, lazy;
    
    long long func(long long a, long long b) {
        return min(a, b);
    }

    LazySegmentTree(vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n);
        lazy.resize(4 * n);
        build(arr, 0, n - 1, 1);
    }
    void build(vector<int>& arr, int start, int end, int node) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) / 2;
            build(arr, start, mid, 2 * node);
            build(arr, mid + 1, end, 2 * node + 1);
            tree[node] = func(tree[2 * node], tree[2 * node + 1]);
        }
    }
    void push(int node, int start, int end) {
        if (lazy[node] != 0) {
            tree[node] += lazy[node]; // for sum: lazy[node] * (end - start + 1)
            if (start != end) {
                lazy[2 * node] += lazy[node];
                lazy[2 * node + 1] += lazy[node];
            }   
            lazy[node] = 0;
        }
    }
    
    void updateRange(int node, int start, int end, int l, int r, int val) {
        push(node, start, end);
        if (start > r || end < l) return;
        if (start >= l && end <= r) {
            lazy[node] += val;
            push(node, start, end);
            return;
        }
        
        int mid = (start + end) / 2;
        updateRange(2 * node, start, mid, l, r, val);
        updateRange(2 * node + 1, mid + 1, end, l, r, val);
        push(2 * node, start, mid);
        push(2 * node + 1, mid + 1, end);
        tree[node] = func(tree[2 * node], tree[2 * node + 1]);
    }
    
    long long queryRange(int node, int start, int end, int l, int r) {
        if (start > r || end < l) return LLONG_MAX; // neutral for min
        push(node, start, end);
        if (start >= l && end <= r) {
            return tree[node];
        }
        int mid = (start + end) / 2;
        return func(queryRange(2 * node, start, mid, l, r),
                    queryRange(2 * node + 1, mid + 1, end, l, r));
    }
    
    // Public interface
    void updateRange(int l, int r, int val) {
        updateRange(1, 0, n - 1, l, r, val);
    }
    long long queryRange(int l, int r) {
        return queryRange(1, 0, n - 1, l, r);
    }
};
