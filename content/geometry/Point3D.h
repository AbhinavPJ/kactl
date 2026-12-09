/**
 * Author: Ulf Lundstrom
 * License: CC0
 * Source: tinyKACTL
 * Description: 3D point helpers using array<double, 3>.
 */
#pragma once

using Point3D = array<double, 3>;

inline Point3D sub3(Point3D a, Point3D b) {
  return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}
inline Point3D scale3(Point3D a, double k) { return {a[0] * k, a[1] * k, a[2] * k}; }
inline double dot3(Point3D a, Point3D b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
inline Point3D cross3(Point3D a, Point3D b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2],
          a[0] * b[1] - a[1] * b[0]};
}
