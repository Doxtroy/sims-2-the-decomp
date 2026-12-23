/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Node {
    Vec3 pos;
    u8 pad0c[4];
    Node *nb[4];
    u8 pad20[8];
    Fx32 dist[4];
    u8 pad38[8];
    u16 id;
    u16 link[4];
};

struct Graph {
    Node *n[32];
    u8 count;
};

extern "C" {
Fx32 func_01ffc22c(const Vec3 &);

void func_02053f24(Graph *g) {
    for (int i = 0; i < g->count; i++) {
        for (int j = 0; j < 4; j++) {
            u16 id         = g->n[i]->link[j];
            g->n[i]->nb[j] = 0;
            if (id != 0) {
                for (int k = 0; k < g->count; k++) {
                    if (id == g->n[k]->id) {
                        g->n[i]->nb[j]   = g->n[k];
                        g->n[i]->dist[j] = func_01ffc22c(g->n[i]->pos - g->n[i]->nb[j]->pos);
                        break;
                    }
                }
            }
        }
    }
}
}
