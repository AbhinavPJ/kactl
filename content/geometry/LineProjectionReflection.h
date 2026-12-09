/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-10-29
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Projects point p onto line ab. Set refl=true to get reflection
 * of point p across line ab instead. Uses pair<double, double> coordinates.
 * Status: stress-tested
 */
#pragma once

using PointD = pair<double, double>;
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline PointD scaleD(PointD a, double k) { return {a.first * k, a.second * k}; }
inline PointD perpD(PointD a) { return {-a.second, a.first}; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline double norm(PointD a) { return a.first * a.first + a.second * a.second; }

PointD lineProj(PointD a, PointD b, PointD p, bool refl=false) {
	PointD v = subD(b, a);
	return subD(p, scaleD(perpD(v), (1 + refl) * cross(v, subD(p, a)) / norm(v)));
}
