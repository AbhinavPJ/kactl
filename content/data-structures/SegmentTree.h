/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: folklore
 * Description: Zero-indexed recursive min-tree with point update. Bounds are inclusive [l, r].
 * Can be changed by modifying func and the neutral element.
 * Time: O(\log N)
 */
#pragma once

struct SegmentTree {
    int n;
    vector<int> tree;
    
    int func(int a, int b) {
        return min(a, b);
    }
    
    SegmentTree(vector<int>& arr) {
        n = arr.size();
        tree.resize(4 * n);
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
    
    int query(int start, int end, int l, int r, int node) {
        // Complete overlap
        if (l <= start && end <= r) {
            return tree[node];
        }
        // No overlap
        if (start > r || end < l) {
            return INT_MAX; // neutral element for min
        }
        // Partial overlap
        int mid = (start + end) / 2;
        return func(query(start, mid, l, r, 2 * node),
                    query(mid + 1, end, l, r, 2 * node + 1));
    }
    
    void update(int start, int end, int idx, int val, int node) {
        if (start == end) {
            tree[node] = val;
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid) {
                update(start, mid, idx, val, 2 * node);
            } else {
                update(mid + 1, end, idx, val, 2 * node + 1);
            }
            tree[node] = func(tree[2 * node], tree[2 * node + 1]);
        }
    }
    // Public interface
    int query(int l, int r) {
        return query(0, n - 1, l, r, 1);
    }
    
    void update(int idx, int val) {
        update(0, n - 1, idx, val, 1);
    }
};
