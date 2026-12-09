#include "../utilities/template.h"

namespace lineProjectionSnippet {
#include "../../content/geometry/LineProjectionReflection.h"
}
namespace lineDistanceSnippet {
#include "../../content/geometry/lineDistance.h"
}

using P = pair<double, double>;
P add(P a, P b) { return {a.first + b.first, a.second + b.second}; }
P scale(P a, double k) { return {a.first * k, a.second * k}; }
double dist(P a, P b) { return hypot(a.first - b.first, a.second - b.second); }
int main() {
	cin.sync_with_stdio(0);
	cin.tie(0);
	const int lim = 5;
	for (int i = 0; i < 100000; i++) {
		P p = P(rand() % lim, rand() % lim);
		P a = P(rand() % lim, rand() % lim);
		P b = P(rand() % lim, rand() % lim);
		while (a == b)
			b = P(rand() % lim, rand() % lim);
		auto proj = lineProjectionSnippet::lineProj(a, b, p, false);
		auto refl = lineProjectionSnippet::lineProj(a, b, p, true);
		assert(lineDistanceSnippet::lineDist(a, b, proj) < 1e-8);
		auto manProj = scale(add(refl, p), .5);
		assert(dist(proj, manProj) < 1e-8);
	}
	cout<<"Tests passed!"<<endl;
}
