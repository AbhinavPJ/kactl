/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Source: folklore
 * Description: Zero-indexed bottom-up min-tree with point update. Query is on [l, r).
 * Can be changed by modifying Node, func and the neutral element.
 * Time: O(\log N)
 */
#pragma once

struct Node {
    int val;
};

struct IterativeSegmentTree {
    int n;
    vector<Node> tree;
    
    void func(Node& merged, const Node& a, const Node& b) {
        merged.val = min(a.val, b.val);
    }
    
    IterativeSegmentTree(vector<int>& arr) {
        n = arr.size();
        tree.resize(2 * n);
        // Copy array to second half
        for (int i = 0; i < n; i++) {
            tree[n + i].val = arr[i];
        }
        // Build parents
        for (int i = n - 1; i > 0; i--) {
            func(tree[i], tree[2 * i], tree[2 * i + 1]);
        }
    }
    
    void update(int pos, int value) {
        pos += n;
        tree[pos].val = value;
        while (pos > 1) {
            pos >>= 1;
            func(tree[pos], tree[2 * pos], tree[2 * pos + 1]);
        }
    }
    
    // [l, r)
    Node query(int l, int r) {
        l += n;
        r += n;
        Node res, lRes, rRes, tmp;
        res.val = INT_MAX; // neutral element for min
        lRes = rRes = res;
        while (l < r) {
            if (l & 1) {
                func(tmp, lRes, tree[l++]);
                lRes = tmp;
            }
            if (r & 1) {
                func(tmp, tree[--r], rRes);
                rRes = tmp;
            }
            l >>= 1;
            r >>= 1;
        }
        func(res, lRes, rRes);
        return res;
    }
};
