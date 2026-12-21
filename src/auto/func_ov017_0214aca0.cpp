/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_020f5eb8(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(func_020f5eb8(v, b.v));
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct VO {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x10 - 0x8];
    u32 f10;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
    u8 pad58[0x64 - 0x58];
    Fx32 z;
};

struct Ent {
    Spr *obj;
    u8 pad4[8 - 4];
    Fx32 f8;
    u8 padc[0x14 - 0xc];
    Fx32 f14;
    u8 used;
    u8 pad19;
    u16 id;
};

struct Touch {
    u8 flags;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Info {
    u8 pad[8];
    u16 f8;
};

struct Obj {
    u8 pad0[0x24];
    u8 f24;
    u8 f25;
    u16 cur;
    Ent ent[10];
    u16 x;
    u16 y;
    void *f144;
    void *f148;
    void *f14c;
    s32 f150;
    s32 f154;
    u8 f158;
    u8 f159;
    u8 pad15a[0x15e - 0x15a];
    u16 f15e;
    u16 f160;
    u8 f162;
    u8 f163;
    u8 f164;
    u8 pad165[0x168 - 0x165];
    s32 f168;
    Spr *f16c;
    u8 f170;
    u8 pad171[0x178 - 0x171];
    Spr *f178;
    s32 f17c;
    Spr *f180;
    u16 f184;
    u16 f186;
    s8 f188;
    u8 pad189[0x18c - 0x189];
    s32 f18c;
    u8 f190;
};

extern "C" {
s32 func_020d4fdc(s32);
s32 func_020d59bc(s32);
void func_020451cc(s32);
void func_02048108(s32, s32, s32, s32, s32, s32);
s32 func_02081f88(s32, s32, s32);
void func_02082008(s32, s32, s32);
void func_ov017_0214b7dc(Obj *);
void func_02015578(Spr *, Fx32, Fx32, s32);
void func_ov017_0214a7f0(Obj *);
Info *func_0208b000(s32);
void func_020168a4(Spr *, s32);
void *func_02016688(void *, u16, s32);
void func_ov017_0214a934(Obj *, u16);
void func_ov017_0214a354(Obj *, u16, u16);
void func_ov017_0214b36c(Obj *);
void func_ov017_02149f7c(Obj *);
void func_02051d90(s32, u8 *);
void func_02050ab4(u8 *);
s32 func_02052258(s32);
void func_02018554(s32, s32);
void func_0203cdd4(s32);
extern Touch *data_0213d95c;
extern s32 data_02139e8c;
extern s32 data_02139fa4;
extern s32 data_0213e434;
extern u16 data_ov017_0214c4ec[];
extern u16 data_ov017_0214c4a4;
}

static inline void Release(Obj *o, u8 i) {
    if (o->ent[i].used != 0) {
        o->ent[i].used = 0;
        if (o->ent[i].obj != 0) {
            if (o->ent[i].obj != 0) {
                ((VO *) o->ent[i].obj)->f1();
            }
        }
        o->ent[i].obj = 0;
    }
}

extern "C" void func_ov017_0214aca0(Obj *o) {
    u8 buf[0x44];
    u16 x;
    u16 y;
    u8 i;
    Touch *t;

    x       = 0;
    o->f154 = o->f150;
    y       = x;
    if (o->f190 != 0 && func_020d4fdc(o->f18c) == 0) {
        o->f18c = func_020d59bc(0x113);
        o->f190 = 0;
    }
    o->f159 = 0;
    t       = data_0213d95c;
    if ((((u32) (t->flags << 27)) >> 31) != 0) {
        x    = t->x;
        y    = t->y;
        o->x = x;
        o->y = y;
        if (x > 0xe0 && x < 0x108 && y > 4 && y < 0x2c) {
            o->f178->f4 &= ~1;
            func_020451cc(data_02139e8c);
            func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
            return;
        }
        o->f24 = 1;
    }
    if (o->f25 != 0) {
        if (func_02081f88(data_0213e434 + 0x21dc, 0x86c, -1) != 0) {
            func_020d59bc(0x4a);
        } else {
            func_020d59bc(0x158);
        }
        for (i = 0; i < 5; i++) {
            func_ov017_0214b7dc(o);
        }
    }
    t = data_0213d95c;
    if ((((u32) (t->flags << 29)) >> 31) != 0) {
        x    = t->x;
        y    = t->y;
        o->x = x;
        o->y = y;
        if (o->f24 != 0 && o->cur != 10) {
            if (o->ent[o->cur].id > 0x188) {
                o->ent[o->cur].obj->x = Fx32(x << 12);
                o->ent[o->cur].obj->y = Fx32(y << 12);
                o->ent[o->cur].f14    = o->ent[o->cur].f8 / Fx32(0x3c000) + Fx32(0x199);
                func_02015578(o->ent[o->cur].obj, Fx32(0x1000), Fx32(0x1000), 0);
                o->ent[o->cur].obj->f10 = (o->ent[o->cur].obj->f10 & ~0x300) | 0x300;
            } else {
                Release(o, o->cur);
                if (o->ent[o->cur].obj != 0) {
                    ((VO *) o->ent[o->cur].obj)->f1();
                }
                o->ent[o->cur].obj = 0;
                func_ov017_0214a7f0(o);
                o->cur = 10;
            }
        }
    } else {
        if (o->x > 0x6b && o->x < 0x93 && o->y > 0x85 && o->y < 0xc1 && o->cur != 10 && o->f162 == 0 && o->f170 == 0) {
            o->f162 = 1;
            o->f164 = 1;
            if (o->ent[o->cur].id == 0x1a0) {
                o->f168 = 3;
                o->f160 = data_ov017_0214c4ec[o->ent[o->cur].id - 0x186];
                o->f184 = o->f160;
                o->f186 = 0x221;
            } else if (o->ent[o->cur].id == 0x18a && func_02081f88(data_0213e434 + 0x21dc, 0x86c, -1) != 0) {
                func_02082008(data_0213e434 + 0x21dc, 0x86c, -1);
                o->f184 = 0;
                o->f186 = 0x31d;
            } else if (o->ent[o->cur].id > 0x188) {
                o->f168 = 1;
                o->f160 = data_ov017_0214c4ec[o->ent[o->cur].id - 0x186];
                o->f184 = o->f160;
                o->f186 = func_0208b000(o->ent[o->cur].id)->f8;
            }
            if (o->f16c != 0) {
                if (o->f16c != 0) {
                    ((VO *) o->f16c)->f1();
                }
            }
            o->f15e    = o->ent[o->cur].id;
            o->f16c    = o->ent[o->cur].obj;
            o->f16c->x = Fx32(0x7f000);
            o->f16c->y = Fx32(0xa3000);
            o->f16c->z = Fx32(0x3000);
            func_020168a4(o->f16c, 3);
            o->ent[o->cur].obj = 0;
            Release(o, o->cur);
            o->cur = 10;
            o->f24 = 0;
            func_02016688(o->f148, data_ov017_0214c4a4, 0);
        }
        if (o->f24 != 0) {
            o->f24 = 0;
            if (o->cur != 10) {
                func_ov017_0214a934(o, o->cur);
                func_020d59bc(0x164);
                o->cur = 10;
            }
        }
    }
    func_ov017_0214a354(o, x, y);
    func_ov017_0214b36c(o);
    func_ov017_02149f7c(o);
    if (o->f154 != o->f150) {
        func_02051d90(o->f150, buf);
        func_02050ab4(buf);
        func_02018554(o->f17c, func_02052258(0x1c));
    }
    if (o->f188 <= 0) {
        return;
    }
    o->f188--;
    if (o->f188 > 0) {
        return;
    }
    func_0203cdd4(1);
    o->f180->f4 &= ~1;
}
