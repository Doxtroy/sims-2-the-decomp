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
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        *this = b;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct World;

extern "C" {
void *func_020468a0(s32, s32, s32);
void func_02046858(void *);
void func_02046398(void *, s32, s32);
Fx32 func_01ffc22c(const Vec3 &);
Fx32 func_020871cc(World *, const Vec3 *, const Vec3 *);
extern World *data_0213e0a8;
}

struct Node {
    Vec3 pos;
    Fx32 r;
    Node *nb[6];
    Fx32 cost[6];
    u16 id;
    u16 link[4];
    u8 idx;

    Node(const Vec3 &p, Fx32 rad) :
        pos(p),
        r(rad) {
        id = 0;
        func_02046398(link, 0, 8);
        func_02046398(nb, 0, 0x18);
    }
    ~Node() {}
    static void *operator new(unsigned long n, s32 a, s32 b) {
        return func_020468a0(n, a, b);
    }
    static void operator delete(void *p) {
        func_02046858(p);
    }
};

struct Graph {
    Node *n[32];
    u8 count;
};

struct Slots {
    s8 v[2][4];
};

extern "C" {
extern const Slots data_02131530;
s8 *func_0205368c(Graph *g, s32 dst, s32 src);

/* Path between two free points: links both points to their (up to 4) nearest visible nodes as temporary nodes, runs the
   search and removes them again. Returns 0 when the points see each other or one of them has no visible node. */
s8 *func_020538f4(Graph *g, const Vec3 *to, const Vec3 *from) {
    if (func_020871cc(data_0213e0a8, from, to) == Fx32(0x2000)) {
        return 0;
    }
    Fx32 d = func_01ffc22c(*from - *to);
    Vec3 ps[2];
    ps[0]         = *from;
    ps[1]         = *to;
    Slots idx     = data_02131530;
    Fx32 dd[2][4] = {d, d, d, d, d, d, d, d};
    for (s32 i = 0; i < g->count; i++) {
        for (s32 j = 0; j < 2; j++) {
            const Vec3 &p = ps[j];
            Vec3 diff     = g->n[i]->pos - p;
            Fx32 dist     = func_01ffc22c(diff);
            s32 best      = -1;
            for (s32 k = 0; k < 4; k++) {
                if (idx.v[j][k] == -1) {
                    best = k;
                    break;
                }
                if (dist < dd[j][k] && (best == -1 || dd[j][best] < dd[j][k])) {
                    best = k;
                }
            }
            if (best != -1) {
                if (func_020871cc(data_0213e0a8, &p, &g->n[i]->pos) == Fx32(0x2000)) {
                    idx.v[j][best] = i;
                    dd[j][best]    = dist;
                }
            }
        }
    }
    if (idx.v[0][0] != -1 && idx.v[1][0] != -1) {
        u8 src = g->count;
        g->count++;
        u8 dst = g->count;
        g->count++;
        g->n[src] = new(3, 4) Node(*from, Fx32(0x1000));
        g->n[dst] = new(3, 4) Node(*to, Fx32(0x1000));
        for (s32 i = 0; i < 4; i++) {
            if (idx.v[0][i] != -1) {
                g->n[src]->nb[i]           = g->n[idx.v[0][i]];
                g->n[src]->cost[i]         = dd[0][i];
                g->n[src]->idx             = src;
                g->n[idx.v[0][i]]->nb[4]   = g->n[src];
                g->n[idx.v[0][i]]->cost[4] = dd[0][i];
            }
            if (idx.v[1][i] != -1) {
                g->n[dst]->nb[i]           = g->n[idx.v[1][i]];
                g->n[dst]->cost[i]         = dd[1][i];
                g->n[dst]->idx             = dst;
                g->n[idx.v[1][i]]->nb[5]   = g->n[dst];
                g->n[idx.v[1][i]]->cost[5] = dd[1][i];
            }
        }
        s8 *path = func_0205368c(g, dst, src);
        if (g->n[src] != 0) {
            delete g->n[src];
        }
        g->n[src] = 0;
        if (g->n[dst] != 0) {
            delete g->n[dst];
        }
        g->n[dst] = 0;
        g->count -= 2;
        for (s32 i = 0; i < 4; i++) {
            if (idx.v[0][i] != -1) {
                g->n[idx.v[0][i]]->nb[4] = 0;
                g->n[idx.v[0][i]]->nb[5] = 0;
            }
            if (idx.v[1][i] != -1) {
                g->n[idx.v[1][i]]->nb[4] = 0;
                g->n[idx.v[1][i]]->nb[5] = 0;
            }
        }
        return path;
    }
    return 0;
}
}
