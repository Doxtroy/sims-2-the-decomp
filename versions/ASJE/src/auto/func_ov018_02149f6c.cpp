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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Spr {
    virtual ~Spr();
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Flags {
    u8 pad[4];
    u32 f4;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 x;
    u16 y;
};

struct Pad {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
};

struct World {
    u8 pad[0xf8];
    u8 *f8;
    u8 *GetPlayer() const {
        return f8;
    }
};

struct Cam {
    u8 pad[0x18];
    Fx32 f18;
    Fx32 f1c;
};

struct Ent {
    u8 pad[4];
    u32 f4;
    u8 pad8[2];
    u16 fa;
    u16 fc;
    u8 pade[0x130 - 0xe];
    s32 f130;
};

struct Obj {
    u8 pad[0x24];
    Fx32 f24;
    s32 f28;
    s32 f2c;
    Flags *f30;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37;
    Spr *s38;
    Spr *s3c;
    Spr *s40;
    u8 pad44[0x6c - 0x44];
    Spr *f6c;
    u8 f70;
    u8 pad71[3];
    s32 f74;
    u8 f78;
    s8 f79;
    u8 f7a;
    u8 f7b;
    s8 f7c;
    u8 pad7d[3];
    s32 f80;
    s32 f84;
    u8 f88;
};

extern "C" {
void func_ov018_02149e5c(Obj *, u32);
void func_02048090(s32, s32, s32, s32, s32, s32);
s32 func_020d5880(s32);
void func_02018af8(u8 *, s32, void *, s32);
void func_02001944(s32);
s32 func_0209b2b8(World *, s32);
s32 func_0209b318(World *, s32, u8);
s32 func_0209b024(s32, u8 *);
s32 func_02086b78(World *, u8 *, Fx32);
void func_02001914(void);
void func_ov018_02149b3c(Obj *, s32);
s32 func_020d4ea0(s32);
void func_020d54c8(s32);
void func_ov018_02149cec(Obj *);
Ent *func_02086da0(World *, u8 *, s32, s32, Fx32, s32, s32);
u8 *func_0208af88(s32);
void *func_02046814(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, u8 *);
void func_020168a4(Spr *, s32);
void func_0203c2bc(s32, s32);
void func_0203cd5c(s32);
extern Touch *data_0213d81c;
extern s32 data_02139e64;
extern World *data_0213e440;
extern Cam *data_0213e2f4;
extern Pad *data_02139d4c;
extern s32 data_027e0000;
}

static inline void Toggle(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void ShowBtn(Obj *o) {
    Spr *s = o->s40;
    if (o->f70 != 0) {
        s->f4 |= 1;
    } else {
        s->f4 &= ~1;
    }
}

static inline void StopLoop(Obj *o) {
    o->f35 = 0;
    if (func_020d4ea0(o->f74) != 0) {
        func_020d54c8(o->f74);
    }
    o->f88 = 0;
}

static inline s32 IsOk(Ent *e) {
    if (e->f130 != 0 || (e->fc == 0xb && e->fa == 0x104) || e->fc == 2) {
        return 1;
    }
    return 0;
}

static inline void MakeIcon(Obj *o, s32 id, Fx32 x, Fx32 y) {
    u8 *spr = func_0208af88(id);
    Spr *q  = (Spr *) func_02046814(0x74, 0, 4);
    if (q != 0) {
        q = func_020170c4(q, 0);
    }
    o->f6c = q;
    func_02049a88(o->f6c, 5);
    func_02016708(o->f6c, spr);
    o->f6c->x.v = x.v;
    o->f6c->y.v = y.v;
    func_020168a4(o->f6c, 1);
}

extern "C" void func_ov018_02149f6c(Obj *o) {
    s32 old24;
    Touch *t;
    u32 x;
    s32 flag;
    s32 hit;
    s32 n;
    u8 i;
    u32 y;
    u8 *p;
    s32 id;
    Ent *e;
    Pad *pad;

    old24  = o->f24.v;
    o->f36 = 0;
    t      = data_0213d81c;
    if (t->b4) {
        x = t->x;
        y = t->y;
        if (x > 0xda && x < 0xfe && y > 10 && y < 0x2e && o->f78 == 0) {
            func_ov018_02149e5c(o, 0);
            func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
            func_020d5880(0x15d);
        } else if (x > 0x88 && x < 0xac && y > 0x2d && y < 0x51 && o->f78 == 0) {
            func_ov018_02149e5c(o, 3);
            o->f70 = o->f70 == 0;
            func_020d5880(0x15e);
            Toggle();
            p = data_0213e440->f8;
            if (p != 0) {
                func_02018af8(p + 0x128, 0x15, 0, 2);
            }
            Toggle();
            ShowBtn(o);
        } else if (x > 0x46 && x < 0x6a && y > 0x9e && y < 0xc2 && o->f78 == 0) {
            o->f78 = 1;
            func_ov018_02149e5c(o, 4);
            func_020d5880(0x15e);
        } else if (x > 12 && x < 0x34 && y > 0x9e && y < 0xc6 && o->f78 == 0) {
            hit = 0;
            func_02001944(hit);
            n = func_0209b2b8(data_0213e440, 0xe);
            if (n > 0) {
                for (i = hit; i < n; i++) {
                    s32 r = func_0209b318(data_0213e440, 0xe, i);
                    if (func_0209b024(r, data_0213e440->f8 + 0x78) != 0) {
                        hit = 1;
                        break;
                    }
                }
            }
            if (func_02086b78(data_0213e440, data_0213e440->f8, Fx32(0xe1000)) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                p = data_0213e440->f8;
                if (p != 0) {
                    func_02018af8(p + 0x128, 0x16, 0, 2);
                }
                data_0213e2f4->f18 = Fx32(0x64000);
                func_020d5880(0x153);
            }
            func_02001914();
            if (hit != 0) {
                func_ov018_02149e5c(o, 2);
            }
        } else if (o->f78 != 0 && o->f7a == 0) {
            if (x > 12 && x < 0x34 && y > 0x9e && y < 0xc6) {
                func_ov018_02149b3c(o, 0x681);
                func_020d5880(0x15e);
            } else if (x > 0x32 && x < 0xe6 && y > 0x5d && y < 0x93) {
                func_ov018_02149b3c(o, 0x67f);
                func_020d5880(0x15e);
            } else if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2) {
                func_ov018_02149b3c(o, 0x682);
                func_020d5880(0x15e);
            } else if (x > 0x88 && x < 0xac && y > 0x2d && y < 0x51) {
                func_ov018_02149b3c(o, 0x680);
                func_020d5880(0x15e);
            } else if (x > 0x5e && x < 0x70 && y > 6 && y < 0x56) {
                func_ov018_02149b3c(o, 0x67e);
                func_020d5880(0x15e);
            } else if (x > 0x21 && x < 0x53 && y > 6 && y < 0x56) {
                func_ov018_02149b3c(o, 0x67d);
                func_020d5880(0x15e);
            } else if (o->f7a == 0) {
                o->f78 = 0;
                func_ov018_02149e5c(o, 4);
                func_020d5880(0x15d);
            }
        }
        if (y >= 0x5d && y <= 0x93 && o->f78 == 0) {
            o->f34 = 1;
            o->f7c = 0;
            o->f80 = func_020d5880(0x151);
        }
    }
    flag   = 0;
    o->f35 = flag;
    pad    = data_02139d4c;
    if ((pad->f2 & 1) && data_0213e2f4->f18 > Fx32(0) && data_0213e2f4->f1c > Fx32(0)) {
        o->f88 = 1;
        o->f35 = 1;
        if (func_020d4ea0(o->f74) == 0) {
            o->f74 = func_020d5880(0x26e);
        }
    } else {
        if (pad->f6 & 1) {
            func_020d5880(0x150);
        }
        if (o->f88 == 1) {
            StopLoop(o);
        }
    }
    t = data_0213d81c;
    if (t->b2) {
        x = t->x;
        y = t->y;
        if (o->f34 != 0) {
            if (x < 0x32) {
                x = 0x32;
            }
            if (x > 0xe6) {
                x = 0xe6;
            }
            Fx32 old = o->f24;
            o->f24   = Fx32((s32) ((x - 0x32) << 12));
            Fx32 d   = old - o->f24;
            if (d < Fx32(0)) {
                d *= Fx32(-0x1000);
            }
            if (d > Fx32(0x5000)) {
                if (old < o->f24) {
                    o->f7c = -1;
                } else if (old > o->f24) {
                    o->f7c = 1;
                } else {
                    o->f7c = 0;
                }
            } else {
                o->f7c = 0;
            }
            if (o->f7c != 0) {
                if (o->f80 == 0 || func_020d4ea0(o->f80) == 0) {
                    o->f80 = func_020d5880(0x152);
                }
            }
            Fx32 e2 = old - o->f24;
            if (e2 < Fx32(0)) {
                e2 *= Fx32(-0x1000);
            }
            data_0213e2f4->f1c += e2 * Fx32(0x199);
            if (data_0213e2f4->f1c > Fx32(0x7d000)) {
                data_0213e2f4->f1c = Fx32(0x7d000);
            }
        } else if (o->f78 == 0) {
            if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2 && data_0213e2f4->f18 > Fx32(0) && data_0213e2f4->f1c > Fx32(0)) {
                o->f88 = 2;
                o->f35 = 1;
                if (func_020d4ea0(o->f74) == 0) {
                    o->f74 = func_020d5880(0x26e);
                }
                flag = 1;
            } else {
                if (x > 0xda && x < 0xfe && y > 0x9e && y < 0xc2) {
                    if (o->f84 == 0 || func_020d4ea0(o->f84) == 0) {
                        o->f84 = func_020d5880(0x150);
                    }
                }
                if (o->f88 == 2) {
                    StopLoop(o);
                }
            }
        }
    } else if (o->f34 != 0) {
        o->f34 = 0;
    }
    if (flag == 0 && o->f88 == 2) {
        StopLoop(o);
    }
    if (o->f30 != 0 && (o->f30->f4 & 0x82) == 0x82) {
        o->f70 = o->f70 == 0;
        Toggle();
        p = data_0213e440->f8;
        if (p != 0) {
            func_02018af8(p + 0x128, 0x15, 0, 2);
        }
        Toggle();
        ShowBtn(o);
    }
    func_ov018_02149cec(o);
    if (o->f28 == -1 && o->f70 != 0) {
        o->f70 = 0;
        ShowBtn(o);
    }
    if (o->f28 == -1) {
        if (o->f6c != 0) {
            delete o->f6c;
            o->f6c = 0;
        }
        func_02001944(0);
        e  = func_02086da0(data_0213e440, data_0213e440->GetPlayer(), -1, -1, Fx32(0x384000), -1, 1);
        id = -1;
        if (e != 0 && (e->f4 & 1) == 1) {
            if (IsOk(e)) {
                u16 ty = e->fc;
                id     = e->fa;
                switch (ty) {
                    case 0xb:
                        id += 0x3b;
                        break;
                    case 2:
                        id += 2;
                        break;
                }
            }
        }
        func_02001914();
        if (id != -1) {
            MakeIcon(o, id, Fx32(0xc3000), Fx32(0x42000));
        }
    }
    id = o->f28;
    if (id != -1) {
        switch (o->f2c) {
            case 0xb:
                id += 0x3b;
                break;
            case 2:
                id += 2;
                break;
        }
        if (o->f6c != 0) {
            delete o->f6c;
        }
        MakeIcon(o, id, Fx32(0xc3000), Fx32(0x42000));
    }
    if (o->f6c == 0 && o->f70 != 0) {
        o->f70 = 0;
        ShowBtn(o);
    }
    func_0203c2bc(1, (-0x4a - (old24 >> 12)) << 16);
    o->s38->y = (Fx32(0x1000) - data_0213e2f4->f1c * Fx32(0x20)) * Fx32(0x50000) + Fx32(0x6000);
    o->s3c->y = (Fx32(0x1000) - data_0213e2f4->f18 * Fx32(0x28)) * Fx32(0x50000) + Fx32(0x6000);
    if (data_0213d81c->b4 && o->f79 != 0 && o->f78 != 0 && o->f7b == 0) {
        o->f79 = 0;
        func_0203cd5c(0);
        o->f78 = 0;
        o->f7a = 0;
        func_ov018_02149e5c(o, 4);
        func_020d5880(0x15e);
    }
    if (o->f7b != 0) {
        o->f7b = 0;
    }
}
