/**
 * Author: Mattias de Zalenski
 * Date: 2002-11-04
 * Description: Magic formula for the volume of a polyhedron. Faces should point outwards.
 * Usage: signedPolyVolume(vertices, faces); // faces is vector<array<int, 3>>
 * Status: tested
 */
#pragma once

using Point3D = array<double, 3>;
inline double dot3(Point3D a, Point3D b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }
inline Point3D cross3(Point3D a, Point3D b) {
  return {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
}

double signedPolyVolume(const vector<Point3D> &p, const vector<array<int, 3>> &trilist) {
  double v = 0;
  for (auto i : trilist)
    v += dot3(cross3(p[i[0]], p[i[1]]), p[i[2]]);
  return v / 6;
}
