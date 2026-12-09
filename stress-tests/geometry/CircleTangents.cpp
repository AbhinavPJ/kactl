#include "../utilities/template.h"

namespace circleTangentsSnippet {
#include "../../content/geometry/CircleTangents.h"
}
namespace lineDistanceSnippet {
#include "../../content/geometry/lineDistance.h"
}
#include "../utilities/randGeo.h"

using P = pair<double, double>;
double dist(P a, P b) { return hypot(a.first - b.first, a.second - b.second); }
signed main() {
	for (int i = 0; i < 1000000; i++) {
		P c1 = randIntPt(5), c2 = randIntPt(5);
		double r1 = sqrt(rand()%20), r2 = sqrt(rand()%20);
		for (auto sgn : {-1, 1}) {
			auto tans = circleTangentsSnippet::tangents(c1, r1, c2, sgn * r2);

			if (tans.size() ==1) {
				assert(dist(tans[0].first, tans[0].second) < 1e-8);
				assert(abs(dist(tans[0].first, c1) - r1) < 1e-8);
				assert(abs(dist(tans[0].first, c2) - r2) < 1e-8);
			} else if (tans.size() == 2) {
				for (auto l : tans) {
					assert(abs(abs(lineDistanceSnippet::lineDist(l.first, l.second, c1))-r1) < 1e-8);
					assert(abs(abs(lineDistanceSnippet::lineDist(l.first, l.second, c2))-r2) < 1e-8);
				}
			}
		}
	}
	cout<<"Tests passed!"<<endl;
}
