/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: An ordered multiset of integers with order-statistic queries.
 * Stores (value, id) pairs so equal values remain distinct.
 * Time: O(log N) per operation
 */
#pragma once

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <climits>
#include <functional>
#include <utility>

using OMs = __gnu_pbds::tree<pair<int, int>, __gnu_pbds::null_type,
                             less<pair<int, int>>, __gnu_pbds::rb_tree_tag,
                             __gnu_pbds::tree_order_statistics_node_update>;

void orderedMultisetExample(int x, int idToErase) {
  OMs values;
  int nextId = 0;
  values.insert({x, nextId++});
  values.insert({x, nextId++});
  values.erase(values.find({x, idToErase}));
  auto firstAtLeastX = values.lower_bound({x, INT_MIN});
  auto firstGreaterThanX = values.upper_bound({x, INT_MAX});
  int countLessThanX = values.order_of_key({x, INT_MIN});
  int countAtMostX = values.order_of_key({x, INT_MAX});
}
