/**
 * Author: Philippe Legault
 * Date: 2016
 * License: MIT
 * Source: https://github.com/Bathlamos/delaunay-triangulation/
 * Description: Fast Delaunay triangulation.
 * Each circumcircle contains none of the input points.
 * There must be no duplicate points.
 * If all points are on a line, no triangles will be returned.
 * Should work for doubles as well, though there may be precision issues in 'circ'.
 * Returns triangles in order \{t[0][0], t[0][1], t[0][2], t[1][0], \dots\}, all counter-clockwise.
 * Time: O(n \log n)
 * Status: stress-tested
 */
#pragma once

using P = pair<long long, long long>;
inline P subLL(P a, P b) { return {a.first - b.first, a.second - b.second}; }
inline long long norm(P a) { return a.first * a.first + a.second * a.second; }
inline long long cross(P a, P b) { return a.first * b.second - a.second * b.first; }
inline long long cross(P a, P b, P c) { return cross(subLL(b, a), subLL(c, a)); }
typedef struct Quad *Q;
// (can be long long if coords are < 2e4)
P arb{LLONG_MAX, LLONG_MAX}; // not equal to any other point

struct Quad {
  Q rot, o;
  P p = arb;
  bool mark;
  P &F() {
    return r()->p;
  }
  Q &r() {
    return rot->rot;
  }
  Q prev() {
    return rot->o->rot;
  }
  Q next() {
    return r()->prev();
  }
} *H;

bool circ(P p, P a, P b, P c) { // is p in the circumcircle?
  __int128_t p2 = norm(p), A = norm(a) - p2, B = norm(b) - p2, C = norm(c) - p2;
  return cross(p, a, b) * C + cross(p, b, c) * A + cross(c, a, p) * B > 0;
}
Q makeEdge(P orig, P dest) {
  Q r = H ? H : new Quad{new Quad{new Quad{new Quad{0}}}};
  H = r->o;
  r->r()->r() = r;
  for (int i = 0; i < (4); ++i)
    r = r->rot, r->p = arb, r->o = i & 1 ? r : r->r();
  r->p = orig;
  r->F() = dest;
  return r;
}
void splice(Q a, Q b) {
  swap(a->o->rot->o, b->o->rot->o);
  swap(a->o, b->o);
}
Q connect(Q a, Q b) {
  Q q = makeEdge(a->F(), b->p);
  splice(q, a->next());
  splice(q->r(), b);
  return q;
}

pair<Q, Q> rec(const vector<P> &s) {
  if (static_cast<int>((s).size()) <= 3) {
    Q a = makeEdge(s[0], s[1]), b = makeEdge(s[1], s.back());
    if (static_cast<int>((s).size()) == 2)
      return {a, a->r()};
    splice(a->r(), b);
    auto side = cross(s[0], s[1], s[2]);
    Q c = side ? connect(b, a) : 0;
    return {side < 0 ? c->r() : a, side < 0 ? c : b->r()};
  }

  Q A, B, ra, rb;
  int half = static_cast<int>((s).size()) / 2;
  tie(ra, A) = rec({begin(s), end(s) - half});
  tie(B, rb) = rec({static_cast<int>((s).size()) - half + begin(s), end(s)});
  while ((cross(B->p, A->F(), A->p) < 0 && (A = A->next())) ||
         (cross(A->p, B->F(), B->p) > 0 && (B = B->r()->o)))
    ;
  Q base = connect(B->r(), A);
  if (A->p == ra->p)
    ra = base->r();
  if (B->p == rb->p)
    rb = base;

  auto valid = [&](Q edge) { return cross(edge->F(), base->F(), base->p) > 0; };
  auto deleteInvalidEdges = [&](Q start, auto direction) {
    Q edge = direction(start);
    if (valid(edge)) {
      while (circ(direction(edge)->F(), base->F(), base->p, edge->F())) {
        Q next = direction(edge);
        splice(edge, edge->prev());
        splice(edge->r(), edge->r()->prev());
        edge->o = H;
        H = edge;
        edge = next;
      }
    }
    return edge;
  };
  for (;;) {
    Q LC = deleteInvalidEdges(base->r(), [](Q edge) { return edge->o; });
    Q RC = deleteInvalidEdges(base, [](Q edge) { return edge->prev(); });
    if (!valid(LC) && !valid(RC))
      break;
    if (!valid(LC) || (valid(RC) && circ(RC->F(), RC->p, LC->F(), LC->p)))
      base = connect(RC, base->r());
    else
      base = connect(base->r(), LC->r());
  }
  return {ra, rb};
}

vector<P> triangulate(vector<P> pts) {
  sort(begin(pts), end(pts));
  assert(unique(begin(pts), end(pts)) == pts.end());
  if (static_cast<int>((pts).size()) < 2)
    return {};
  Q e = rec(pts).first;
  vector<Q> q = {e};
  int qi = 0;
  while (cross(e->o->F(), e->F(), e->p) < 0)
    e = e->o;
  auto addFaces = [&]() {
    Q current = e;
    do {
      current->mark = 1;
      pts.push_back(current->p);
      q.push_back(current->r());
      current = current->next();
    } while (current != e);
  };
  addFaces();
  pts.clear();
  while (qi < static_cast<int>((q).size())) {
    if (!(e = q[qi++])->mark)
      addFaces();
  }
  return pts;
}
