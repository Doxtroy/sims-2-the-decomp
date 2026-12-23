/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned long size_t;

extern "C" {

typedef struct Obj {
    void *vt;
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
} Obj;

extern const u32 data_0211e510[50];
extern u32 data_027e0004;
extern s32 data_021396ac;
extern u8 data_0212f884;
extern u8 data_02131820;
extern u8 data_02132710;
extern u8 data_ov007_02149d44;
extern u8 data_02134c30;
extern u8 data_02134c50;
extern u8 data_ov005_0214aa78;
extern u8 data_02131ca4;
extern u8 data_02131efc;
extern u8 data_02131f1c;
extern u8 data_021326b0;
extern u8 data_02134ec4;
extern u8 data_ov008_0214ae84;
extern u8 data_ov003_02150854;
extern u8 data_ov018_0214b77c;
extern u8 data_ov017_0214c518;
extern u8 data_02131858;
extern u8 data_ov001_0214afe8;
extern u8 data_ov001_0214b010;
extern u8 data_ov001_0214b01c;
extern u8 data_ov001_0214b044;
extern u8 data_ov001_0214b084;
extern u8 data_ov001_0214b0ac;
extern u8 data_ov001_0214b050;
extern u8 data_ov001_0214b078;
extern u8 data_02135068;
extern u8 data_ov002_0214c054;
extern u8 data_02131ce0;
extern u8 data_ov014_0214b464;
extern u8 data_ov004_0214a6c4;
extern u8 data_02134d88;
extern u8 data_02131930;
extern u8 data_ov012_0214a87c;
extern u8 data_02131ab0;
extern u8 data_02133244;
extern u8 data_02131970;

s32 func_020ffeac(u32, u32);
s32 func_020fff00(u32, u32);
void func_020fcec0(void);
s32 func_02104020(void);
void func_020fcea8(void);
void func_0203e328(void);
u8 *func_02046814(s32 size, s32 a, s32 b);
u8 *func_020cbdf4(u8 *, s32, s32, s32);
void func_02072454(u8 *);
u8 *func_ov009_0214a448(u8 *);
u8 *func_0205dd84(u8 *, s32, s32, s32);
void func_02046aac(u8 *, s32, s32, s32, s32);
void *func_02053384(u8 *, s32, s32);
void func_02047b30(u8 *, s32);
u8 *func_0200a724(u8 *, s32, s32, s32);
u8 *func_ov006_0214a8b0(u8 *, s32);
u8 *func_ov015_0214a554(u8 *, s32, s32, s32);
void *func_02046a54(u8 *, s32);
u8 *func_020ab468(u8 *, s32, s32, s32);
u8 *func_020ad7fc(u8 *, s32, s32, s32);
u8 *func_ov003_0214b738(u8 *, s32, s32, s32);
void func_02047b20(u8 *);
void func_02047b1c(u8 *);
void func_02015394(u8 *);
void func_02015360(u8 *);
u8 *func_ov001_0214af48(u8 *, s32, s32, s32);
u8 *func_ov011_02149e54(u8 *, s32, s32, s32);
u8 *func_ov005_0214a70c(u8 *, s32, s32, s32);
u8 *func_ov000_0214e710(u8 *);
u8 *func_ov010_021524b8(u8 *, s32, s32, s32);
u8 *func_ov010_02152984(u8 *, s32, s32, s32);
u8 *func_02055384(u8 *, s32, s32, s32);
u8 *func_020d03a8(u8 *, s32, s32, s32);
}

static inline void Init(u8 *p, s32 id, s32 a, s32 b, s32 c) {
    Obj *o = (Obj *) p;
    o->vt  = &data_0212f884;
    o->id  = id;
    o->a   = a;
    o->b   = b;
    o->c   = c;
    o->f14 = 0;
    o->f18 = 0;
    o->f1c = 0;
    o->f20 = 0;
}

inline void *operator new(size_t size, s32 a, s32 b) {
    return func_02046814(size, a, b);
}

struct E36 {
    u8 d[0x1c];
    E36() {}
};

struct M36 {
    Obj base;
    M36() {
        Init((u8 *) this, 36, 0, 0, 0);
        base.vt = &data_ov017_0214c518;
    }
};

struct S36 : M36 {
    u8 pad[4];
    E36 arr[10];
    u8 rest[0x54];
    S36() {}
};

extern "C" u8 *func_02046bac(u8 *self, s32 type, s32 a, s32 b, s32 c) {
    u32 v;
    s32 r;
    u8 *p;

    v = data_0211e510[type];
    p = 0;
    if (*(s32 *) (self + 0xe34) != v && *(s32 *) (self + 0xe34) != -1) {
        func_020ffeac(0, *(s32 *) (self + 0xe34));
    }
    *(s32 *) (self + 0xe34) = v;
    if (*(s32 *) (self + 0xe34) != -1) {
        func_020fff00(0, *(s32 *) (self + 0xe34));
        if (data_027e0004 & 0x40000000) {
            func_020fcec0();
            r = func_02104020();
            func_020fcea8();
            if (r != data_021396ac) {
                func_0203e328();
                for (;;) {
                }
            }
        }
    }
    switch (type) {
        case 0:
            p = func_02046814(0x24, 3, 4);
            if (p != 0) {
                Init(p, 0, 0, 0, 0);
                *(void **) p = &data_02131820;
            }
            break;
        case 30:
            p = func_02046814(0x8c, 3, 4);
            if (p != 0) {
                p = func_020cbdf4(p, a, b, c);
            }
            break;
        case 2:
            p = func_02046814(0x54, 3, 4);
            if (p != 0) {
                Init(p, 2, a, b, c);
                *(void **) p = &data_02132710;
                func_02072454(p + 0x24);
            }
            break;
        case 3:
            p = func_02046814(0x24, 3, 4);
            if (p != 0) {
                Init(p, 3, a, b, c);
                *(void **) p = &data_ov007_02149d44;
            }
            break;
        case 4:
            p = func_02046814(0xe4, 3, 4);
            if (p != 0) {
                p = func_ov009_0214a448(p);
            }
            break;
        case 8:
            p = func_02046814(0x874, 3, 4);
            if (p != 0) {
                p = func_0205dd84(p, a, b, c);
            }
            break;
        case 11:
            p = func_02046814(0xce8, 3, 4);
            if (p != 0) {
                func_02046aac(p, 11, a, b, c);
                func_02053384(p + 0x24, 1, 0);
                *(void **) p          = &data_02134c30;
                *(void **) (p + 0x24) = &data_02134c50;
                func_02047b30(p + 0x48, 4);
                func_02047b30(p + 0x650, 4);
            }
            break;
        case 24:
            p = func_02046814(0x4c, 3, 4);
            if (p != 0) {
                Init(p, 24, a, b, c);
                *(void **) p = &data_ov005_0214aa78;
            }
            break;
        case 46:
            p = func_02046814(0x24, 3, 4);
            if (p != 0) {
                Init(p, 46, a, b, c);
                *(void **) p = &data_02131ca4;
            }
            break;
        case 16:
            p = func_02046814(0x3e8, 3, 4);
            if (p != 0) {
                p = func_0200a724(p, a, b, c);
            }
            break;
        case 12:
            p = func_02046814(0x114, 3, 4);
            if (p != 0) {
                Init(p, 12, a, b, c);
                func_02053384(p + 0x24, 1, 0);
                *(void **) p          = &data_02131efc;
                *(void **) (p + 0x24) = &data_02131f1c;
            }
            break;
        case 13:
            p = func_02046814(0x54, 3, 4);
            if (p != 0) {
                p = func_ov006_0214a8b0(p, a);
            }
            break;
        case 14:
            p = func_02046814(0x44, 3, 4);
            if (p != 0) {
                p = func_ov015_0214a554(p, a, b, c);
            }
            break;
        case 15:
            p = func_02046814(0x30, 3, 4);
            if (p != 0) {
                Init(p, 15, a, b, c);
                *(void **) p = &data_021326b0;
                if (a != 0) {
                    *(s32 *) (p + 0x28) = a;
                } else {
                    *(s32 *) (p + 0x28) = 0;
                }
                if (b != 0) {
                    *(s32 *) (p + 0x24) = b;
                } else {
                    *(s32 *) (p + 0x24) = 0;
                }
                p[0x2c] = 0;
            }
            break;
        case 31:
            p = func_02046814(0x3c, 3, 4);
            if (p != 0) {
                Init(p, 31, a, b, c);
                *(void **) p = &data_02134ec4;
                func_02046a54(p + 0x24, 15);
            }
            break;
        case 18:
            p = func_02046814(0xa70, 3, 4);
            if (p != 0) {
                p = func_020ab468(p, a, b, c);
            }
            break;
        case 19:
            p = func_02046814(0x13c, 3, 4);
            if (p != 0) {
                p = func_020ad7fc(p, a, b, c);
            }
            break;
        case 17:
            p = func_02046814(0xe8, 3, 4);
            if (p != 0) {
                Init(p, 17, a, b, c);
                *(void **) p = &data_ov008_0214ae84;
            }
            break;
        case 9:
            p = func_02046814(0x24, 3, 4);
            if (p != 0) {
                Init(p, 9, 0, 0, 0);
                *(void **) p = &data_ov003_02150854;
            }
            break;
        case 10:
            p = func_02046814(0x84, 3, 4);
            if (p != 0) {
                p = func_ov003_0214b738(p, a, b, c);
            }
            break;
        case 35:
            p = func_02046814(0x90, 3, 4);
            if (p != 0) {
                Init(p, 35, 0, 0, 0);
                *(void **) p = &data_ov018_0214b77c;
            }
            break;
        case 36:
            p = (u8 *) new(3, 4) S36;
            break;
        case 25:
            p = func_02046814(0x78, 3, 4);
            if (p != 0) {
                Init(p, 25, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b01c;
                *(void **) (p + 0x24) = &data_ov001_0214b044;
            }
            break;
        case 26:
            p = func_02046814(0x78, 3, 4);
            if (p != 0) {
                Init(p, 26, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b084;
                *(void **) (p + 0x24) = &data_ov001_0214b0ac;
            }
            break;
        case 27:
            p = func_02046814(0x78, 3, 4);
            if (p != 0) {
                Init(p, 27, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131858;
                *(void **) p          = &data_ov001_0214afe8;
                *(void **) (p + 0x24) = &data_ov001_0214b010;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b050;
                *(void **) (p + 0x24) = &data_ov001_0214b078;
            }
            break;
        case 20:
            p = func_02046814(0x148, 3, 4);
            if (p != 0) {
                func_02046aac(p, 20, a, b, c);
                *(void **) p = &data_02135068;
                func_02047b20(p + 0x48);
                func_02047b20(p + 0x50);
                func_02047b1c(p + 0x68);
                func_02015394(p + 0x70);
                func_02015394(p + 0x7c);
                func_02015360(p + 0x88);
                func_02015360(p + 0x94);
                func_02047b1c(p + 0xa0);
            }
            break;
        case 32:
            p = func_02046814(0xd8, 3, 4);
            if (p != 0) {
                p = func_ov001_0214af48(p, a, b, c);
            }
            break;
        case 33:
            p = func_02046814(0x30, 3, 4);
            if (p != 0) {
                p = func_ov011_02149e54(p, a, b, c);
            }
            break;
        case 34:
            p = func_02046814(0x78, 3, 4);
            if (p != 0) {
                p = func_ov005_0214a70c(p, a, b, c);
            }
            break;
        case 21:
            p = func_02046814(0xca40, 3, 4);
            if (p != 0) {
                p = func_ov000_0214e710(p);
            }
            break;
        case 22:
            p = func_02046814(0x214, 3, 4);
            if (p != 0) {
                p = func_ov010_021524b8(p, a, b, c);
            }
            break;
        case 23:
            p = func_02046814(0x28, 3, 4);
            if (p != 0) {
                p = func_ov010_02152984(p, a, b, c);
            }
            break;
        case 37:
            p = func_02046814(0x270, 3, 4);
            if (p != 0) {
                Init(p, 35, a, b, c);
                *(void **) p         = &data_ov002_0214c054;
                *(s32 *) (p + 0x260) = a;
            }
            break;
        case 38:
            p = func_02046814(0x30, 3, 4);
            if (p != 0) {
                Init(p, 38, a, b, c);
                *(void **) p        = &data_02131ce0;
                *(s32 *) (p + 0x24) = a;
                *(s32 *) (p + 0x28) = b;
                *(s32 *) (p + 0x2c) = c;
            }
            break;
        case 39:
            p = func_02046814(0x48, 3, 4);
            if (p != 0) {
                Init(p, 39, a, b, c);
                *(void **) p = &data_ov014_0214b464;
            }
            break;
        case 41:
            p = func_02046814(0x48, 3, 4);
            if (p != 0) {
                Init(p, 41, a, b, c);
                *(void **) p = &data_ov004_0214a6c4;
                p[0x26]      = a;
                p[0x25]      = b;
            }
            break;
        case 42:
            p = func_02046814(0x64, 3, 4);
            if (p != 0) {
                Init(p, 42, a, b, c);
                *(void **) p = &data_02134d88;
            }
            break;
        case 43:
            p = func_02046814(0x30, 3, 4);
            if (p != 0) {
                Init(p, 43, a, b, c);
                *(void **) p        = &data_02131930;
                p[0x28]             = a;
                *(s16 *) (p + 0x26) = b;
                *(s16 *) (p + 0x24) = *(s16 *) (p + 0x26);
                p[0x29]             = c;
            }
            break;
        case 44:
            p = func_02046814(0x38, 3, 4);
            if (p != 0) {
                Init(p, 44, a, b, c);
                *(void **) p        = &data_ov012_0214a87c;
                *(s16 *) (p + 0x30) = a;
                p[0x25]             = 0;
                *(s32 *) (p + 0x28) = 0;
                *(s32 *) (p + 0x2c) = 0;
            }
            break;
        case 45:
            p = func_02046814(0x28, 3, 4);
            if (p != 0) {
                p = func_02055384(p, a, b, c);
            }
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 28:
        case 47:
            p = func_02046814(0x54, 3, 4);
            if (p != 0) {
                Init(p, 28, a, b, c);
                *(void **) p        = &data_02131ab0;
                p[0x24]             = 1;
                *(s32 *) (p + 0x28) = 0;
            }
            break;
        case 40:
            p = func_02046814(0x74, 3, 4);
            if (p != 0) {
                Init(p, 40, a, b, c);
                *(void **) p = &data_02133244;
            }
            break;
        case 48:
            p = func_02046814(0xd0, 3, 4);
            if (p != 0) {
                p = func_020d03a8(p, a, b, c);
            }
            break;
        case 49:
            p = func_02046814(0x30, 3, 4);
            if (p != 0) {
                Init(p, 49, a, b, c);
                *(void **) p = &data_02131970;
            }
            break;
    }
    return p;
}
