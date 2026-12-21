/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 func_0209b3e0(s32, s32, s32);
s32 func_0209b380(s32, s32);
s32 func_0204cbb4(s32, s32);
void func_0209b190(s32, s32 *);
u8 *func_0204688c(s32, s32, s32);
u8 *func_02014c30(u8 *, s32);
void func_020873e4(s32, u8 *);
u8 *func_02086e18(s32, u8 *, s32, s32, s32, s32, s32);
void func_0200c5d8(void *);
s32 func_0200b8ac(void *);
extern s32 data_0213e580;
}

struct Q {
    virtual s32 f0(s32);
};

struct M {
    virtual void f0();
    virtual void f1();
};

static inline s32 Ne(s32 *p, u8 *m, u8 *F) {
    if (p[0] != (*(s32 *) (F + 0x18) = *(s32 *) (m + 0x78)) || p[1] != (*(s32 *) (F + 0x1c) = *(s32 *) (m + 0x7c)) ||
        p[2] != (*(s32 *) (F + 0x20) = *(s32 *) (m + 0x80))) {
        return 1;
    }
    return 0;
}

extern "C" void func_02082268(s32 *pos, s32 flag) {
    u8 F[0x50];
    s32 kind;
    s32 obj;
    s32 tries;
    u8 *hit;
    u8 *mem;
    s32 r;
    s32 v;

    kind = 0;
    if (flag != 0) {
        kind = 0x11;
    }
    if (func_0209b3e0(data_0213e580, kind, 0) == 0) {
        return;
    }
    obj = func_0209b3e0(data_0213e580, kind, (u8) func_0204cbb4(0, (u8) (func_0209b380(data_0213e580, kind) - 1)));
    func_0209b190(obj, pos);
    mem = func_0204688c(0x214, 3, 4);
    if (mem != NULL) {
        mem = func_02014c30(mem, 0x101);
    }
    tries = 5;
    do {
        func_0209b190(obj, pos);
        if (Ne(pos, mem, F)) {
            v                     = pos[0];
            *(s32 *) (F + 0x24)   = v;
            *(s32 *) (mem + 0x78) = v;
            v                     = pos[1];
            *(s32 *) (F + 0x28)   = v;
            *(s32 *) (mem + 0x7c) = v;
            v                     = pos[2];
            *(s32 *) (F + 0x2c)   = v;
            *(s32 *) (mem + 0x80) = v;
            *(u8 *) (mem + 0xdc)  = 1;
        }
        func_020873e4(data_0213e580, mem);
        *(s32 *) (F + 0x0) = 0x384000;
        hit                = func_02086e18(data_0213e580, mem, -1, -1, 0x384000, -1, 1);
        if (hit == NULL) {
            break;
        }
        func_0200c5d8(F + 0x30);
        v                   = pos[0];
        *(s32 *) (F + 0xc)  = v;
        *(s32 *) (F + 0x34) = v;
        v                   = pos[1];
        *(s32 *) (F + 0x10) = v;
        *(s32 *) (F + 0x38) = v;
        v                   = pos[2];
        *(s32 *) (F + 0x14) = v;
        *(s32 *) (F + 0x3c) = v;
        *(u8 *) (F + 0x44)  = 0;
        *(u8 *) (F + 0x42)  = 1;
        *(s32 *) (F + 0x4)  = 0x4000;
        *(s32 *) (F + 0x8)  = 0x4000;
        *(s32 *) (F + 0x48) = 0x4000;
        r                   = func_0200b8ac(hit + 0x24);
        if (r != 0) {
            if (((Q *) (F + 0x30))->f0(r) == 0) {
                break;
            }
        }
    } while (--tries > 0);
    *(u32 *) (mem + 4) &= ~1;
    if (mem != NULL) {
        ((M *) mem)->f1();
    }
}
