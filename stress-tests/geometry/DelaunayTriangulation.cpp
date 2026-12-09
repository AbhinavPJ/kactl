#include "../utilities/template.h"

namespace delaunaySnippet {
#include "../../content/geometry/DelaunayTriangulation.h"
}
namespace convexHullSnippet {
#include "../../content/geometry/ConvexHull.h"
}
namespace polygonAreaSnippet {
#include "../../content/geometry/PolygonArea.h"
}
#define P P2
namespace circumcircleSnippet {
#include "../../content/geometry/circumcircle.h"
}
#undef P

using P = pair<long long, long long>;
using P2 = pair<double, double>;
long long dist2(P a, P b) {
  long long dx = a.first - b.first, dy = a.second - b.second;
  return dx * dx + dy * dy;
}
int main() {
#if defined(__GLIBC__)
  feenableexcept(29);
#endif
  rep(it, 0, 100000) {
    {
      vector<P> ps;
      int N = rand() % 20 + 1;
      rep(i, 0, N) {
        ps.emplace_back(rand() % 100 - 50, rand() % 100 - 50);
      }

      auto coc = [&](int i, int j, int k, int l) {
        double a = sqrt(dist2(ps[i], ps[j]));
        double b = sqrt(dist2(ps[j], ps[k]));
        double c = sqrt(dist2(ps[k], ps[l]));
        double d = sqrt(dist2(ps[l], ps[i]));
        double e = sqrt(dist2(ps[i], ps[k]));
        double f = sqrt(dist2(ps[j], ps[l]));
        double q = a * c + b * d - e * f;
        return abs(q) < 1e-4;
      };

      rep(i, 0, N) rep(j, 0, i) rep(k, 0, j) {
        if (delaunaySnippet::cross(ps[i], ps[j], ps[k]) == 0) {
          goto fail;
        }
      }
      rep(i, 0, N) rep(j, 0, i) rep(k, 0, j) rep(l, 0, k) {
        if (coc(i, j, k, l) || coc(i, j, l, k) || coc(i, l, j, k) || coc(i, l, k, j)) {
          goto fail;
        }
      }

      auto fail = [&]() {
        cout << "Points:" << endl;
        for (auto &p : ps) {
          cout << p.first << ' ' << p.second << endl;
        }

        cout << "Triangles:" << endl;
        delaunaySnippet::delaunay(ps, [&](int i, int j, int k) {
          cout << i << ' ' << j << ' ' << k << endl;
        });

        abort();
      };

      double sumar = 0;
      vi used(N);
      delaunaySnippet::delaunay(ps, [&](int i, int j, int k) {
        used[i] = used[j] = used[k] = 1;
        double ar = delaunaySnippet::cross(ps[i], ps[j], ps[k]);
        if (ar < -1e-4)
          fail();
        sumar += ar;
        P2 c = circumcircleSnippet::ccCenter(P2{(double)ps[i].first, (double)ps[i].second},
                        P2{(double)ps[j].first, (double)ps[j].second},
                        P2{(double)ps[k].first, (double)ps[k].second});
        double ra = circumcircleSnippet::ccRadius(P2{(double)ps[i].first, (double)ps[i].second},
                             P2{(double)ps[j].first, (double)ps[j].second},
                             P2{(double)ps[k].first, (double)ps[k].second});
        rep(l, 0, N) {
          if (sqrt(circumcircleSnippet::norm(
                  circumcircleSnippet::subD(P2{(double)ps[l].first, (double)ps[l].second}, c))) < ra - 1e-5)
            fail();
        }
      });
      if (N >= 3)
        rep(i, 0, N) if (!used[i]) fail();

      vector<P> hull = convexHullSnippet::convexHull(ps);
      double ar2 = polygonAreaSnippet::polygonArea2(hull);
      if (abs(sumar - ar2) > 1e-4)
        fail();

      continue;
    }
  fail:;
  }
  cout << "Tests passed!" << endl;
}
