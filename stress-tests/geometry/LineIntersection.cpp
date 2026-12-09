#include "../utilities/template.h"

namespace lineIntersectionSnippet {
#include "../../content/geometry/lineIntersection.h"
}
namespace lineDistanceSnippet {
#include "../../content/geometry/lineDistance.h"
}

using P = pair<double, double>;

int main() {
	rep(t,0,1000000) {
		const int GRID=10;
		P a{(double)(rand()%GRID), (double)(rand()%GRID)};
		P b{(double)(rand()%GRID), (double)(rand()%GRID)};
		P c{(double)(rand()%GRID), (double)(rand()%GRID)};
		P d{(double)(rand()%GRID), (double)(rand()%GRID)};
		auto pa = lineIntersectionSnippet::lineInter(a,b,c,d);
		if (pa.first == 1) {
			assert(lineDistanceSnippet::lineDist(a, b, pa.second) < 1e-8);
			assert(lineDistanceSnippet::lineDist(c, d, pa.second) < 1e-8);
		}
	}
	cout<<"Tests passed!"<<endl;
}
