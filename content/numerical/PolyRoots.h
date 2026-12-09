/**
 * Author: Per Austrin
 * Date: 2004-02-08
 * License: CC0
 * Description: Finds the real roots to a polynomial.
 * Usage: polyRoots({{2,-3,1}},-1e9,1e9) // solve x^2-3x+2 = 0
 * Time: O(n^2 \log(1/\epsilon))
 */
#pragma once

double polyRootsEval(const vector<double> &a, double x) {
  double val = 0;
  for (int i = static_cast<int>(a.size()); i--;)
    (val *= x) += a[i];
  return val;
}

vector<double> polyRoots(vector<double> p, double xmin, double xmax) {
  if (static_cast<int>(p.size()) == 2) {
    return {-p[0] / p[1]};
  }
  vector<double> ret;
  vector<double> der(p.size() - 1);
  for (int i = 1; i < static_cast<int>(p.size()); ++i)
    der[i - 1] = i * p[i];
  auto dr = polyRoots(der, xmin, xmax);
  dr.push_back(xmin - 1);
  dr.push_back(xmax + 1);
  sort(begin(dr), end(dr));
  for (int i = 0; i < (static_cast<int>((dr).size()) - 1); ++i) {
    double l = dr[i], h = dr[i + 1];
    bool sign = polyRootsEval(p, l) > 0;
    if (sign ^ (polyRootsEval(p, h) > 0)) {
      for (int it = 0; it < (60); ++it) { // while (h - l > 1e-8)
        double m = (l + h) / 2, f = polyRootsEval(p, m);
        if ((f <= 0) ^ sign)
          l = m;
        else
          h = m;
      }
      ret.push_back((l + h) / 2);
    }
  }
  return ret;
}
