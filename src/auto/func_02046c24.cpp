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

extern const u32 data_0211e64c[50];
extern u32 data_027e0004;
extern s32 data_021397ec;
extern u8 data_0212f9c4;
extern u8 data_02131960;
extern u8 data_02132850;
extern u8 data_ov007_02149e84;
extern u8 data_02134d70;
extern u8 data_02134d90;
extern u8 data_ov005_0214abb8;
extern u8 data_02131de4;
extern u8 data_0213203c;
extern u8 data_0213205c;
extern u8 data_021327f0;
extern u8 data_02135004;
extern u8 data_ov008_0214afc4;
extern u8 data_ov003_02150994;
extern u8 data_ov018_0214b8bc;
extern u8 data_ov017_0214c658;
extern u8 data_02131998;
extern u8 data_ov001_0214b128;
extern u8 data_ov001_0214b150;
extern u8 data_ov001_0214b15c;
extern u8 data_ov001_0214b184;
extern u8 data_ov001_0214b1c4;
extern u8 data_ov001_0214b1ec;
extern u8 data_ov001_0214b190;
extern u8 data_ov001_0214b1b8;
extern u8 data_021351a8;
extern u8 data_ov002_0214c194;
extern u8 data_02131e20;
extern u8 data_ov014_0214b5a4;
extern u8 data_ov004_0214a804;
extern u8 data_02134ec8;
extern u8 data_02131a70;
extern u8 data_ov012_0214a9bc;
extern u8 data_02131bf0;
extern u8 data_02133384;
extern u8 data_02131ab0;

s32 func_020fffe8(u32, u32);
s32 func_0210003c(u32, u32);
void func_020fcffc(void);
s32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);
u8 *func_0204688c(s32 size, s32 a, s32 b);
u8 *func_020cbf30(u8 *, s32, s32, s32);
void func_020724cc(u8 *);
u8 *func_ov009_0214a588(u8 *);
u8 *func_0205ddfc(u8 *, s32, s32, s32);
void func_02046b24(u8 *, s32, s32, s32, s32);
void *func_020533fc(u8 *, s32, s32);
void func_02047ba8(u8 *, s32);
u8 *func_0200a724(u8 *, s32, s32, s32);
u8 *func_ov006_0214a9f0(u8 *, s32);
u8 *func_ov015_0214a694(u8 *, s32, s32, s32);
void *func_02046acc(u8 *, s32);
u8 *func_020ab530(u8 *, s32, s32, s32);
u8 *func_020ad8c4(u8 *, s32, s32, s32);
u8 *func_ov003_0214b878(u8 *, s32, s32, s32);
void func_02047b98(u8 *);
void func_02047b94(u8 *);
void func_02015394(u8 *);
void func_02015360(u8 *);
u8 *func_ov001_0214b088(u8 *, s32, s32, s32);
u8 *func_ov011_02149f94(u8 *, s32, s32, s32);
u8 *func_ov005_0214a84c(u8 *, s32, s32, s32);
u8 *func_ov000_0214e850(u8 *);
u8 *func_ov010_021525f8(u8 *, s32, s32, s32);
u8 *func_ov010_02152ac4(u8 *, s32, s32, s32);
u8 *func_020553fc(u8 *, s32, s32, s32);
u8 *func_020d04e4(u8 *, s32, s32, s32);
}

static inline void Init(u8 *p, s32 id, s32 a, s32 b, s32 c) {
    Obj *o = (Obj *) p;
    o->vt  = &data_0212f9c4;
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
    return func_0204688c(size, a, b);
}

struct E36 {
    u8 d[0x1c];
    E36() {}
};

struct M36 {
    Obj base;
    M36() {
        Init((u8 *) this, 36, 0, 0, 0);
        base.vt = &data_ov017_0214c658;
    }
};

struct S36 : M36 {
    u8 pad[4];
    E36 arr[10];
    u8 rest[0x54];
    S36() {}
};

extern "C" u8 *func_02046c24(u8 *self, s32 type, s32 a, s32 b, s32 c) {
    u32 v;
    s32 r;
    u8 *p;

    v = data_0211e64c[type];
    p = 0;
    if (*(s32 *) (self + 0xe34) != v && *(s32 *) (self + 0xe34) != -1) {
        func_020fffe8(0, *(s32 *) (self + 0xe34));
    }
    *(s32 *) (self + 0xe34) = v;
    if (*(s32 *) (self + 0xe34) != -1) {
        func_0210003c(0, *(s32 *) (self + 0xe34));
        if (data_027e0004 & 0x40000000) {
            func_020fcffc();
            r = func_0210415c();
            func_020fcfe4();
            if (r != data_021397ec) {
                func_0203e3a0();
                for (;;) {
                }
            }
        }
    }
    switch (type) {
        case 0:
            p = func_0204688c(0x24, 3, 4);
            if (p != 0) {
                Init(p, 0, 0, 0, 0);
                *(void **) p = &data_02131960;
            }
            break;
        case 30:
            p = func_0204688c(0x8c, 3, 4);
            if (p != 0) {
                p = func_020cbf30(p, a, b, c);
            }
            break;
        case 2:
            p = func_0204688c(0x54, 3, 4);
            if (p != 0) {
                Init(p, 2, a, b, c);
                *(void **) p = &data_02132850;
                func_020724cc(p + 0x24);
            }
            break;
        case 3:
            p = func_0204688c(0x24, 3, 4);
            if (p != 0) {
                Init(p, 3, a, b, c);
                *(void **) p = &data_ov007_02149e84;
            }
            break;
        case 4:
            p = func_0204688c(0xe4, 3, 4);
            if (p != 0) {
                p = func_ov009_0214a588(p);
            }
            break;
        case 8:
            p = func_0204688c(0x874, 3, 4);
            if (p != 0) {
                p = func_0205ddfc(p, a, b, c);
            }
            break;
        case 11:
            p = func_0204688c(0xce8, 3, 4);
            if (p != 0) {
                func_02046b24(p, 11, a, b, c);
                func_020533fc(p + 0x24, 1, 0);
                *(void **) p          = &data_02134d70;
                *(void **) (p + 0x24) = &data_02134d90;
                func_02047ba8(p + 0x48, 4);
                func_02047ba8(p + 0x650, 4);
            }
            break;
        case 24:
            p = func_0204688c(0x4c, 3, 4);
            if (p != 0) {
                Init(p, 24, a, b, c);
                *(void **) p = &data_ov005_0214abb8;
            }
            break;
        case 46:
            p = func_0204688c(0x24, 3, 4);
            if (p != 0) {
                Init(p, 46, a, b, c);
                *(void **) p = &data_02131de4;
            }
            break;
        case 16:
            p = func_0204688c(0x3e8, 3, 4);
            if (p != 0) {
                p = func_0200a724(p, a, b, c);
            }
            break;
        case 12:
            p = func_0204688c(0x114, 3, 4);
            if (p != 0) {
                Init(p, 12, a, b, c);
                func_020533fc(p + 0x24, 1, 0);
                *(void **) p          = &data_0213203c;
                *(void **) (p + 0x24) = &data_0213205c;
            }
            break;
        case 13:
            p = func_0204688c(0x54, 3, 4);
            if (p != 0) {
                p = func_ov006_0214a9f0(p, a);
            }
            break;
        case 14:
            p = func_0204688c(0x44, 3, 4);
            if (p != 0) {
                p = func_ov015_0214a694(p, a, b, c);
            }
            break;
        case 15:
            p = func_0204688c(0x30, 3, 4);
            if (p != 0) {
                Init(p, 15, a, b, c);
                *(void **) p = &data_021327f0;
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
            p = func_0204688c(0x3c, 3, 4);
            if (p != 0) {
                Init(p, 31, a, b, c);
                *(void **) p = &data_02135004;
                func_02046acc(p + 0x24, 15);
            }
            break;
        case 18:
            p = func_0204688c(0xa70, 3, 4);
            if (p != 0) {
                p = func_020ab530(p, a, b, c);
            }
            break;
        case 19:
            p = func_0204688c(0x13c, 3, 4);
            if (p != 0) {
                p = func_020ad8c4(p, a, b, c);
            }
            break;
        case 17:
            p = func_0204688c(0xe8, 3, 4);
            if (p != 0) {
                Init(p, 17, a, b, c);
                *(void **) p = &data_ov008_0214afc4;
            }
            break;
        case 9:
            p = func_0204688c(0x24, 3, 4);
            if (p != 0) {
                Init(p, 9, 0, 0, 0);
                *(void **) p = &data_ov003_02150994;
            }
            break;
        case 10:
            p = func_0204688c(0x84, 3, 4);
            if (p != 0) {
                p = func_ov003_0214b878(p, a, b, c);
            }
            break;
        case 35:
            p = func_0204688c(0x90, 3, 4);
            if (p != 0) {
                Init(p, 35, 0, 0, 0);
                *(void **) p = &data_ov018_0214b8bc;
            }
            break;
        case 36:
            p = (u8 *) new(3, 4) S36;
            break;
        case 25:
            p = func_0204688c(0x78, 3, 4);
            if (p != 0) {
                Init(p, 25, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131998;
                *(void **) p          = &data_ov001_0214b128;
                *(void **) (p + 0x24) = &data_ov001_0214b150;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b15c;
                *(void **) (p + 0x24) = &data_ov001_0214b184;
            }
            break;
        case 26:
            p = func_0204688c(0x78, 3, 4);
            if (p != 0) {
                Init(p, 26, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131998;
                *(void **) p          = &data_ov001_0214b128;
                *(void **) (p + 0x24) = &data_ov001_0214b150;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b1c4;
                *(void **) (p + 0x24) = &data_ov001_0214b1ec;
            }
            break;
        case 27:
            p = func_0204688c(0x78, 3, 4);
            if (p != 0) {
                Init(p, 27, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131998;
                *(void **) p          = &data_ov001_0214b128;
                *(void **) (p + 0x24) = &data_ov001_0214b150;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214b190;
                *(void **) (p + 0x24) = &data_ov001_0214b1b8;
            }
            break;
        case 20:
            p = func_0204688c(0x148, 3, 4);
            if (p != 0) {
                func_02046b24(p, 20, a, b, c);
                *(void **) p = &data_021351a8;
                func_02047b98(p + 0x48);
                func_02047b98(p + 0x50);
                func_02047b94(p + 0x68);
                func_02015394(p + 0x70);
                func_02015394(p + 0x7c);
                func_02015360(p + 0x88);
                func_02015360(p + 0x94);
                func_02047b94(p + 0xa0);
            }
            break;
        case 32:
            p = func_0204688c(0xd8, 3, 4);
            if (p != 0) {
                p = func_ov001_0214b088(p, a, b, c);
            }
            break;
        case 33:
            p = func_0204688c(0x30, 3, 4);
            if (p != 0) {
                p = func_ov011_02149f94(p, a, b, c);
            }
            break;
        case 34:
            p = func_0204688c(0x78, 3, 4);
            if (p != 0) {
                p = func_ov005_0214a84c(p, a, b, c);
            }
            break;
        case 21:
            p = func_0204688c(0xca40, 3, 4);
            if (p != 0) {
                p = func_ov000_0214e850(p);
            }
            break;
        case 22:
            p = func_0204688c(0x214, 3, 4);
            if (p != 0) {
                p = func_ov010_021525f8(p, a, b, c);
            }
            break;
        case 23:
            p = func_0204688c(0x28, 3, 4);
            if (p != 0) {
                p = func_ov010_02152ac4(p, a, b, c);
            }
            break;
        case 37:
            p = func_0204688c(0x270, 3, 4);
            if (p != 0) {
                Init(p, 35, a, b, c);
                *(void **) p         = &data_ov002_0214c194;
                *(s32 *) (p + 0x260) = a;
            }
            break;
        case 38:
            p = func_0204688c(0x30, 3, 4);
            if (p != 0) {
                Init(p, 38, a, b, c);
                *(void **) p        = &data_02131e20;
                *(s32 *) (p + 0x24) = a;
                *(s32 *) (p + 0x28) = b;
                *(s32 *) (p + 0x2c) = c;
            }
            break;
        case 39:
            p = func_0204688c(0x48, 3, 4);
            if (p != 0) {
                Init(p, 39, a, b, c);
                *(void **) p = &data_ov014_0214b5a4;
            }
            break;
        case 41:
            p = func_0204688c(0x48, 3, 4);
            if (p != 0) {
                Init(p, 41, a, b, c);
                *(void **) p = &data_ov004_0214a804;
                p[0x26]      = a;
                p[0x25]      = b;
            }
            break;
        case 42:
            p = func_0204688c(0x64, 3, 4);
            if (p != 0) {
                Init(p, 42, a, b, c);
                *(void **) p = &data_02134ec8;
            }
            break;
        case 43:
            p = func_0204688c(0x30, 3, 4);
            if (p != 0) {
                Init(p, 43, a, b, c);
                *(void **) p        = &data_02131a70;
                p[0x28]             = a;
                *(s16 *) (p + 0x26) = b;
                *(s16 *) (p + 0x24) = *(s16 *) (p + 0x26);
                p[0x29]             = c;
            }
            break;
        case 44:
            p = func_0204688c(0x38, 3, 4);
            if (p != 0) {
                Init(p, 44, a, b, c);
                *(void **) p        = &data_ov012_0214a9bc;
                *(s16 *) (p + 0x30) = a;
                p[0x25]             = 0;
                *(s32 *) (p + 0x28) = 0;
                *(s32 *) (p + 0x2c) = 0;
            }
            break;
        case 45:
            p = func_0204688c(0x28, 3, 4);
            if (p != 0) {
                p = func_020553fc(p, a, b, c);
            }
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 28:
        case 47:
            p = func_0204688c(0x54, 3, 4);
            if (p != 0) {
                Init(p, 28, a, b, c);
                *(void **) p        = &data_02131bf0;
                p[0x24]             = 1;
                *(s32 *) (p + 0x28) = 0;
            }
            break;
        case 40:
            p = func_0204688c(0x74, 3, 4);
            if (p != 0) {
                Init(p, 40, a, b, c);
                *(void **) p = &data_02133384;
            }
            break;
        case 48:
            p = func_0204688c(0xd0, 3, 4);
            if (p != 0) {
                p = func_020d04e4(p, a, b, c);
            }
            break;
        case 49:
            p = func_0204688c(0x30, 3, 4);
            if (p != 0) {
                Init(p, 49, a, b, c);
                *(void **) p = &data_02131ab0;
            }
            break;
    }
    return p;
}
