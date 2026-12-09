#include "../utilities/template.h"

namespace polygonAreaSnippet {
#include "../../content/geometry/PolygonArea.h"
}
namespace polygonCenterSnippet {
#include "../../content/geometry/PolygonCenter.h"
}
namespace insidePolygonSnippet {
#include "../../content/geometry/InsidePolygon.h"
}

using P = pair<double, double>;

int main() {
	srand(0);
	vector<P> ps = {P{0,0}, P{6,4}, P{0,9}};
	int count = 0;
	P su{0,0};
	rep(it,0,100000) {
		double x = rand() / (RAND_MAX + 1.0);
		double y = rand() / (RAND_MAX + 1.0);
		x *= 10;
		y *= 10;
		if (!insidePolygonSnippet::inPolygon(ps, P{x,y}, true)) continue;
		count++;
		su.first += x;
		su.second += y;
	}
	su.first /= count;
	su.second /= count;
	double approxArea = (double)count / 100000 * 100;
	assert(abs(polygonAreaSnippet::polygonArea2(ps)/2.0 - approxArea) < 1);
	auto p = polygonCenterSnippet::polygonCenter(ps);
	assert(abs(p.first - su.first) < 1e-1 && abs(p.second - su.second) < 1e-1);
	cout<<"Tests passed!"<<endl;
}
