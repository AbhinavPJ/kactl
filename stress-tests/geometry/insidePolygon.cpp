#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < int(b); ++i)
#define all(x) x.begin(), x.end()
#define sz(x) (int)(x).size()

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;


const double EPS =1e-8;
#include "../utilities/genPolygon.h"
#include "../../content/geometry/InsidePolygon.h"
namespace old {

#include "../../content/geometry/OnSegment.h"
#include "../../content/geometry/SegmentDistance.h"

bool insidePolygon(const vector<PointD> &poly, PointD p, bool strict = true) {
	int n = 0;
	for (int i = 0, j = (int)poly.size() - 1; i < (int)poly.size(); j = i++) {
		if (onSegment(poly[i], poly[j], p)) return !strict;
		n += (max(poly[i].second, poly[j].second) > p.second &&
		      min(poly[i].second, poly[j].second) <= p.second &&
		      (cross(subD(poly[j], poly[i]), subD(p, poly[i])) > 0) ==
			      (poly[i].second <= p.second));
	}
	return n & 1;
}
}
using P = PointD;
bool eq(P a, P b) {
	return sqrt(norm(subD(a, b))) < EPS;
}
const int NUMPOLY=100;
const int PTPERPOLY=100;
void test(int numPts, int range) {
	rep(i,0,NUMPOLY) {
		vector<P> poly;
		rep(j,0, numPts)
			poly.push_back(P(rand()%range, rand()%range));
		poly = genPolygon(poly);
		rep(i,0,PTPERPOLY){
			P p(rand()%range, rand()%range);
			assert(inPolygon(poly, p, true) == old::insidePolygon(poly, p, true));
			assert(inPolygon(poly, p, false) == old::insidePolygon(poly, p, false));
		}
	}

}
int main() {
	test(20,5);
	test(1001,100);
	test(1000,1000);
	cout<<"Tests passed!"<<endl;
}
