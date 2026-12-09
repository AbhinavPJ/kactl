#include "../utilities/template.h"

namespace convexHullSnippet {
#include "../../content/geometry/ConvexHull.h"
}
namespace lineHullSnippet {
#include "../../content/geometry/LineHullIntersection.h"
}

using TestPoint = pair<long long, long long>;
using DoublePoint = pair<double, double>;
TestPoint testSub(TestPoint a, TestPoint b) { return {a.first - b.first, a.second - b.second}; }
long long testCross(TestPoint a, TestPoint b) { return a.first * b.second - a.second * b.first; }
long long dotLL(TestPoint a, TestPoint b) { return a.first * b.first + a.second * b.second; }
DoublePoint toDouble(TestPoint p) { return {(double)p.first, (double)p.second}; }
DoublePoint subDouble(DoublePoint a, DoublePoint b) { return {a.first - b.first, a.second - b.second}; }
double dotDouble(DoublePoint a, DoublePoint b) { return a.first * b.first + a.second * b.second; }

int segmentIntersection(const TestPoint& s1, const TestPoint& e1,
		const TestPoint& s2, const TestPoint& e2, DoublePoint& r1, DoublePoint& r2) {
	if (e1==s1) {
		if (e2==s2) {
			if (e1==e2) { r1 = toDouble(e1); return 1; } //all equal
			else return 0; //different point segments
		} else return segmentIntersection(s2,e2,s1,e1,r1,r2);//swap
	}
	//segment directions and separation
	TestPoint v1 = testSub(e1, s1), v2 = testSub(e2, s2), d = testSub(s2, s1);
	auto a = testCross(v1, v2), a1 = testCross(v1, d), a2 = testCross(v2, d);
	if (a == 0) { //if parallel
		auto b1=dotLL(s1, v1), c1=dotLL(e1, v1),
		     b2=dotLL(s2, v1), c2=dotLL(e2, v1);
		if (a1 || a2 || max(b1,min(b2,c2))>min(c1,max(b2,c2)))
			return 0;
		r1 = toDouble(min(b2,c2)<b1 ? s1 : (b2<c2 ? s2 : e2));
		r2 = toDouble(max(b2,c2)>c1 ? e1 : (b2>c2 ? s2 : e2));
		return 2-(r1==r2);
	}
	if (a < 0) { a = -a; a1 = -a1; a2 = -a2; }
	if (0<a1 || a<-a1 || 0<a2 || a<-a2)
		return 0;
	r1 = {s1.first - (double)v1.first * a2 / a, s1.second - (double)v1.second * a2 / a};
	return 1;
}

int main() {
	srand(2);
	rep(it,0,1000000) {
		// cout<<endl;
		// cout<<"it: "<<it<<endl;
		int N = rand() % 15;
		vector<TestPoint> ps2;
		rep(i,0,N) ps2.emplace_back(rand() % 20 - 10, rand() % 20 - 10);
		vector<TestPoint> ps = convexHullSnippet::convexHull(ps2);
		if (ps.empty()) continue;
		TestPoint p{rand() % 20 - 10, rand() % 20 - 10};
		TestPoint q{rand() % 20 - 10, rand() % 20 - 10};

		N = sz(ps);

		TestPoint delta = testSub(q, p);
		TestPoint farp{p.first - delta.first * 50, p.second - delta.second * 50};
		TestPoint farq{p.first + delta.first * 50, p.second + delta.second * 50};

		auto res = lineHullSnippet::lineHull(p, q, ps);
		pii r = {res[0], res[1]};

		if (p == q) continue;

		auto fail = [&](int line) {
			cerr << sz(ps) << endl;
			for (auto &p : ps) cout << p.first << ',' << p.second << ' ';
			cout<<endl;
			cout << "line: " << p.first << ',' << p.second << ' '
			     << q.first << ',' << q.second << endl;
			cout << "-> " << r.first << ' ' << r.second << endl;
			cout << "@line " << line << endl;
			abort();
		};
#define FAIL() fail(__LINE__)

		int any = 0, gen = 0, corner = -1, waspar = 0;
		vector<pair<DoublePoint, int>> hits;
		rep(iter,0,2) rep(i,0,N) {
			DoublePoint r1, r2;
			int j = (i+1) % N;
			int qu = segmentIntersection(farp, farq, ps[i], ps[j], r1, r2);
			if (qu && testCross(delta, testSub(ps[j], ps[i])) == 0) { // parallel
				if (N != 2) {
					if (!(r.first == i || r.second == i)) FAIL();
				}
				// cerr << i << ' ' << j << ' ' << r.first << ' ' << r.second << endl;
				// assert(r.first == i && r.second == j);
				any = 1;
				if (iter == 0) gen = 10;
				waspar = 1;
			}
			else if (qu) {
				assert(qu != 2);
				if (r1 == toDouble(ps[i])) {
					int k = (i-1+N) % N;
					if (!(r.first == i || r.second == i || r.first == k || r.second == k)) FAIL();
					if (iter == 1 && !waspar && !(r.first == i || r.second == i)) FAIL();
					if (iter == 0) corner = i;
					if (iter == 0) gen++;
					if (iter == 0) hits.emplace_back(r1, i);
				}
				else if (r1 == toDouble(ps[j])) {
					if (!(r.first == i || r.second == i || r.first == j || r.second == j)) FAIL();
					if (iter == 1 && !waspar && !(r.first == j || r.second == j)) FAIL();
					if (iter == 0) corner = j;
					if (iter == 0) gen++;
				}
				else {
					if (!(r.first == i || r.second == i)) FAIL();
					if (iter == 0) gen = 10;
					if (iter == 0) hits.emplace_back(r1, i);
				}
				any = 1;
			}
		}

		if (!any) {
			assert(r.first == -1 && r.second == -1);
			continue;
		}
		if (!waspar) {
			if (r.first == r.second) FAIL();
		}
		if (gen == 2) {
			assert(r.first == corner);
			if (r.second != -1) FAIL();
		}
		if (N > 2 && (sz(hits) == 1) != (r.second == -1 || r.first == r.second)) {
			cout<<"res: "<<r.first<<' '<<r.second<<endl;
			FAIL();
		}
		assert(sz(hits) <= 2);
		if (r.first != r.second && sz(hits) == 2) {
			assert(r.second != -1);
			assert(hits[0].second != hits[1].second);
			assert(hits[0].second == r.first || hits[0].second == r.second);
			assert(hits[1].second == r.first || hits[1].second == r.second);
			double dist0 = dotDouble(subDouble(hits[0].first, toDouble(p)), toDouble(delta));
			double dist1 = dotDouble(subDouble(hits[1].first, toDouble(p)), toDouble(delta));
			if (hits[0].second == r.first) {
				if (!(dist0 <= dist1)) FAIL();
			}
			else {
				if (!(dist0 >= dist1)) FAIL();
			}
		}

		res = lineHullSnippet::lineHull(q, p, ps);
		pii R = {res[0], res[1]};
		if (r.second == -1) {
			assert(R == r);
		}
		else if (N == 2 && r.first == r.second) {
			assert(R.first == R.second);
		}
		else {
			assert(R.first == r.second);
			assert(R.second == r.first);
		}
	}
	cout<<"Tests passed!"<<endl;
}
