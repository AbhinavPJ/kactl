/**
 * Author: Ulf Lundstrom
 * License: CC0
 * Source: My head with inspiration from tinyKACTL
 * Description: 2D point helpers using pair<long long, long long> for integer coordinates
 * and pair<double, double> for floating point.
 */
#pragma once

using PointLL = pair<long long, long long>;
using PointD = pair<double, double>;

inline int sgn(int x) { return (x > 0) - (x < 0); }
inline int sgn(long long x) { return (x > 0) - (x < 0); }
inline int sgn(double x) { return (x > 0) - (x < 0); }

inline PointLL addLL(PointLL a, PointLL b) { return {a.first + b.first, a.second + b.second}; }
inline PointLL subLL(PointLL a, PointLL b) { return {a.first - b.first, a.second - b.second}; }
inline PointLL perpLL(PointLL a) { return {-a.second, a.first}; }
inline PointD addD(PointD a, PointD b) { return {a.first + b.first, a.second + b.second}; }
inline PointD subD(PointD a, PointD b) { return {a.first - b.first, a.second - b.second}; }
inline PointD scaleD(PointD a, double k) { return {a.first * k, a.second * k}; }
inline PointD divD(PointD a, double k) { return {a.first / k, a.second / k}; }
inline PointD perpD(PointD a) { return {-a.second, a.first}; }
inline long long dot(PointLL a, PointLL b) { return a.first * b.first + a.second * b.second; }
inline double dot(PointD a, PointD b) { return a.first * b.first + a.second * b.second; }
inline long long cross(PointLL a, PointLL b) { return a.first * b.second - a.second * b.first; }
inline double cross(PointD a, PointD b) { return a.first * b.second - a.second * b.first; }
inline long long norm(PointLL a) { return dot(a, a); }
inline double norm(PointD a) { return dot(a, a); }
inline long long cross(PointLL a, PointLL b, PointLL c) {
  return cross(subLL(b, a), subLL(c, a));
}
inline double cross(PointD a, PointD b, PointD c) { return cross(subD(b, a), subD(c, a)); }
