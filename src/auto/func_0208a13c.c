/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} Fx32;
typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;

typedef struct VObj VObj;
typedef struct {
    void (*f0)(VObj *);
    void (*f1)(VObj *);
    void (*f2)(VObj *);
    void (*f3)(VObj *);
} VTbl;
struct VObj {
    VTbl *vt;
};

typedef struct {
    Fx32 x0;
    s32 x4;
    u16 id;
    u8 xa;
    u8 delay;
    u8 kind;
    u8 pad[3];
} Entry;

typedef struct {
    Fx32 t;
    Fx32 speed;
    u8 pad8[8];
    VObj *obj;
    u8 cur;
    u8 prev;
    u8 pad16[6];
    u16 id;
    u8 alpha;
    u8 delay;
    u8 frame;
    u8 count;
    u8 kind;
    u8 next;
    s32 speed0;
} Env;

typedef struct {
    u8 pad[0x10];
    s32 x10;
} Cam;

extern Entry data_02133494[];
extern s32 data_0213e588;
extern S16 data_021229a8;
extern Cam data_02139fb4;
extern s32 data_027e110c;
extern s32 data_027e111c;

void func_0204ef60(void);
void func_0203d078(s32);
void *func_0204688c(s32, s32, s32);
VObj *func_0207174c(void *);
void func_0204ef3c(s32, s32);
void func_0204eef0(u16, u16);
void func_0203de9c(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
void func_0203d208(s32, S16);
void func_020f7f94(s32, s32, s32, s32);
void func_02089dfc(Env *, Entry *, Fx32, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
void func_020f7ed8(u8 *);
void func_0203c1c0(s32, s32);
void func_0203e23c(s32, s32, s32, s32, s32, s32, A16, B8, s32);

static inline void Release(VObj *p) {
    if (p != 0) {
        p->vt->f1(p);
    }
}

/* Fog/environment transition update. The stack frame is spelled out explicitly: c0..c14 cover
   sp+0x18..sp+0x1bb in 0x1c-byte chunks (the original's Fx32 temporaries and by-value copies; each
   chunk is smaller than buf so mwcc places them below it), buf is the fog table at sp+0x1bc. */
void func_0208a13c(Env *o) {
    s32 dr;
    s32 dg;
    u8 c0[0x1c];
    u8 c1[0x1c];
    u8 c2[0x1c];
    u8 c3[0x1c];
    u8 c4[0x1c];
    u8 c5[0x1c];
    u8 c6[0x1c];
    u8 c7[0x1c];
    u8 c8[0x1c];
    u8 c9[0x1c];
    u8 c10[0x1c];
    u8 c11[0x1c];
    u8 c12[0x1c];
    u8 c13[0x1c];
    u8 c14[0x1c];
    u8 buf[32];
    s32 t;
    s32 a0;
    s32 tt;
    s32 r;
    s32 w;
    s32 x;
    s32 m;
    s32 d;
    s32 bq;
    s32 inv;
    u8 k;
    u8 c;
    u8 nx;
    Entry *ea;
    Entry *eb;
    s32 i;
    u16 h;
    s64 ii;

    *(s32 *) (c2 + 0x0)  = 0;
    *(s32 *) (c5 + 0x10) = 0;
    if (o->speed.v > *(s32 *) (c5 + 0x10)) {
        *(Fx32 *) (c5 + 0x14) = o->speed;
        o->t.v += *(s32 *) (c5 + 0x14);
        *(s32 *) (c2 + 0x4)  = 0x1000;
        *(s32 *) (c5 + 0x18) = 0x1000;
        if (o->t.v >= *(s32 *) (c5 + 0x18)) {
            *(s32 *) (c2 + 0x8) = 0x1000;
            *(s32 *) (c6 + 0x0) = 0x1000;
            o->t.v              = 0x1000;
            *(s32 *) (c2 + 0xc) = 0;
            *(s32 *) (c6 + 0x4) = 0;
            o->speed.v          = 0;
            if (data_02133494[o->cur].id == 0xffff) {
                o->id    = 0xffff;
                o->alpha = 0;
                func_0204ef60();
                func_0203d078(3);
            }
            k = data_02133494[o->cur].kind;
            if (k != o->kind) {
                if (o->obj != 0) {
                    Release(o->obj);
                    o->obj = 0;
                }
                switch (k) {
                    case 0: {
                        void *p = func_0204688c(0x308, 3, 4);
                        if (p != 0) {
                            p = func_0207174c(p);
                        }
                        o->obj = p;
                    } break;
                    case 1:
                        break;
                }
                o->kind = k;
            }
            c  = o->cur;
            nx = o->next;
            if (nx != c && nx != 0) {
                *(s32 *) (c6 + 0x8)  = o->speed0;
                o->prev              = c;
                o->cur               = nx;
                *(s32 *) (c6 + 0xc)  = 0;
                *(s32 *) (c10 + 0xc) = 0;
                o->t.v               = 0;
                o->speed.v           = *(s32 *) (c6 + 0x8);
                if (o->id == 0xffff || o->alpha == 0) {
                    o->id    = data_02133494[nx].id;
                    o->delay = data_02133494[nx].delay;
                    o->frame = 0;
                    o->count = o->delay;
                    if (o->id == 0xffff) {
                        func_0203d078(3);
                        o->alpha = 0;
                    } else {
                        A16 *pa;
                        func_0203d078(3);
                        func_0204ef3c(8, 1);
                        func_0204eef0(0, 0x10);
                        *(u8 *) (c13 + 0x18) = 0;
                        *(u8 *) (c13 + 0x19) = 0;
                        *(u8 *) (c13 + 0x1a) = 0x20;
                        *(u8 *) (c13 + 0x1b) = 0x20;
                        pa                   = (A16 *) (c14 + 0x0);
                        pa->a                = 0;
                        pa->b                = 0;
                        *(u16 *) (c0 + 0x4)  = data_021229a8.v;
                        func_0203de9c(*(S16 *) (c0 + 0x4), o->id, 1, 0, 0xf0, 0, 0x10, *(A16 *) (c14 + 0x0),
                                      *(B8 *) (c13 + 0x18), 0x100);
                        func_0203d208(3, *(S16 *) (c0 + 0x4));
                    }
                }
                o->next = o->cur;
            }
        }
    }
    c = o->cur;
    if ((c == 1 && o->prev == 1) ||
        (c == 1 && (*(s32 *) (c2 + 0x10) = 0x1000, *(s32 *) (c6 + 0x10) = 0x1000, o->t.v == *(s32 *) (c6 + 0x10)))) {
        func_0204ef60();
        func_020f7f94(0, 0, 4, 0);
        return;
    }
    ea  = &data_02133494[o->prev];
    eb  = &data_02133494[c];
    inv = data_0213e588;
    if (ea->x0.v == inv) {
        *(Fx32 *) (c6 + 0x14) = eb->x0;
        *(s32 *) (c0 + 0x8)   = *(s32 *) (c6 + 0x14);
    } else if (eb->x0.v == inv) {
        *(Fx32 *) (c6 + 0x18) = ea->x0;
        *(s32 *) (c0 + 0x8)   = *(s32 *) (c6 + 0x18);
    } else {
        s32 bv                = eb->x0.v;
        *(Fx32 *) (c14 + 0x4) = ea->x0;
        a0                    = *(s32 *) (c14 + 0x4);
        *(s32 *) (c10 + 0x18) = a0;
        d                     = bv - a0;
        tt                    = o->t.v;
        m                     = (s32) (((s64) d * tt + 0x800) >> 12);
        *(s32 *) (c10 + 0x14) = tt;
        *(s32 *) (c10 + 0x10) = a0;
        r                     = m + *(s32 *) (c10 + 0x10);
        *(s32 *) (c2 + 0x14)  = r;
        *(s32 *) (c7 + 0x0)   = r;
        *(s32 *) (c0 + 0x8)   = r;
    }
    if (*(s32 *) (c0 + 0x8) == inv) {
        *(s32 *) (c2 + 0x18) = 0;
        *(s32 *) (c7 + 0x4)  = 0;
        *(s32 *) (c0 + 0x8)  = 0;
    }
    *(Fx32 *) (c11 + 0x0) = *(Fx32 *) (c0 + 0x8);
    x                     = data_02139fb4.x10 - *(s32 *) (c11 + 0x0);
    x                     = x + data_027e111c;
    w                     = data_027e110c;
    *(s32 *) (c3 + 0x0)   = x;
    *(s32 *) (c7 + 0x8)   = x;
    *(s32 *) (c0 + 0xc)   = x;
    *(s32 *) (c3 + 0x4)   = -w;
    *(s32 *) (c7 + 0xc)   = -w;
    if (x <= *(s32 *) (c7 + 0xc)) {
        m                    = w * (x / w);
        t                    = *(s32 *) (c0 + 0xc);
        *(s32 *) (c3 + 0xc)  = m;
        *(s32 *) (c11 + 0x8) = m;
        *(s32 *) (c11 + 0x4) = t;
        r                    = w + t - m;
        *(s32 *) (c3 + 0x8)  = r;
        *(s32 *) (c7 + 0x10) = r;
        *(s32 *) (c0 + 0xc)  = r;
    } else if (x >= w) {
        m                    = w * (x / w);
        t                    = *(s32 *) (c0 + 0xc);
        *(s32 *) (c3 + 0x10) = m;
        *(s32 *) (c7 + 0x14) = m;
        *(s32 *) (c0 + 0xc)  = t - m;
    }
    *(s32 *) (c3 + 0x14) = 0;
    *(s32 *) (c7 + 0x18) = 0;
    tt                   = o->t.v;
    if (tt == *(s32 *) (c7 + 0x18)) {
        func_02089dfc(o, ea, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14), (s32 *) (c0 + 0x18),
                      (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
    } else {
        *(s32 *) (c3 + 0x18) = 0x1000;
        *(s32 *) (c8 + 0x0)  = 0x1000;
        if (tt == *(s32 *) (c8 + 0x0)) {
            func_02089dfc(o, eb, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14), (s32 *) (c0 + 0x18),
                          (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
        } else {
            func_02089dfc(o, ea, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14), (s32 *) (c0 + 0x18),
                          (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
            func_02089dfc(o, eb, *(Fx32 *) (c0 + 0xc), (s32 *) (c1 + 0x8), (s32 *) (c1 + 0xc), (s32 *) (c1 + 0x10),
                          (s32 *) (c1 + 0x14), (s32 *) (c1 + 0x18), (u16 *) (c0 + 0x2));
            a0                    = *(s32 *) (c0 + 0x10);
            *(s32 *) (c14 + 0x8)  = a0;
            *(s32 *) (c11 + 0x14) = a0;
            d                     = *(s32 *) (c1 + 0x8) - a0;
            tt                    = o->t.v;
            m                     = (s32) (((s64) d * tt + 0x800) >> 12);
            *(s32 *) (c11 + 0x10) = tt;
            *(s32 *) (c11 + 0xc)  = a0;
            r                     = m + *(s32 *) (c11 + 0xc);
            *(s32 *) (c4 + 0x0)   = r;
            *(s32 *) (c8 + 0x4)   = r;
            *(s32 *) (c0 + 0x10)  = r;
            a0                    = *(s32 *) (c0 + 0x14);
            *(s32 *) (c14 + 0xc)  = a0;
            *(s32 *) (c12 + 0x4)  = a0;
            d                     = *(s32 *) (c1 + 0xc) - a0;
            tt                    = o->t.v;
            m                     = (s32) (((s64) d * tt + 0x800) >> 12);
            *(s32 *) (c12 + 0x0)  = tt;
            *(s32 *) (c11 + 0x18) = a0;
            r                     = m + *(s32 *) (c11 + 0x18);
            *(s32 *) (c4 + 0x4)   = r;
            *(s32 *) (c8 + 0x8)   = r;
            *(s32 *) (c0 + 0x14)  = r;
            *(s32 *) (c4 + 0x8)   = 0x8000000;
            *(s32 *) (c8 + 0xc)   = 0x8000000;
            if (*(s32 *) (c0 + 0x18) == *(s32 *) (c8 + 0xc)) {
                t                    = *(s32 *) (c1 + 0x10);
                *(s32 *) (c8 + 0x10) = t;
                *(s32 *) (c0 + 0x18) = t;
                t                    = *(s32 *) (c1 + 0x14);
                *(s32 *) (c8 + 0x14) = t;
                *(s32 *) (c1 + 0x0)  = t;
                t                    = *(s32 *) (c1 + 0x18);
                *(s32 *) (c8 + 0x18) = t;
                *(s32 *) (c1 + 0x4)  = t;
            } else {
                *(s32 *) (c4 + 0xc) = 0x8000000;
                *(s32 *) (c9 + 0x0) = 0x8000000;
                bq                  = *(volatile s32 *) (c1 + 0x10);
                if (*(s32 *) (c1 + 0x10) != *(s32 *) (c9 + 0x0)) {
                    *(Fx32 *) (c14 + 0x10) = *(Fx32 *) (c0 + 0x18);
                    a0                     = *(s32 *) (c14 + 0x10);
                    *(s32 *) (c12 + 0x10)  = a0;
                    dr                     = bq - a0;
                    tt                     = o->t.v;
                    m                      = (s32) (((s64) dr * tt + 0x800) >> 12);
                    *(s32 *) (c12 + 0xc)   = tt;
                    *(s32 *) (c12 + 0x8)   = a0;
                    r                      = m + *(s32 *) (c12 + 0x8);
                    *(s32 *) (c4 + 0x10)   = r;
                    *(s32 *) (c9 + 0x4)    = r;
                    *(s32 *) (c0 + 0x18)   = r;
                    *(Fx32 *) (c14 + 0x14) = *(Fx32 *) (c1 + 0x0);
                    a0                     = *(s32 *) (c14 + 0x14);
                    *(s32 *) (c13 + 0x0)   = a0;
                    dg                     = *(s32 *) (c1 + 0x14) - a0;
                    tt                     = o->t.v;
                    m                      = (s32) (((s64) dg * tt + 0x800) >> 12);
                    *(s32 *) (c12 + 0x18)  = tt;
                    *(s32 *) (c12 + 0x14)  = a0;
                    r                      = m + *(s32 *) (c12 + 0x14);
                    *(s32 *) (c4 + 0x14)   = r;
                    *(s32 *) (c9 + 0x8)    = r;
                    *(s32 *) (c1 + 0x0)    = r;
                    *(Fx32 *) (c14 + 0x18) = *(Fx32 *) (c1 + 0x4);
                    a0                     = *(s32 *) (c14 + 0x18);
                    *(s32 *) (c13 + 0xc)   = a0;
                    d                      = *(s32 *) (c1 + 0x18) - a0;
                    tt                     = o->t.v;
                    m                      = (s32) (((s64) d * tt + 0x800) >> 12);
                    *(s32 *) (c13 + 0x8)   = tt;
                    *(s32 *) (c13 + 0x4)   = a0;
                    r                      = m + *(s32 *) (c13 + 0x4);
                    *(s32 *) (c4 + 0x18)   = r;
                    *(s32 *) (c9 + 0xc)    = r;
                    *(s32 *) (c1 + 0x4)    = r;
                }
            }
            h = *(u16 *) (c0 + 0x0);
            if (h == 0x8000) {
                *(u16 *) (c0 + 0x0) = *(u16 *) (c0 + 0x2);
            } else if (*(u16 *) (c0 + 0x2) != 0x8000) {
                d                    = *(u16 *) (c0 + 0x2) - h;
                tt                   = o->t.v;
                *(s32 *) (c9 + 0x10) = tt;
                *(u16 *) (c0 + 0x0)  = h + (s32) (((s64) d * tt + 0x800) >> 12);
            }
        }
    }
    *(s32 *) (c5 + 0x0)  = 0x8000000;
    *(s32 *) (c9 + 0x14) = 0x8000000;
    if (*(s32 *) (c0 + 0x18) == *(s32 *) (c9 + 0x14)) {
        *(s32 *) (c5 + 0x4)  = 0;
        *(s32 *) (c9 + 0x18) = 0;
        *(s32 *) (c0 + 0x18) = 0;
        *(s32 *) (c5 + 0x8)  = 0;
        *(s32 *) (c10 + 0x0) = 0;
        *(s32 *) (c1 + 0x0)  = 0;
        *(s32 *) (c5 + 0xc)  = 0;
        *(s32 *) (c10 + 0x4) = 0;
        *(s32 *) (c1 + 0x4)  = 0;
    }
    if (*(u16 *) (c0 + 0x0) == 0x8000) {
        *(u16 *) (c0 + 0x0) = 0;
    }
    func_020f7f94(1, 0, 6, *(u16 *) (c0 + 0x0));
    *(volatile u32 *) 0x4000358 =
        (u16) ((*(s32 *) (c0 + 0x18) >> 12) | ((*(s32 *) (c1 + 0x0) >> 12) << 5) | ((*(s32 *) (c1 + 0x4) >> 12) << 10)) |
        0x1f0000;
    t                    = *(s32 *) (c0 + 0x10);
    *(s32 *) (c10 + 0x8) = t;
    for (i = 0; i < 32; i++) {
        ii     = i * 4;
        buf[i] = (ii * t + 0x800) >> 12;
    }
    func_020f7ed8(buf);
    if (o->id != 0xffff) {
        o->alpha = *(s32 *) (c0 + 0x14) >> 12;
        func_0204ef3c(8, 1);
        func_0204eef0(o->alpha, 0x10 - o->alpha);
        func_0203c1c0(3, -(data_02139fb4.x10 << 8) / data_027e110c);
        if (o->count != 0) {
            o->count--;
            if (o->count == 0) {
                o->count = o->delay;
                o->frame++;
                if (o->frame >= 4) {
                    o->frame = 0;
                }
                {
                    u16 id = o->id;
                    s32 fr = o->frame;
                    if (id != 0xffff && o->alpha != 0) {
                        *(u8 *) (c13 + 0x14)  = (fr & 1) << 5;
                        *(u8 *) (c13 + 0x15)  = (fr >> 1) << 5;
                        *(u8 *) (c13 + 0x16)  = 0x20;
                        *(u8 *) (c13 + 0x17)  = 0x20;
                        *(u16 *) (c13 + 0x10) = 0;
                        *(u16 *) (c13 + 0x12) = 0;
                        func_0203e23c(3, id, 1, 0xf0, 0, 0, *(A16 *) (c13 + 0x10), *(B8 *) (c13 + 0x14), 0x105);
                    }
                }
            }
        }
    }
    if (o->obj != 0) {
        o->obj->vt->f3(o->obj);
    }
}
