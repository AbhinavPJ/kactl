/**
 * Author: Simon Lindholm
 * Date: 2015-01-31
 * License: CC0
 * Source: me
 * Description: Orders angles represented by array<int, 3> values {x, y, turns}.
 * Useful for rotational sweeping. Sometimes also represents points or vectors.
 * Usage:
 *  vector<Angle> v = {w[0], angleT360(w[0])}; // sorted with angleLess
 *  int j = 0; for (int i = 0; i < (n); ++i) { while (angleLess(v[j], angleT180(v[i]))) ++j; }
 * Status: Used, works well
 */
#pragma once

using Angle = array<int, 3>;

inline int angleHalf(Angle a) {
  assert(a[0] || a[1]);
  return a[1] < 0 || (a[1] == 0 && a[0] < 0);
}
Angle angleT90(Angle a) { return {-a[1], a[0], a[2] + (angleHalf(a) && a[0] >= 0)}; }
Angle angleT180(Angle a) { return {-a[0], -a[1], a[2] + angleHalf(a)}; }
Angle angleT360(Angle a) { return {a[0], a[1], a[2] + 1}; }

bool angleLess(Angle a, Angle b) {
  return make_tuple(a[2], angleHalf(a), a[1] * (long long)b[0]) <
         make_tuple(b[2], angleHalf(b), a[0] * (long long)b[1]);
}

// Given two points, this returns the smallest angle covering the line segment.
pair<Angle, Angle> segmentAngles(Angle a, Angle b) {
  if (angleLess(b, a))
    swap(a, b);
  return angleLess(b, angleT180(a)) ? make_pair(a, b) : make_pair(b, angleT360(a));
}

Angle angleAdd(Angle a, Angle b) { // point a + vector b
  Angle r{a[0] + b[0], a[1] + b[1], a[2]};
  if (angleLess(angleT180(a), r))
    r[2]--;
  return angleLess(angleT180(a), a) ? angleT360(r) : r;
}

Angle angleDiff(Angle a, Angle b) { // angle b - angle a
  int turns = b[2] - a[2];
  a[2] = b[2];
  return {a[0] * b[0] + a[1] * b[1], a[0] * b[1] - a[1] * b[0],
          turns - angleLess(b, a)};
}
