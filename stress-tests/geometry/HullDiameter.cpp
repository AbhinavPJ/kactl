#include "../utilities/template.h"

namespace convexHullSnippet {
#include "../../content/geometry/ConvexHull.h"
}
namespace hullDiameterSnippet {
#include "../../content/geometry/HullDiameter.h"
}

using P = pair<ll, ll>;
ll dist2(P a, P b) {
	ll dx = a.first - b.first, dy = a.second - b.second;
	return dx * dx + dy * dy;
}

int main() {
	srand(2);
	rep(it,0,1000000) {
		int N = (rand() % 10) + 1;
		vector<P> ps;
		rep(i,0,N) {
			ps.emplace_back(rand() % 11 - 5, rand() % 11 - 5);
		}
		ll r1 = 0;
		rep(i,0,N) rep(j,0,i) {
			r1 = max(r1, dist2(ps[i], ps[j]));
		}
		auto pa = hullDiameterSnippet::hullDiameter(convexHullSnippet::convexHull(ps));
		ll r2 = ps.empty() ? 0LL : dist2(pa[0], pa[1]);
		assert(r1 == r2);
	}
	cout<<"Tests passed!"<<endl;
}
