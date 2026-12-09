/**
 * Author: black_horse2014, chilli
 * Date: 2019-10-29
 * License: Unknown
 * Source: https://codeforces.com/gym/101673/submission/50481926
 * Description: Calculates the area of the union of $n$ polygons (not necessarily
 * convex). The points within each polygon must be given in CCW order.
 * (Epsilon checks may optionally be added to sideOf/sgn, but shouldn't be needed.)
 * Time: $O(N^2)$, where $N$ is the total number of points
 * Status: stress-tested, Submitted on ECNA 2017 Problem A
 */
#pragma once

using P = pair<double, double>;
inline P subD(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline double dot(P a, P b) { return a.first * b.first + a.second * b.second; }
inline double cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline double cross(P a, P b, P c) { return cross(subD(b, a), subD(c, a)); }
inline int sgn(int x) { return (x > 0) - (x < 0); }
inline int sgn(double x) { return (x > 0) - (x < 0); }
inline int sideOf(P a, P b, P c) { return sgn(cross(a, b, c)); }

double rat(P a, P b) { return sgn(b.first) ? a.first / b.first : a.second / b.second; }
double polyUnion(vector<vector<P>>& poly) {
	double ret = 0;
	rep(i,0,sz(poly)) rep(v,0,sz(poly[i])) {
		P A = poly[i][v], B = poly[i][(v + 1) % sz(poly[i])];
		vector<pair<double, int>> segs = {{0, 0}, {1, 0}};
		rep(j,0,sz(poly)) if (i != j) {
			rep(u,0,sz(poly[j])) {
				P C = poly[j][u], D = poly[j][(u + 1) % sz(poly[j])];
				int sc = sideOf(A, B, C), sd = sideOf(A, B, D);
				if (sc != sd) {
					double sa = cross(C, D, A), sb = cross(C, D, B);
					if (min(sc, sd) < 0)
						segs.emplace_back(sa / (sa - sb), sgn(sc - sd));
				} else if (!sc && !sd && j<i && sgn(dot(subD(B, A), subD(D, C)))>0){
					segs.emplace_back(rat(subD(C, A), subD(B, A)), 1);
					segs.emplace_back(rat(subD(D, A), subD(B, A)), -1);
				}
			}
		}
		sort(all(segs));
		for (auto& s : segs) s.first = min(max(s.first, 0.0), 1.0);
		double sum = 0;
		int cnt = segs[0].second;
		rep(j,1,sz(segs)) {
			if (!cnt) sum += segs[j].first - segs[j - 1].first;
			cnt += segs[j].second;
		}
		ret += cross(A, B) * sum;
	}
	return ret / 2;
}
