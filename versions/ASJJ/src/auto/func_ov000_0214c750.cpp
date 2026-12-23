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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Spr {
    virtual void f0();
    virtual void Release();
    volatile u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Layout {
    Spr **objs;
};

struct Touch {
    u8 b0 : 4;
    u8 press : 1;
    u8 release : 1;
    u8 b6 : 2;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u16 f6;
    u8 anim0[8];
    u8 anim1[8];
    u16 f18;
    u16 f1a;
    Fx32 scale;
};

struct Ent {
    Spr *spr;
    void *pal;
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 flag;
};

struct Obj {
    u8 pad0[0x24];
    Layout *lay;
    Ent e[3];
    u8 pad58[0xc9e8 - 0x58];
    void *c9e8;
    s32 c9ec;
    u8 padc9f0[0xc9f4 - 0xc9f0];
    u8 c9f4;
    u8 c9f5;
    u8 padc9f6[0xc9fd - 0xc9f6];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0c - 0xca01];
    u8 ca0c;
};

extern "C" {
extern Touch *data_0213d43c;
extern Tbl data_ov000_0214e6f8[];
extern u8 data_ov000_0214e4a0[];
extern u8 data_ov000_0214e4b4[];
extern u8 data_ov000_0214e4bc[];
extern u16 data_ov000_0214e4c4[];
s32 func_0204f604(Touch *, void *, s32, s32);
void func_02016680(Spr *, u16, s32);
void func_020154dc(Spr *, Fx32, Fx32, s32);
void func_02015570(Spr *, Fx32, Fx32, s16);
s32 func_020d54a8(s32);
void func_020165b4(Spr *, s32);
void func_0201689c(Spr *, s32);
void func_020156a8(Spr *);
void func_02016700(Spr *, void *);
void func_02050970(s32);
void func_02051b54(s32, s32, s32);
s32 func_020524a8(s32);
void func_0201854c(void *, s32);
void func_02018518(void *, u8, u8);
void func_ov000_02149dc0(Obj *, s32, s32);
void func_ov000_02149990(Obj *, s32, s32, R4);
void func_ov000_02149e90(Obj *, s32, s32);
s32 func_ov000_02149c34(Obj *, s32);
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

static inline void Redraw(Obj *o, R4 r) {
    s32 x, y;
    s32 x0 = r.x >> 3;
    s32 y0 = r.y >> 3;
    s32 w  = (r.w + 7) >> 3;
    s32 h  = (r.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            func_ov000_02149e90(o, x0 + x, y0 + y);
        }
    }
}

static inline u8 GetAttr(Obj *o, u32 i, u16 x, u16 y) {
    Ent *e       = &o->e[i];
    const Tbl *t = &data_ov000_0214e6f8[e->type];
    u8 rx        = t->x0 - t->x1;
    u8 ry        = t->y0 - t->y1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return *(e->attr + (x - rx) + (y - ry) * t->w);
    }
    return 0xf;
}

extern "C" void func_ov000_0214c750(Obj *o) {
    Touch *t = data_0213d43c;
    u16 x    = t->x;
    u16 y    = t->y;
    Ent *e;

    switch (o->c9f5) {
        case 3: {
            e = &o->e[o->ca0c];
            if (t->release) {
                Tbl *d = &data_ov000_0214e6f8[e->type];
                if (func_0204f604(t, data_ov000_0214e4b4, 1, 0) != 0) {
                    func_02016680(o->lay->objs[11], data_ov000_0214e4c4[7], 0);
                    Fx32 s = d->scale * Fx32(0x800);
                    func_020154dc(e->spr, s, s, 8);
                    func_020d54a8(0x109);
                    func_ov000_02149990(o, o->ca0c, 0, (R4) {0, 0, 0, 0});
                    Redraw(o, GetRect(&data_ov000_0214e6f8[o->e[o->ca0c].type]));
                    o->c9ec += func_ov000_02149c34(o, o->ca0c);
                    func_02050970(o->c9ec);
                    func_02051b54(3, 0, 0);
                    func_0201854c(o->c9e8, func_020524a8(0x1c));
                    func_02018518(o->c9e8, data_ov000_0214e4a0[0], data_ov000_0214e4a0[1]);
                    o->c9f5 = 4;
                } else {
                    if (func_0204f604(data_0213d43c, data_ov000_0214e4bc, 1, 0) != 0) {
                        func_020165b4(o->lay->objs[4], 1);
                        o->c9fd[1] = 0x1e;
                        func_020d54a8(0x171);
                    }
                    e->spr->x = Fx32(d->x0 << 12);
                    e->spr->y = Fx32(d->y0 << 12);
                    func_02016700(e->spr, d->anim0);
                    func_0201689c(e->spr, 3);
                    func_020156a8(e->spr);
                    o->lay->objs[11]->flags &= ~1;
                    func_ov000_02149dc0(o, 8, 0);
                    o->ca0c = 3;
                    o->c9f5 = 0;
                }
            } else {
                e->spr->x           = Fx32(x << 12);
                e->spr->y           = Fx32(y << 12);
                o->lay->objs[11]->x = Fx32(x << 12);
                o->lay->objs[11]->y = Fx32(y << 12);
                if ((o->lay->objs[11]->flags & 0x400000) == 0x400000) {
                    func_02016680(o->lay->objs[11], data_ov000_0214e4c4[5], 0);
                }
            }
            break;
        }
        case 4:
            if ((o->lay->objs[11]->flags & 0x400000) == 0x400000) {
                e = &o->e[o->ca0c];
                e->spr->flags &= ~1;
                e->type = 5;
                o->lay->objs[11]->flags &= ~1;
                func_ov000_02149dc0(o, 8, 0);
                o->ca0c = 3;
                o->c9f5 = 0;
            }
            break;
        case 0:
            if (t->press) {
                e = o->e;
                s32 i;
                for (i = 0; i < 3; i++, e++) {
                    if (e->type != 5) {
                        Tbl *d = &data_ov000_0214e6f8[e->type];
                        if (o->e[i].flag != 0 && e->f0c < 0xa00 && GetAttr(o, i, x, y) < 0xe) {
                            o->ca00 = 1;
                            o->ca0c = i;
                            func_02016700(e->spr, d->anim1);
                            func_0201689c(e->spr, 1);
                            Fx32 s;
                            s = d->scale * Fx32(0x1000);
                            if (s > Fx32(0x2000)) {
                                s = Fx32(0x2000);
                            }
                            func_02015570(e->spr, s, s, 0);
                            s = d->scale * Fx32(0x1400);
                            if (s > Fx32(0x2000)) {
                                s = Fx32(0x2000);
                            }
                            func_020154dc(e->spr, s, s, 8);
                            e->spr->mode = 3;
                            e->spr->x    = Fx32(x << 12);
                            e->spr->y    = Fx32(y << 12);
                            o->c9f5      = 3;
                            func_02016680(o->lay->objs[11], data_ov000_0214e4c4[6], 0);
                            o->lay->objs[11]->flags |= 0x11;
                            o->lay->objs[11]->x = Fx32(x << 12);
                            o->lay->objs[11]->y = Fx32(y << 12);
                            func_ov000_02149dc0(o, 8, 2);
                            func_020d54a8(0x31);
                            break;
                        }
                    }
                }
            }
            break;
    }
}
