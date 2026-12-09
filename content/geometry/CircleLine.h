/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-29
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Finds the intersection between a circle and a line.
 * Returns a vector of either 0, 1, or 2 intersection points.
 * Uses pair<double, double> coordinates.
 * Status: unit tested
 */

#pragma once

using PointD = pair<double, double>;
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline PointD addD(PointD a, PointD b) { return {a.first + b.first, a.second + b.second}; }
inline PointD scaleD(PointD a, double k) { return {a.first * k, a.second * k}; }
inline double dot(PointD a, PointD b) { return a.first * b.first + a.second * b.second; }
inline double norm(PointD a) { return dot(a, a); }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }

vector<PointD> circleLine(PointD c, double r, PointD a, PointD b) {
	PointD ab = subD(b, a), p = addD(a, scaleD(ab, dot(subD(c, a), ab) / norm(ab)));
	double s = cross(a, b, c), h2 = r*r - s*s / norm(ab);
	if (h2 < 0) return {};
	if (h2 == 0) return {p};
	PointD h = scaleD(ab, sqrt(h2 / norm(ab)));
	return {subD(p, h), addD(p, h)};
}
