#include "../utilities/template.h"

namespace polygonAreaSnippet {
#include "../../content/geometry/PolygonArea.h"
}
namespace polygonCutSnippet {
#include "../../content/geometry/PolygonCut.h"
}
namespace sideOfSnippet {
#include "../../content/geometry/sideOf.h"
}
namespace insidePolygonSnippet {
#include "../../content/geometry/InsidePolygon.h"
}
namespace segmentIntersectionSnippet {
#include "../../content/geometry/SegmentIntersection.h"
}

using P = pair<double, double>;
int main() {
	rep(it,0,500) {
		int N = rand() % 10 + 3;
		vector<P> ps;
		rep(i,0,N) ps.emplace_back(rand() % 10 - 5, rand() % 10 - 5);
		P p{rand() % 10 - 5, 0}, q{rand() % 10 - 5, 0};
		rep(i,0,N) rep(j,i+1,N) {
			P a = ps[i], b = ps[(i+1)%N];
			P c = ps[j], d = ps[(j+1)%N];
			P r1, r2;
			auto r = segmentIntersectionSnippet::segInter(a, b, c, d);
			if (sz(r) == 2) goto fail;
			if (sz(r) == 1) {
				if (i+1 == j || (j+1) % N == i) ;
				else goto fail;
			}
		}
		if (p == q) { fail: continue; }

		int count = 0;
		const int ITS = 400000;
		rep(it,0,ITS) {
			double x = rand() / (RAND_MAX + 1.0) * 10 - 5;
			double y = rand() / (RAND_MAX + 1.0) * 10 - 5;
			if (!insidePolygonSnippet::inPolygon(ps, P{x,y}, true)) continue;
			if (sideOfSnippet::sideOf(p, q, P{x,y}) > 0) continue;
			count++;
		}
		double approxArea = (double)count / ITS * 100;

		ps = polygonCutSnippet::polygonCut(ps, p, q);
		double realArea = ps.empty() ? 0.0 : abs(polygonAreaSnippet::polygonArea2(ps) / 2.0);

		// cout << setprecision(2) << fixed;
		assert(realArea - approxArea < 2e-1);
		// cout << N << ' ' << realArea << '\t' << approxArea << '\t' << realArea - approxArea << endl;

		// cerr << N << endl;
		// for(auto &x: ps) {
			// cout << x.x << ' ' << x.y << endl;
		// }
	}
	cout<<"Tests passed!"<<endl;
}
