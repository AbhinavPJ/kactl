/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Ordered set / multiset with order statistics. \texttt{find\_by\_order(k)} gives the k-th element (0-indexed), \texttt{order\_of\_key(x)} the number of elements $<$ x.
 * Time: O(\log N)
 */
#pragma once

#include <ext/pb_ds/assoc_container.hpp> /** keep-include */
#include <ext/pb_ds/tree_policy.hpp> /** keep-include */
using namespace __gnu_pbds;

typedef tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update> ll_indexed_set;
typedef tree<ll,null_type,less_equal<ll>,rb_tree_tag,tree_order_statistics_node_update> ll_indexed_multiset;
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> indexed_set;
typedef tree<int,null_type,less_equal<int>,rb_tree_tag,tree_order_statistics_node_update> indexed_multiset; 
// to erase do s.erase(s.find_by_order(s.order_of_key(key)))
// by using less_equal the functionality of lower_bound and upper_bound is reversed
// std::priority_queue<int, std::vector<int>, std::greater<int>> min_pq;
// __builtin_popcountll(x) return no. of set bits in x
