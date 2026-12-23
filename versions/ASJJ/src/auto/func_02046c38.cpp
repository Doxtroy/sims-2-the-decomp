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

extern const u32 data_0211e138[50];
extern u32 data_027e0004;
extern s32 data_021392cc;
extern u8 data_0212f4c4;
extern u8 data_02131460;
extern u8 data_02132340;
extern u8 data_ov007_021499a4;
extern u8 data_0213485c;
extern u8 data_0213487c;
extern u8 data_ov006_0214a5c8;
extern u8 data_021318d4;
extern u8 data_02131b2c;
extern u8 data_02131b4c;
extern u8 data_021322e0;
extern u8 data_02134af0;
extern u8 data_ov008_0214aae4;
extern u8 data_ov003_021504b4;
extern u8 data_ov018_0214b3dc;
extern u8 data_ov017_0214c178;
extern u8 data_02131498;
extern u8 data_ov001_0214ac48;
extern u8 data_ov001_0214ac70;
extern u8 data_ov001_0214ac7c;
extern u8 data_ov001_0214aca4;
extern u8 data_ov001_0214ace4;
extern u8 data_ov001_0214ad0c;
extern u8 data_ov001_0214acb0;
extern u8 data_ov001_0214acd8;
extern u8 data_02134c94;
extern u8 data_ov002_0214bcb4;
extern u8 data_02131910;
extern u8 data_ov014_0214b0c4;
extern u8 data_ov004_0214a284;
extern u8 data_021349b4;
extern u8 data_02131570;
extern u8 data_ov012_0214a4dc;
extern u8 data_021316f0;
extern u8 data_02132e70;
extern u8 data_021315b0;

s32 func_020ffad4(u32, u32);
s32 func_020ffb28(u32, u32);
void func_020fcae8(void);
s32 func_02103c48(void);
void func_020fcad0(void);
void func_0203e3d4(void);
u8 *func_020468a0(s32 size, s32 a, s32 b);
u8 *func_020cba1c(u8 *, s32, s32, s32);
void func_020724bc(u8 *);
u8 *func_ov009_0214a0a8(u8 *);
u8 *func_0205df14(u8 *, s32, s32, s32);
void func_02046b38(u8 *, s32, s32, s32, s32);
void *func_0205360c(u8 *, s32, s32);
void func_02047bbc(u8 *, s32);
u8 *func_0200a724(u8 *, s32, s32, s32);
u8 *func_ov006_0214a504(u8 *, s32);
u8 *func_ov015_0214a1a4(u8 *, s32, s32, s32);
void *func_02046ae0(u8 *, s32);
u8 *func_020ab380(u8 *, s32, s32, s32);
u8 *func_020ad714(u8 *, s32, s32, s32);
u8 *func_ov003_0214b398(u8 *, s32, s32, s32);
void func_02047bac(u8 *);
void func_02047ba8(u8 *);
void func_0201538c(u8 *);
void func_02015358(u8 *);
u8 *func_ov001_0214aba4(u8 *, s32, s32, s32);
u8 *func_ov011_02149ab4(u8 *, s32, s32, s32);
u8 *func_ov005_0214a36c(u8 *, s32, s32, s32);
u8 *func_ov000_0214e370(u8 *);
u8 *func_ov010_02152118(u8 *, s32, s32, s32);
u8 *func_ov010_021525e4(u8 *, s32, s32, s32);
u8 *func_0205560c(u8 *, s32, s32, s32);
u8 *func_020cffd0(u8 *, s32, s32, s32);
}

static inline void Init(u8 *p, s32 id, s32 a, s32 b, s32 c) {
    Obj *o = (Obj *) p;
    o->vt  = &data_0212f4c4;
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
    return func_020468a0(size, a, b);
}

struct E36 {
    u8 d[0x1c];
    E36() {}
};

struct M36 {
    Obj base;
    M36() {
        Init((u8 *) this, 36, 0, 0, 0);
        base.vt = &data_ov017_0214c178;
    }
};

struct S36 : M36 {
    u8 pad[4];
    E36 arr[10];
    u8 rest[0x54];
    S36() {}
};

extern "C" u8 *func_02046c38(u8 *self, s32 type, s32 a, s32 b, s32 c) {
    u32 v;
    s32 r;
    u8 *p;

    v = data_0211e138[type];
    p = 0;
    if (*(s32 *) (self + 0xe34) != v && *(s32 *) (self + 0xe34) != -1) {
        func_020ffad4(0, *(s32 *) (self + 0xe34));
    }
    *(s32 *) (self + 0xe34) = v;
    if (*(s32 *) (self + 0xe34) != -1) {
        func_020ffb28(0, *(s32 *) (self + 0xe34));
        if (data_027e0004 & 0x40000000) {
            func_020fcae8();
            r = func_02103c48();
            func_020fcad0();
            if (r != data_021392cc) {
                func_0203e3d4();
                for (;;) {
                }
            }
        }
    }
    switch (type) {
        case 0:
            p = func_020468a0(0x24, 3, 4);
            if (p != 0) {
                Init(p, 0, 0, 0, 0);
                *(void **) p = &data_02131460;
            }
            break;
        case 30:
            p = func_020468a0(0x8c, 3, 4);
            if (p != 0) {
                p = func_020cba1c(p, a, b, c);
            }
            break;
        case 2:
            p = func_020468a0(0x54, 3, 4);
            if (p != 0) {
                Init(p, 2, a, b, c);
                *(void **) p = &data_02132340;
                func_020724bc(p + 0x24);
            }
            break;
        case 3:
            p = func_020468a0(0x24, 3, 4);
            if (p != 0) {
                Init(p, 3, a, b, c);
                *(void **) p = &data_ov007_021499a4;
            }
            break;
        case 4:
            p = func_020468a0(0xe4, 3, 4);
            if (p != 0) {
                p = func_ov009_0214a0a8(p);
            }
            break;
        case 8:
            p = func_020468a0(0x874, 3, 4);
            if (p != 0) {
                p = func_0205df14(p, a, b, c);
            }
            break;
        case 11:
            p = func_020468a0(0xce8, 3, 4);
            if (p != 0) {
                func_02046b38(p, 11, a, b, c);
                func_0205360c(p + 0x24, 1, 0);
                *(void **) p          = &data_0213485c;
                *(void **) (p + 0x24) = &data_0213487c;
                func_02047bbc(p + 0x48, 4);
                func_02047bbc(p + 0x650, 4);
            }
            break;
        case 24:
            p = func_020468a0(0x4c, 3, 4);
            if (p != 0) {
                Init(p, 24, a, b, c);
                *(void **) p = &data_ov006_0214a5c8;
            }
            break;
        case 46:
            p = func_020468a0(0x24, 3, 4);
            if (p != 0) {
                Init(p, 46, a, b, c);
                *(void **) p = &data_021318d4;
            }
            break;
        case 16:
            p = func_020468a0(0x3e8, 3, 4);
            if (p != 0) {
                p = func_0200a724(p, a, b, c);
            }
            break;
        case 12:
            p = func_020468a0(0x114, 3, 4);
            if (p != 0) {
                Init(p, 12, a, b, c);
                func_0205360c(p + 0x24, 1, 0);
                *(void **) p          = &data_02131b2c;
                *(void **) (p + 0x24) = &data_02131b4c;
            }
            break;
        case 13:
            p = func_020468a0(0x54, 3, 4);
            if (p != 0) {
                p = func_ov006_0214a504(p, a);
            }
            break;
        case 14:
            p = func_020468a0(0x44, 3, 4);
            if (p != 0) {
                p = func_ov015_0214a1a4(p, a, b, c);
            }
            break;
        case 15:
            p = func_020468a0(0x30, 3, 4);
            if (p != 0) {
                Init(p, 15, a, b, c);
                *(void **) p = &data_021322e0;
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
            p = func_020468a0(0x3c, 3, 4);
            if (p != 0) {
                Init(p, 31, a, b, c);
                *(void **) p = &data_02134af0;
                func_02046ae0(p + 0x24, 15);
            }
            break;
        case 18:
            p = func_020468a0(0xa70, 3, 4);
            if (p != 0) {
                p = func_020ab380(p, a, b, c);
            }
            break;
        case 19:
            p = func_020468a0(0x14c, 3, 4);
            if (p != 0) {
                p = func_020ad714(p, a, b, c);
            }
            break;
        case 17:
            p = func_020468a0(0xe8, 3, 4);
            if (p != 0) {
                Init(p, 17, a, b, c);
                *(void **) p = &data_ov008_0214aae4;
            }
            break;
        case 9:
            p = func_020468a0(0x24, 3, 4);
            if (p != 0) {
                Init(p, 9, 0, 0, 0);
                *(void **) p = &data_ov003_021504b4;
            }
            break;
        case 10:
            p = func_020468a0(0x84, 3, 4);
            if (p != 0) {
                p = func_ov003_0214b398(p, a, b, c);
            }
            break;
        case 35:
            p = func_020468a0(0x90, 3, 4);
            if (p != 0) {
                Init(p, 35, 0, 0, 0);
                *(void **) p = &data_ov018_0214b3dc;
            }
            break;
        case 36:
            p = (u8 *) new(3, 4) S36;
            break;
        case 25:
            p = func_020468a0(0x78, 3, 4);
            if (p != 0) {
                Init(p, 25, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131498;
                *(void **) p          = &data_ov001_0214ac48;
                *(void **) (p + 0x24) = &data_ov001_0214ac70;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214ac7c;
                *(void **) (p + 0x24) = &data_ov001_0214aca4;
            }
            break;
        case 26:
            p = func_020468a0(0x78, 3, 4);
            if (p != 0) {
                Init(p, 26, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131498;
                *(void **) p          = &data_ov001_0214ac48;
                *(void **) (p + 0x24) = &data_ov001_0214ac70;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214ace4;
                *(void **) (p + 0x24) = &data_ov001_0214ad0c;
            }
            break;
        case 27:
            p = func_020468a0(0x78, 3, 4);
            if (p != 0) {
                Init(p, 27, 0, 0, 0);
                *(void **) (p + 0x24) = &data_02131498;
                *(void **) p          = &data_ov001_0214ac48;
                *(void **) (p + 0x24) = &data_ov001_0214ac70;
                *(s32 *) (p + 0x48)   = 0x80000000;
                *(s32 *) (p + 0x4c)   = 0x80000000;
                *(void **) p          = &data_ov001_0214acb0;
                *(void **) (p + 0x24) = &data_ov001_0214acd8;
            }
            break;
        case 20:
            p = func_020468a0(0x148, 3, 4);
            if (p != 0) {
                func_02046b38(p, 20, a, b, c);
                *(void **) p = &data_02134c94;
                func_02047bac(p + 0x48);
                func_02047bac(p + 0x50);
                func_02047ba8(p + 0x68);
                func_0201538c(p + 0x70);
                func_0201538c(p + 0x7c);
                func_02015358(p + 0x88);
                func_02015358(p + 0x94);
                func_02047ba8(p + 0xa0);
            }
            break;
        case 32:
            p = func_020468a0(0xd8, 3, 4);
            if (p != 0) {
                p = func_ov001_0214aba4(p, a, b, c);
            }
            break;
        case 33:
            p = func_020468a0(0x30, 3, 4);
            if (p != 0) {
                p = func_ov011_02149ab4(p, a, b, c);
            }
            break;
        case 34:
            p = func_020468a0(0x78, 3, 4);
            if (p != 0) {
                p = func_ov005_0214a36c(p, a, b, c);
            }
            break;
        case 21:
            p = func_020468a0(0xca40, 3, 4);
            if (p != 0) {
                p = func_ov000_0214e370(p);
            }
            break;
        case 22:
            p = func_020468a0(0x22c, 3, 4);
            if (p != 0) {
                p = func_ov010_02152118(p, a, b, c);
            }
            break;
        case 23:
            p = func_020468a0(0x28, 3, 4);
            if (p != 0) {
                p = func_ov010_021525e4(p, a, b, c);
            }
            break;
        case 37:
            p = func_020468a0(0x270, 3, 4);
            if (p != 0) {
                Init(p, 35, a, b, c);
                *(void **) p         = &data_ov002_0214bcb4;
                *(s32 *) (p + 0x260) = a;
            }
            break;
        case 38:
            p = func_020468a0(0x30, 3, 4);
            if (p != 0) {
                Init(p, 38, a, b, c);
                *(void **) p        = &data_02131910;
                *(s32 *) (p + 0x24) = a;
                *(s32 *) (p + 0x28) = b;
                *(s32 *) (p + 0x2c) = c;
            }
            break;
        case 39:
            p = func_020468a0(0x48, 3, 4);
            if (p != 0) {
                Init(p, 39, a, b, c);
                *(void **) p = &data_ov014_0214b0c4;
            }
            break;
        case 41:
            p = func_020468a0(0x48, 3, 4);
            if (p != 0) {
                Init(p, 41, a, b, c);
                *(void **) p = &data_ov004_0214a284;
                p[0x26]      = a;
                p[0x25]      = b;
            }
            break;
        case 42:
            p = func_020468a0(0x64, 3, 4);
            if (p != 0) {
                Init(p, 42, a, b, c);
                *(void **) p = &data_021349b4;
            }
            break;
        case 43:
            p = func_020468a0(0x30, 3, 4);
            if (p != 0) {
                Init(p, 43, a, b, c);
                *(void **) p        = &data_02131570;
                p[0x28]             = a;
                *(s16 *) (p + 0x26) = b;
                *(s16 *) (p + 0x24) = *(s16 *) (p + 0x26);
                p[0x29]             = c;
            }
            break;
        case 44:
            p = func_020468a0(0x38, 3, 4);
            if (p != 0) {
                Init(p, 44, a, b, c);
                *(void **) p        = &data_ov012_0214a4dc;
                *(s16 *) (p + 0x30) = a;
                p[0x25]             = 0;
                *(s32 *) (p + 0x28) = 0;
                *(s32 *) (p + 0x2c) = 0;
            }
            break;
        case 45:
            p = func_020468a0(0x28, 3, 4);
            if (p != 0) {
                p = func_0205560c(p, a, b, c);
            }
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 28:
        case 47:
            p = func_020468a0(0x54, 3, 4);
            if (p != 0) {
                Init(p, 28, a, b, c);
                *(void **) p        = &data_021316f0;
                p[0x24]             = 1;
                *(s32 *) (p + 0x28) = 0;
            }
            break;
        case 40:
            p = func_020468a0(0x74, 3, 4);
            if (p != 0) {
                Init(p, 40, a, b, c);
                *(void **) p = &data_02132e70;
            }
            break;
        case 48:
            p = func_020468a0(0xd0, 3, 4);
            if (p != 0) {
                p = func_020cffd0(p, a, b, c);
            }
            break;
        case 49:
            p = func_020468a0(0x30, 3, 4);
            if (p != 0) {
                Init(p, 49, a, b, c);
                *(void **) p = &data_021315b0;
            }
            break;
    }
    return p;
}
