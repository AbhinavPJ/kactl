/**
 * Author: Simon Lindholm
 * Date: 2015-02-11
 * License: CC0
 * Source: Wikipedia
 * Description: Fast integration using an adaptive Simpson's rule.
 * Usage:
	double sphereVolume = quad(-1, 1, [](double x) {
	return quad(-1, 1, [\&](double y) {
	return quad(-1, 1, [\&](double z) {
	return x*x + y*y + z*z < 1; });});});
 * Status: mostly untested
 */
#pragma once

template <class F> double simpsonEstimate(F &f, double a, double b) {
  return (f(a) + 4 * f((a + b) / 2) + f(b)) * (b - a) / 6;
}

template <class F> double rec(F &f, double a, double b, double eps, double estimate) {
  double c = (a + b) / 2;
  double leftEstimate = simpsonEstimate(f, a, c);
  double rightEstimate = simpsonEstimate(f, c, b);
  double refinedEstimate = leftEstimate + rightEstimate;
  if (abs(refinedEstimate - estimate) <= 15 * eps || b - a < 1e-10)
    return refinedEstimate + (refinedEstimate - estimate) / 15;
  return rec(f, a, c, eps / 2, leftEstimate) + rec(f, c, b, eps / 2, rightEstimate);
}

template <class F> double quad(double a, double b, F f, double eps = 1e-8) {
  return rec(f, a, b, eps, simpsonEstimate(f, a, b));
}
