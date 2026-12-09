/**
 * Author: chilli, Takanori MAEHARA
 * Date: 2019-11-02
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/geometry/rectilinear_mst.cc
 * Description: Given N points, returns up to 4*N edges, which are guaranteed
 * to contain a minimum spanning tree for the graph with edge weights w(p, q) =
 * |p.first - q.first| + |p.second - q.second|. Edges are in the form (distance, src, dst). Use a
 * standard MST algorithm on the result to find the final MST.
 * Time: O(N \log N)
 * Status: Stress-tested
 */
#pragma once
using P = pair<int, int>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
vector<array<int, 3>> manhattanMST(vector<P> ps) {
	vi id(sz(ps));
	iota(all(id), 0);
	vector<array<int, 3>> edges;
	rep(k,0,4) {
		sort(all(id), [&](int i, int j) {
		     return subLL(ps[i], ps[j]).first < subLL(ps[j], ps[i]).second;});
		map<int, int> sweep;
		for (int i : id) {
			for (auto it = sweep.lower_bound(-ps[i].second);
				        it != sweep.end(); sweep.erase(it++)) {
				int j = it->second;
				P d = subLL(ps[i], ps[j]);
				if (d.second > d.first) break;
				edges.push_back({d.second + d.first, i, j});
			}
			sweep[-ps[i].second] = i;
		}
		for (P& p : ps) p = k & 1 ? P{-p.first, p.second} : P{p.second, p.first};
	}
	return edges;
}
