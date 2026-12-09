#include "../utilities/template.h"

namespace convexHullSnippet {
#include "../../content/geometry/ConvexHull.h"
}
namespace pointInsideHullSnippet {
#include "../../content/geometry/PointInsideHull.h"
}
namespace insidePolygonSnippet {
#include "../../content/geometry/InsidePolygon.h"
}

using P = pair<long long, long long>;

int main() {
	rep(it,0,100000) {
		int N = rand() % 15;
		vector<P> ps;
		rep(i,0,N) ps.emplace_back(rand() % 20 - 10, rand() % 20 - 10);
		vector<P> ps2 = convexHullSnippet::convexHull(ps);
		if (ps2.empty()) continue;
		rep(it2,0,20) {
			int x = rand() % 22 - 11;
			int y = rand() % 22 - 11;
			P p{x,y};
			assert(insidePolygonSnippet::inPolygon(ps2, p, true) ==
			       pointInsideHullSnippet::inHull(ps2, p, true));
			assert(insidePolygonSnippet::inPolygon(ps2, p, false) ==
			       pointInsideHullSnippet::inHull(ps2, p, false));
		}
	}
	cout<<"Tests passed!"<<endl;
}
