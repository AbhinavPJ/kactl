/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: An ordered multiset of integers with order-statistic queries.
 * Stores (value, id) pairs so equal values remain distinct.
 * Time: O(\log N) per operation
 */
#pragma once

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using OMs = tree<pair<int,int>, null_type,
  less<pair<int,int>>, rb_tree_tag,
  tree_order_statistics_node_update>;
OMs t; int id=0;
t.insert({x,id++});                   // insert x
t.erase(t.find({x,id_to_erase}));     // erase one copy
t.lower_bound({x,INT_MIN});           // first >= x
t.upper_bound({x,INT_MAX});           // first > x
t.order_of_key({x,INT_MIN});          // # values < x
t.order_of_key({x,INT_MAX});          // # values <= x
