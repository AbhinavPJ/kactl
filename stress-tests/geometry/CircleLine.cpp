#include "../utilities/template.h"
#include "../utilities/randGeo.h"

namespace lineDistanceSnippet {
#include "../../content/geometry/lineDistance.h"
}
namespace circleLineSnippet {
#include "../../content/geometry/CircleLine.h"
}

using P = pair<double, double>;
P sub(P a, P b) { return {a.first - b.first, a.second - b.second}; }
P add(P a, P b) { return {a.first + b.first, a.second + b.second}; }
P scale(P a, double k) { return {a.first * k, a.second * k}; }
double dist(P a, P b) { return hypot(a.first - b.first, a.second - b.second); }
int main() {
	{
		auto res = circleLineSnippet::circleLine(P{0, 0}, 1, P{-1, -1}, P{1, 1});
		assert(res.size() == 2);
		assert(dist(res[1], P{sqrt(2)/2, sqrt(2)/2}) < 1e-8);
	}
	{
		auto res = circleLineSnippet::circleLine(P{0, 0}, 1, P{-5, 1}, P{5, 1});
		assert(res.size() == 1);
		assert(dist(res[0], P{0, 1}) < 1e-8);
	}
	{
		auto res = circleLineSnippet::circleLine(P{4, 4}, 1, P{0, 0}, P{5, 0});
		assert(res.size() == 0);
	}
	rep(it,0,100000) {
		P a = randIntPt(5);
		P b = randIntPt(5);
		P c = randIntPt(5);
		if (a == b) {
			// Not a well defined line
			continue;
		}
		double r = sqrt(rand() % 49);
		vector<P> points = circleLineSnippet::circleLine(c, r, a, b);

		// Soundness
		assert(sz(points) <= 2);
		for (P p : points) {
			// Point is on circle
			assert(abs(dist(p, c) - r) < 1e-6);
			// Point is on line
			assert(lineDistanceSnippet::lineDist(a, b, p) < 1e-6);
		}

		// Best-effort completeness check:
		// in some easy cases we must have points in the intersection.
		if (dist(a, c) < r - 1e-6 || dist(b, c) < r - 1e-6 ||
		    dist(scale(add(a, b), .5), c) < r - 1e-6) {
			assert(!points.empty());
		}
	}
	cout<<"Tests passed!"<<endl;
}
