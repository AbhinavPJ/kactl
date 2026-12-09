#include "../utilities/template.h"

#include "../../content/geometry/MinimumEnclosingCircle.h"

int main() {
	srand(2);
	rep(it,0,1000000) {
		int N = rand() % 20 + 1;
		// int N = 4;
		vector<P> ps;
		rep(i,0,N) {
			ps.emplace_back(rand() % 21 - 10, rand() % 21 - 10);
		}

		pair<P, double> pa = mec(ps);
		P mid = pa.first;
		double rad = pa.second;
		double maxDist = 0;
		for(auto &p: ps) {
			maxDist = max(maxDist, sqrt(norm(subD(p, mid))));
		}

		assert(abs(maxDist - rad) < 1e-6);

		rep(it2,0,50) {
			P q2 = subD(mid, P{1e-6 * sin(it2), 1e-6 * cos(it2)});
			for(auto &p: ps) {
				if(sqrt(norm(subD(p, q2))) > rad - 1e-7) goto fail;
			}
			assert(0);
fail:;
		}
	}
	cout<<"Tests passed!"<<endl;
}
