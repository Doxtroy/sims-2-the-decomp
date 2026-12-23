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
extern Touch *data_0213d95c;
extern Tbl data_ov000_0214ebd8[];
extern u8 data_ov000_0214e980[];
extern u8 data_ov000_0214e994[];
extern u8 data_ov000_0214e99c[];
extern u16 data_ov000_0214e9a4[];
s32 func_0204f668(Touch *, void *, s32, s32);
void func_02016688(Spr *, u16, s32);
void func_020154e4(Spr *, Fx32, Fx32, s32);
void func_02015578(Spr *, Fx32, Fx32, s16);
s32 func_020d59bc(s32);
void func_020165bc(Spr *, s32);
void func_020168a4(Spr *, s32);
void func_020156b0(Spr *);
void func_02016708(Spr *, void *);
void func_020509d4(s32);
void func_02051a50(s32, s32, s32);
s32 func_02052258(s32);
void func_02018554(void *, s32);
void func_02018520(void *, u8, u8);
void func_ov000_0214a2a0(Obj *, s32, s32);
void func_ov000_02149e70(Obj *, s32, s32, R4);
void func_ov000_0214a370(Obj *, s32, s32);
s32 func_ov000_0214a114(Obj *, s32);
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
            func_ov000_0214a370(o, x0 + x, y0 + y);
        }
    }
}

static inline u8 GetAttr(Obj *o, u32 i, u16 x, u16 y) {
    Ent *e       = &o->e[i];
    const Tbl *t = &data_ov000_0214ebd8[e->type];
    u8 rx        = t->x0 - t->x1;
    u8 ry        = t->y0 - t->y1;
    if (x >= rx && x < rx + t->w && y >= ry && y < ry + t->h) {
        return *(e->attr + (x - rx) + (y - ry) * t->w);
    }
    return 0xf;
}

extern "C" void func_ov000_0214cc30(Obj *o) {
    Touch *t = data_0213d95c;
    u16 x    = t->x;
    u16 y    = t->y;
    Ent *e;

    switch (o->c9f5) {
        case 3: {
            e = &o->e[o->ca0c];
            if (t->release) {
                Tbl *d = &data_ov000_0214ebd8[e->type];
                if (func_0204f668(t, data_ov000_0214e994, 1, 0) != 0) {
                    func_02016688(o->lay->objs[11], data_ov000_0214e9a4[7], 0);
                    Fx32 s = d->scale * Fx32(0x800);
                    func_020154e4(e->spr, s, s, 8);
                    func_020d59bc(0x109);
                    func_ov000_02149e70(o, o->ca0c, 0, (R4) {0, 0, 0, 0});
                    Redraw(o, GetRect(&data_ov000_0214ebd8[o->e[o->ca0c].type]));
                    o->c9ec += func_ov000_0214a114(o, o->ca0c);
                    func_020509d4(o->c9ec);
                    func_02051a50(3, 0, 0);
                    func_02018554(o->c9e8, func_02052258(0x1c));
                    func_02018520(o->c9e8, data_ov000_0214e980[0], data_ov000_0214e980[1]);
                    o->c9f5 = 4;
                } else {
                    if (func_0204f668(data_0213d95c, data_ov000_0214e99c, 1, 0) != 0) {
                        func_020165bc(o->lay->objs[4], 1);
                        o->c9fd[1] = 0x1e;
                        func_020d59bc(0x171);
                    }
                    e->spr->x = Fx32(d->x0 << 12);
                    e->spr->y = Fx32(d->y0 << 12);
                    func_02016708(e->spr, d->anim0);
                    func_020168a4(e->spr, 3);
                    func_020156b0(e->spr);
                    o->lay->objs[11]->flags &= ~1;
                    func_ov000_0214a2a0(o, 8, 0);
                    o->ca0c = 3;
                    o->c9f5 = 0;
                }
            } else {
                e->spr->x           = Fx32(x << 12);
                e->spr->y           = Fx32(y << 12);
                o->lay->objs[11]->x = Fx32(x << 12);
                o->lay->objs[11]->y = Fx32(y << 12);
                if ((o->lay->objs[11]->flags & 0x400000) == 0x400000) {
                    func_02016688(o->lay->objs[11], data_ov000_0214e9a4[5], 0);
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
                func_ov000_0214a2a0(o, 8, 0);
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
                        Tbl *d = &data_ov000_0214ebd8[e->type];
                        if (o->e[i].flag != 0 && e->f0c < 0xa00 && GetAttr(o, i, x, y) < 0xe) {
                            o->ca00 = 1;
                            o->ca0c = i;
                            func_02016708(e->spr, d->anim1);
                            func_020168a4(e->spr, 1);
                            Fx32 s;
                            s = d->scale * Fx32(0x1000);
                            if (s > Fx32(0x2000)) {
                                s = Fx32(0x2000);
                            }
                            func_02015578(e->spr, s, s, 0);
                            s = d->scale * Fx32(0x1400);
                            if (s > Fx32(0x2000)) {
                                s = Fx32(0x2000);
                            }
                            func_020154e4(e->spr, s, s, 8);
                            e->spr->mode = 3;
                            e->spr->x    = Fx32(x << 12);
                            e->spr->y    = Fx32(y << 12);
                            o->c9f5      = 3;
                            func_02016688(o->lay->objs[11], data_ov000_0214e9a4[6], 0);
                            o->lay->objs[11]->flags |= 0x11;
                            o->lay->objs[11]->x = Fx32(x << 12);
                            o->lay->objs[11]->y = Fx32(y << 12);
                            func_ov000_0214a2a0(o, 8, 2);
                            func_020d59bc(0x31);
                            break;
                        }
                    }
                }
            }
            break;
    }
}
