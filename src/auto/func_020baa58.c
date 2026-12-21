/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

typedef struct {
    s32 m[4][4];
} Mtx44;

typedef struct Cam {
    Vec pos;
    Vec rot;
    Vec scale;
    Mtx44 mtx;
    u8 dirty;
} Cam;

typedef struct {
    s16 x, y, z;
    u8 pad[6];
} PathPt;

typedef struct Ctl {
    Vec pos;
    Vec rot;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x88 - 0x65];
    u8 f88[0x238 - 0x88];
    Cam *cam;
    Vec *target;
    Vec ofs;
    u8 pad24c[0x264 - 0x24c];
    s32 state;
    u8 pad268[0x288 - 0x268];
    Vec look;
    u8 pad294[0x2a4 - 0x294];
    s32 speed;
    u8 pad2a8[0x2b4 - 0x2a8];
    PathPt *path;
    u8 b2b8;
    u8 b2b9;
    u8 loop;
    u8 b2bb;
    u8 b2bc;
    u8 count;
    u8 idx;
} Ctl;

extern s32 data_027e1124;
extern u8 *data_0213f98c;
void func_020ba1f0(Ctl *);
void func_020ba598(Ctl *);
void func_020b9edc(Ctl *);
s64 func_0210f908(s64, s64);
void func_020f57b4(Mtx44 *);
void func_020f5b94(Mtx44 *, Mtx44 *, s32, s32, s32);
void func_01ffba84(Mtx44 *, Vec *);
void func_01ffb98c(void *, Mtx44 *, void *);
void func_01ffc270(void *, void *);
void func_01ffc328(void *);
void func_020bb920(Ctl *, Vec *);
void func_020b9cf4(Ctl *);
void func_020bb704(Ctl *);
void func_020bb378(u8 *, u8 *);

static inline s32 Add(s32 a, s32 b) {
    return a + b;
}

static inline void CamUpdate(Cam *c) {
    if (c->dirty == 1) {
        Vec *s;
        c->dirty = 0;
        func_020f57b4(&c->mtx);
        s = &c->scale;
        func_020f5b94(&c->mtx, &c->mtx, s->x, s->y, s->z);
        func_01ffba84(&c->mtx, &c->rot);
        c->mtx.m[3][0] = c->pos.x;
        c->mtx.m[3][1] = c->pos.y;
        c->mtx.m[3][2] = c->pos.z;
    }
}

void func_020baa58(Ctl *o) {
    u8 F[0x200];
    s32 flag;
    s32 v;
    s32 a;
    s32 r;
    s32 k;
    s32 b;
    s32 c;
    s32 t;
    s32 x;
    s32 y;
    s32 z;
    s32 s;
    u32 idx;
    Cam *cam;
    Vec *p;
    PathPt *pt;

    flag = 1;
    switch (o->state) {
        case 1:
            flag = 0;
            break;
        case 3:
            func_020ba1f0(o);
            flag = 0;
            break;
        case 4:
            flag = 0;
            break;
        case 5:
            if (o->cam != 0) {
                flag                 = 0;
                *(s32 *) (F + 0x184) = 0;
                *(s32 *) (F + 0x188) = 0;
                *(s32 *) (F + 0x18c) = 0;
                *(s32 *) (F + 0x184) = data_027e1124;
                v                    = 0x28000;
                *(s32 *) (F + 0x4)   = v;
                *(s32 *) (F + 0x38)  = v;
                *(s32 *) (F + 0x188) = v;
                v                    = -0x19000;
                *(s32 *) (F + 0x8)   = v;
                *(s32 *) (F + 0x3c)  = v;
                *(s32 *) (F + 0x18c) = v;
                cam                  = o->cam;
                p                    = &cam->rot;
                v                    = p->x;
                *(s32 *) (F + 0x60)  = v;
                *(s32 *) (F + 0x190) = v;
                v                    = p->y;
                *(s32 *) (F + 0x64)  = v;
                *(s32 *) (F + 0x194) = v;
                v                    = p->z;
                *(s32 *) (F + 0x68)  = v;
                *(s32 *) (F + 0x198) = v;
                a                    = -0x2d000;
                *(s32 *) (F + 0x10)  = a;
                *(s32 *) (F + 0x6c)  = a;
                k                    = 0x3243;
                r                    = func_0210f908((s64) a * 0x3243, 0xb4000);
                *(s32 *) (F + 0xc)   = r;
                *(s32 *) (F + 0x40)  = r;
                *(s32 *) (F + 0x190) = r;
                a                    = 0xb4000;
                *(s32 *) (F + 0x18)  = a;
                *(s32 *) (F + 0x70)  = a;
                k                    = 0x3243;
                r                    = func_0210f908((s64) a * 0x3243, 0xb4000);
                *(s32 *) (F + 0x14)  = r;
                *(s32 *) (F + 0x44)  = r;
                y                    = *(s32 *) (F + 0x194) + r;
                *(s32 *) (F + 0x194) = y;
                c                    = 0;
                b                    = c;
                v                    = o->rot.x;
                *(s32 *) (F + 0x148) = v;
                if (*(s32 *) (F + 0x190) == v) {
                    v                    = o->rot.y;
                    *(s32 *) (F + 0x14c) = v;
                    if (y == v) {
                        b = 1;
                    }
                }
                if (b != 0) {
                    v                    = o->rot.z;
                    *(s32 *) (F + 0x150) = v;
                    if (*(s32 *) (F + 0x198) == v) {
                        c = 1;
                    }
                }
                if (c == 0) {
                    v                    = *(s32 *) (F + 0x190);
                    *(s32 *) (F + 0x154) = v;
                    o->rot.x             = v;
                    v                    = *(s32 *) (F + 0x194);
                    *(s32 *) (F + 0x158) = v;
                    o->rot.y             = v;
                    v                    = *(s32 *) (F + 0x198);
                    *(s32 *) (F + 0x15c) = v;
                    o->rot.z             = v;
                    o->dirty             = 1;
                }
                cam = o->cam;
                CamUpdate(cam);
                func_01ffb98c((F + 0x1d8), &cam->mtx, (F + 0x184));
                v                   = o->pos.x;
                a                   = *(s32 *) (F + 0x1d8);
                *(s32 *) (F + 0xc4) = v;
                x                   = *(u32 *) (F + 0x1d8);
                if (a != v) {
                    goto T5;
                }
                v                   = o->pos.y;
                *(s32 *) (F + 0xc8) = v;
                if (*(s32 *) (F + 0x1dc) != v) {
                    goto T5;
                }
                v                   = o->pos.z;
                *(s32 *) (F + 0xcc) = v;
                if (*(s32 *) (F + 0x1e0) == v) {
                    goto F5;
                }
            T5:
                t = 1;
                goto J5;
            F5:
                t = 0;
            J5:
                if (t != 0) {
                    o->pos.x            = x;
                    v                   = *(s32 *) (F + 0x1dc);
                    *(s32 *) (F + 0xd0) = v;
                    o->pos.y            = v;
                    v                   = *(s32 *) (F + 0x1e0);
                    *(s32 *) (F + 0xd4) = v;
                    o->pos.z            = v;
                    o->dirty            = 1;
                }
            }
            break;
        case 8:
            if (o->cam != 0) {
                flag                 = 0;
                *(s32 *) (F + 0x19c) = 0;
                *(s32 *) (F + 0x1a0) = 0;
                *(s32 *) (F + 0x1a4) = 0;
                v                    = -0x14cc;
                *(s32 *) (F + 0x1c)  = v;
                *(s32 *) (F + 0x48)  = v;
                *(s32 *) (F + 0x19c) = v;
                v                    = 0xb400;
                *(s32 *) (F + 0x20)  = v;
                *(s32 *) (F + 0x4c)  = v;
                *(s32 *) (F + 0x1a0) = v;
                v                    = -0x3800;
                *(s32 *) (F + 0x24)  = v;
                *(s32 *) (F + 0x50)  = v;
                *(s32 *) (F + 0x1a4) = v;
                cam                  = o->cam;
                CamUpdate(cam);
                func_01ffb98c((F + 0x1a8), &cam->mtx, (F + 0x19c));
                cam                  = o->cam;
                p                    = &cam->rot;
                v                    = p->x;
                *(s32 *) (F + 0x74)  = v;
                *(s32 *) (F + 0x1b4) = v;
                v                    = p->y;
                *(s32 *) (F + 0x78)  = v;
                *(s32 *) (F + 0x1b8) = v;
                v                    = p->z;
                *(s32 *) (F + 0x7c)  = v;
                *(s32 *) (F + 0x1bc) = v;
                a                    = 0;
                *(s32 *) (F + 0x2c)  = a;
                *(s32 *) (F + 0x80)  = a;
                k                    = 0x3243;
                r                    = func_0210f908((s64) a * 0x3243, 0xb4000);
                *(s32 *) (F + 0x28)  = r;
                *(s32 *) (F + 0x54)  = r;
                *(s32 *) (F + 0x1b4) = r;
                a                    = 0xb4000;
                *(s32 *) (F + 0x34)  = a;
                *(s32 *) (F + 0x84)  = a;
                k                    = 0x3243;
                r                    = func_0210f908((s64) a * 0x3243, 0xb4000);
                *(s32 *) (F + 0x30)  = r;
                *(s32 *) (F + 0x58)  = r;
                y                    = *(s32 *) (F + 0x1b8) + r;
                *(s32 *) (F + 0x1b8) = y;
                c                    = 0;
                b                    = c;
                v                    = o->rot.x;
                *(s32 *) (F + 0x160) = v;
                if (*(s32 *) (F + 0x1b4) == v) {
                    v                    = o->rot.y;
                    *(s32 *) (F + 0x164) = v;
                    if (y == v) {
                        b = 1;
                    }
                }
                if (b != 0) {
                    v                    = o->rot.z;
                    *(s32 *) (F + 0x168) = v;
                    if (*(s32 *) (F + 0x1bc) == v) {
                        c = 1;
                    }
                }
                if (c == 0) {
                    v                    = *(s32 *) (F + 0x1b4);
                    *(s32 *) (F + 0x16c) = v;
                    o->rot.x             = v;
                    v                    = *(s32 *) (F + 0x1b8);
                    *(s32 *) (F + 0x170) = v;
                    o->rot.y             = v;
                    v                    = *(s32 *) (F + 0x1bc);
                    *(s32 *) (F + 0x174) = v;
                    o->rot.z             = v;
                    o->dirty             = 1;
                }
                v                   = o->pos.x;
                *(s32 *) (F + 0xd8) = v;
                if (*(s32 *) (F + 0x1a8) != v) {
                    goto T8;
                }
                v                   = o->pos.y;
                *(s32 *) (F + 0xdc) = v;
                if (*(s32 *) (F + 0x1ac) != v) {
                    goto T8;
                }
                v                   = o->pos.z;
                *(s32 *) (F + 0xe0) = v;
                if (*(s32 *) (F + 0x1b0) == v) {
                    goto F8;
                }
            T8:
                t = 1;
                goto J8;
            F8:
                t = 0;
            J8:
                if (t != 0) {
                    v                   = *(s32 *) (F + 0x1a8);
                    *(s32 *) (F + 0xe4) = v;
                    o->pos.x            = v;
                    v                   = *(s32 *) (F + 0x1ac);
                    *(s32 *) (F + 0xe8) = v;
                    o->pos.y            = v;
                    v                   = *(s32 *) (F + 0x1b0);
                    *(s32 *) (F + 0xec) = v;
                    o->pos.z            = v;
                    o->dirty            = 1;
                }
            }
            break;
        case 9:
            func_020ba598(o);
            flag = 0;
            break;
        case 6:
            func_020b9edc(o);
            flag = 0;
            break;
        case 7:
            idx = o->idx;
            if (idx < o->count) {
                u32 off;
                PathPt *qp;
                s32 qx;
                s32 qy;
                s32 qz;
                off                  = idx * 12;
                qp                   = (PathPt *) ((u8 *) o->path + off);
                qx                   = qp->x << 12;
                *(s32 *) (F + 0x1c0) = qx;
                qy                   = qp->y << 12;
                *(s32 *) (F + 0x1c4) = qy;
                qz                   = qp->z << 12;
                *(s32 *) (F + 0x1c8) = qz;
                c                    = o->pos.z;
                *(s32 *) (F + 0xf0)  = c;
                b                    = o->pos.y;
                *(s32 *) (F + 0xf4)  = b;
                a                    = o->pos.x;
                *(s32 *) (F + 0xf8)  = a;
                *(s32 *) (F + 0x1cc) = qx - a;
                *(s32 *) (F + 0x1d0) = qy - b;
                *(s32 *) (F + 0x1d4) = qz - c;
                func_01ffc270((F + 0x0), (F + 0x1cc));
                v                   = o->speed;
                *(s32 *) (F + 0x5c) = v;
                if (*(s32 *) (F + 0x0) <= v) {
                    v                   = o->pos.x;
                    *(s32 *) (F + 0xfc) = v;
                    if (*(s32 *) (F + 0x1c0) != v) {
                        goto T7a;
                    }
                    v                    = o->pos.y;
                    *(s32 *) (F + 0x100) = v;
                    if (qy != v) {
                        goto T7a;
                    }
                    v                    = o->pos.z;
                    *(s32 *) (F + 0x104) = v;
                    if (qz == v) {
                        goto F7a;
                    }
                T7a:
                    t = 1;
                    goto J7a;
                F7a:
                    t = 0;
                J7a:
                    if (t != 0) {
                        v                    = *(s32 *) (F + 0x1c0);
                        *(s32 *) (F + 0x108) = v;
                        o->pos.x             = v;
                        v                    = *(s32 *) (F + 0x1c4);
                        *(s32 *) (F + 0x10c) = v;
                        o->pos.y             = v;
                        v                    = *(s32 *) (F + 0x1c8);
                        *(s32 *) (F + 0x110) = v;
                        o->pos.z             = v;
                        o->dirty             = 1;
                    }
                    o->idx++;
                } else {
                    func_01ffc328((F + 0x1cc));
                    s                    = o->speed;
                    *(s32 *) (F + 0x88)  = s;
                    x                    = (s32) (((s64) * (s32 *) (F + 0x1cc) * s + 0x800) >> 12);
                    *(s32 *) (F + 0x8c)  = x;
                    *(s32 *) (F + 0x114) = x;
                    *(s32 *) (F + 0x1cc) = x;
                    s                    = o->speed;
                    *(s32 *) (F + 0x90)  = s;
                    y                    = (s32) (((s64) * (s32 *) (F + 0x1d0) * s + 0x800) >> 12);
                    *(s32 *) (F + 0x94)  = y;
                    *(s32 *) (F + 0x118) = y;
                    *(s32 *) (F + 0x1d0) = y;
                    s                    = o->speed;
                    *(s32 *) (F + 0x98)  = s;
                    z                    = (s32) (((s64) * (s32 *) (F + 0x1d4) * s + 0x800) >> 12);
                    *(s32 *) (F + 0x9c)  = z;
                    *(s32 *) (F + 0x11c) = z;
                    *(s32 *) (F + 0x1d4) = z;
                    *(s32 *) (F + 0x178) = z;
                    *(s32 *) (F + 0x17c) = y;
                    *(s32 *) (F + 0x180) = x;
                    x                    = Add(o->pos.x, x);
                    *(s32 *) (F + 0x1e4) = x;
                    y                    = Add(o->pos.y, y);
                    *(s32 *) (F + 0x1e8) = y;
                    z                    = Add(o->pos.z, z);
                    *(s32 *) (F + 0x1ec) = z;
                    t                    = 0;
                    v                    = o->pos.x;
                    *(s32 *) (F + 0x120) = v;
                    if (x != v) {
                        goto T7b;
                    }
                    v                    = o->pos.y;
                    *(s32 *) (F + 0x124) = v;
                    if (y != v) {
                        goto T7b;
                    }
                    v                    = o->pos.z;
                    *(s32 *) (F + 0x128) = v;
                    if (z == v) {
                        goto F7b;
                    }
                T7b:
                    t = 1;
                F7b:
                    if (t != 0) {
                        o->pos.x             = *(s32 *) (F + 0x1e4);
                        v                    = *(s32 *) (F + 0x1e8);
                        *(s32 *) (F + 0x12c) = v;
                        o->pos.y             = v;
                        v                    = *(s32 *) (F + 0x1ec);
                        *(s32 *) (F + 0x130) = v;
                        o->pos.z             = v;
                        o->dirty             = 1;
                    }
                }
            } else if (o->loop != 0) {
                pt                   = &o->path[idx - 1];
                x                    = pt->x << 12;
                *(s32 *) (F + 0x1f0) = x;
                y                    = pt->y << 12;
                *(s32 *) (F + 0x1f4) = y;
                z                    = pt->z << 12;
                *(s32 *) (F + 0x1f8) = z;
                v                    = o->pos.x;
                *(s32 *) (F + 0x134) = v;
                if (x != v) {
                    goto T7c;
                }
                v                    = o->pos.y;
                *(s32 *) (F + 0x138) = v;
                if (y != v) {
                    goto T7c;
                }
                v                    = o->pos.z;
                *(s32 *) (F + 0x13c) = v;
                if (z == v) {
                    goto F7c;
                }
            T7c:
                t = 1;
                goto J7c;
            F7c:
                t = 0;
            J7c:
                if (t != 0) {
                    o->pos.x             = *(s32 *) (F + 0x1f0);
                    v                    = *(s32 *) (F + 0x1f4);
                    *(s32 *) (F + 0x140) = v;
                    o->pos.y             = v;
                    v                    = *(s32 *) (F + 0x1f8);
                    *(s32 *) (F + 0x144) = v;
                    o->pos.z             = v;
                    o->dirty             = 1;
                }
            }
            if (o->target != 0) {
                p                   = o->target;
                v                   = p->x;
                *(s32 *) (F + 0xa0) = v;
                o->look.x           = v;
                v                   = p->y;
                *(s32 *) (F + 0xa4) = v;
                o->look.y           = v;
                v                   = p->z;
                *(s32 *) (F + 0xa8) = v;
                o->look.z           = v;
                flag                = 0;
                v                   = o->ofs.x;
                *(s32 *) (F + 0xac) = v;
                o->look.x += v;
                v                   = o->ofs.y;
                *(s32 *) (F + 0xb0) = v;
                o->look.y += v;
                v                   = o->ofs.z;
                *(s32 *) (F + 0xb4) = v;
                o->look.z += v;
                func_020bb920(o, &o->look);
            }
            break;
    }
    if (o->target != 0 && flag != 0) {
        p                   = o->target;
        v                   = p->x;
        *(s32 *) (F + 0xb8) = v;
        o->look.x           = v;
        v                   = p->y;
        *(s32 *) (F + 0xbc) = v;
        o->look.y           = v;
        v                   = p->z;
        *(s32 *) (F + 0xc0) = v;
        o->look.z           = v;
        func_020bb920(o, &o->look);
    }
    func_020b9cf4(o);
    func_020bb704(o);
    func_020bb378(data_0213f98c, o->f88);
}
