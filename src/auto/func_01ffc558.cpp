/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 func_020f5eb8(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(s32 b) const {
        return v <= b;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

static inline Fx32 Min(Fx32 a, Fx32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }
    const Fx32 &operator[](s32 i) const {
        return (&x)[i];
    }
    bool IsZero() const {
        return x == Fx32(0) && y == Fx32(0) && z == Fx32(0);
    }
};

struct Plane {
    Vec3 n;
    Fx32 d;
};

struct Box {
    Fx32 e[3][2];
    /* Corner of the box furthest along n */
    Vec3 Corner(const Vec3 &n) const {
        return Vec3(e[0][n.x >= Fx32(0)], e[1][n.y >= Fx32(0)], e[2][n.z >= Fx32(0)]);
    }
};

struct Node {
    s32 front;
    s32 back;
    u32 sign : 1;
    u32 axis : 2;
    Plane pl;
};

struct Leaf {
    s32 n;
    s32 ref[1];
};

struct Hit {
    Node *tri;
    s32 ofs;
    Fx32 t;
    Hit &operator=(const Hit &b) {
        tri = b.tri;
        ofs = b.ofs;
        t   = b.t;
        return *this;
    }
};

struct Data {
    u8 pad[0x10];
    s32 root;
};

struct Mesh {
    s32 f0;
    Data *data;
    Vec3 pos;
};

struct Ent {
    s32 state;
    s32 node;
    s32 plane;
    Fx32 tmin;
    Fx32 tmax;
    Hit hit[2];
    Fx32 dn;
    Fx32 dmin;
    Fx32 dmax;
    s32 f38;
};

extern "C" {
extern s32 data_027e14a4;
extern s32 data_027e14a8;
extern Ent data_027e14ac[];

void func_020d9a4c(const Box *b, const Vec3 &v, Box *out);
Fx32 func_01ffc4fc(const Vec3 &a, const Vec3 &b);

/* Sweeps a box along dir through the BSP tree of a collision mesh, with an explicit stack instead of recursion.
   Each entry visits the front child, then the back child, and then passes the nearest hit to its parent. */
void func_01ffc558(Mesh *mesh, const Box *b, const Vec3 &dir, Hit *res) {
    if (dir.IsZero()) {
        res->t.v = data_027e14a8;
        return;
    }
    u8 *data = (u8 *) mesh->data;
    Ent *s   = data_027e14ac;
    Node *n;
    Fx32 df;
    Fx32 db;
    Box box;
    func_020d9a4c(b, -mesh->pos, &box);
    s->state      = 0;
    s->hit[0].t.v = data_027e14a8;
    s->hit[1].t.v = data_027e14a8;
    s->node       = mesh->data->root;
    s->plane      = 0;
    s->tmin       = Fx32(0);
    s->tmax       = Fx32(0x1000);
    for (;;) {
        switch (s->state) {
            case 0:
                if (s->node < 0) {
                    u32 ofs     = -s->node;
                    Leaf *leaf  = (Leaf *) (data + ofs);
                    Node *found = 0;
                    for (Ent *p = s; p >= data_027e14ac; p--) {
                        if (p->plane == 0) {
                            break;
                        }
                        for (s32 i = 0; i < leaf->n; i++) {
                            if (p->plane == leaf->ref[i]) {
                                found = (Node *) (data + p->plane);
                                break;
                            }
                        }
                        if (found != 0) {
                            break;
                        }
                        while (p[-1].plane == p->plane) {
                            p--;
                        }
                    }
                    if (found == 0) {
                        s[-1].hit[0].t.v = data_027e14a8;
                    } else {
                        s[-1].hit[0].tri = found;
                        s[-1].hit[0].ofs = s->node;
                        s[-1].hit[0].t   = s->tmin;
                    }
                    s--;
                } else {
                    s->state  = 1;
                    n         = (Node *) (data + s->node);
                    Plane *pl = &n->pl;
                    df        = pl->d;
                    u32 axis  = n->axis;
                    if (axis < 3) {
                        u32 sign = n->sign;
                        Fx32 a   = dir[axis];
                        Fx32 c   = box.e[axis][!sign];
                        if (sign) {
                            s->dn = a;
                            df += c;
                        } else {
                            s->dn = -a;
                            df -= c;
                        }
                    } else {
                        s->dn = func_01ffc4fc(dir, pl->n);
                        df += func_01ffc4fc(box.Corner(-pl->n), pl->n);
                    }
                    if (s->dn == Fx32(0)) {
                        if (df <= data_027e14a4) {
                            s++;
                            s->state      = 0;
                            s->hit[0].t.v = data_027e14a8;
                            s->hit[1].t.v = data_027e14a8;
                            s->node       = n->front;
                            s->tmin       = s[-1].tmin;
                            s->tmax       = s[-1].tmax;
                            if (df >= Fx32(-data_027e14a4)) {
                                s->plane = s[-1].node;
                            } else {
                                s->plane = s[-1].plane;
                            }
                        }
                    } else {
                        s->dmin = s->dn * s->tmin;
                        s->dmax = s->dn * s->tmax;
                        if (s->dn > Fx32(0)) {
                            if (s->dmin + df <= data_027e14a4) {
                                s++;
                                s->state      = 0;
                                s->hit[0].t.v = data_027e14a8;
                                s->hit[1].t.v = data_027e14a8;
                                s->node       = n->front;
                                s->plane      = s[-1].plane;
                                s->tmin       = s[-1].tmin;
                                if (-df < s[-1].dmax) {
                                    s->tmax = -df / s[-1].dn;
                                } else {
                                    s->tmax = s[-1].tmax;
                                }
                            }
                        } else {
                            if (s->dmax + df <= data_027e14a4) {
                                s++;
                                s->state      = 0;
                                s->hit[0].t.v = data_027e14a8;
                                s->hit[1].t.v = data_027e14a8;
                                s->node       = n->front;
                                s->tmax       = s[-1].tmax;
                                if (-df < s[-1].dmin) {
                                    s->plane = s[-1].node;
                                    s->tmin  = Min(Fx32(0x1000), -df / s[-1].dn);
                                } else {
                                    s->plane = s[-1].plane;
                                    s->tmin  = s[-1].tmin;
                                }
                            }
                        }
                    }
                }
                break;
            case 1: {
                s->state = 2;
                n        = (Node *) (data + s->node);
                if (n->back != 0) {
                    Plane *pl = &n->pl;
                    db        = pl->d;
                    u32 axis  = n->axis;
                    if (axis < 3) {
                        u32 sign = n->sign;
                        Fx32 c   = box.e[axis][sign];
                        if (sign) {
                            db += c;
                        } else {
                            db -= c;
                        }
                    } else {
                        db += func_01ffc4fc(box.Corner(pl->n), pl->n);
                    }
                    if (s->dn == Fx32(0)) {
                        if (db >= Fx32(-data_027e14a4)) {
                            s++;
                            s->state      = 0;
                            s->hit[0].t.v = data_027e14a8;
                            s->hit[1].t.v = data_027e14a8;
                            s->node       = n->back;
                            s->plane      = s[-1].plane;
                            s->tmin       = s[-1].tmin;
                            s->tmax       = s[-1].tmax;
                        }
                    } else if (s->dn > Fx32(0)) {
                        if (s->dmax + db >= Fx32(-data_027e14a4)) {
                            s++;
                            s->state      = 0;
                            s->hit[0].t.v = data_027e14a8;
                            s->hit[1].t.v = data_027e14a8;
                            s->node       = n->back;
                            s->tmax       = s[-1].tmax;
                            if (-db > s[-1].dmin) {
                                s->plane = s[-1].node;
                                s->tmin  = Min(Fx32(0x1000), -db / s[-1].dn);
                            } else {
                                s->plane = s[-1].plane;
                                s->tmin  = s[-1].tmin;
                            }
                        }
                    } else {
                        if (s->dmin + db >= Fx32(-data_027e14a4)) {
                            s++;
                            s->state      = 0;
                            s->hit[0].t.v = data_027e14a8;
                            s->hit[1].t.v = data_027e14a8;
                            s->node       = n->back;
                            s->plane      = s[-1].plane;
                            s->tmin       = s[-1].tmin;
                            if (-db > s[-1].dmax) {
                                s->tmax = -db / s[-1].dn;
                            } else {
                                s->tmax = s[-1].tmax;
                            }
                        }
                    }
                }
                break;
            }
            case 2: {
                Hit *h = (s->hit[1].t < s->hit[0].t) ? &s->hit[1] : &s->hit[0];
                if (s == data_027e14ac) {
                    *res = *h;
                    return;
                }
                Hit *out = (s->node == ((Node *) (data + s[-1].node))->front) ? &s[-1].hit[0] : &s[-1].hit[1];
                *out     = *h;
                s--;
                break;
            }
        }
    }
}
}
