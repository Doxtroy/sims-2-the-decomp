/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct E {
    u8 p0[0x48];
    s32 f48;
    u8 p4c[0x10];
    s32 f5c;
    u8 p1[0x17c - 0x60];
} E;
typedef struct C {
    u8 p0[0x8];
    u32 f8;
    u32 fc;
    u8 p10[0xf0 - 0x10];
    u8 fF0[0x10];
    s32 (*f100)(void *);
    u8 p104[0x18];
    s32 f11c;
    u8 p120[0x18];
    volatile u32 f138; // volatile: read buffer size, updated by the background IO
    volatile u32 f13c; // volatile: bytes buffered, updated by the background IO
    u8 p140[0x128];
    s32 f268;
    u8 p26c[0x7c];
    u32 f2e8;
    s32 f2ec;
    E *f2f0;
    u8 p2f4[0x4];
    s32 f2f8;
    u8 p2fc[0x2c];
    s32 f328;
    u8 p32c[0x4];
    s32 f330;
} C;

void lbl_020dbce0(C *, s32);
s32 func_020da994(void);
void func_020ddf34(C *);
void func_020dc318(C *, s32);
void func_020dde08(C *, u32);

void func_020dc1d4(C *c) {
    s32 flag;
    u32 i;
    u32 full;

    flag = 0;
    if (c == 0) {
        return;
    }
    c->f11c = 1;
    c->f2f8 = 0;
    c->f11c = 0;
    for (i = 0; i < c->f2e8; i++) {
        if (c->f2f0[i].f5c != 0) {
            c->f2f0[i].f5c = 0;
            if (c->fc > 1 && (s32) c->fc <= c->f2f0[i].f48) {
                flag = 1;
            }
        }
    }
    if (flag) {
        c->f2ec++;
        lbl_020dbce0(c, 0);
        do {
            full = c->f138 * 29 / 32;
            if (c->f13c >= full) {
                break;
            }
        } while (c->f100(c->fF0) != 0);
        c->f268 = 0;
        c->f328 = 0;
        c->f330 = 0;
        lbl_020dbce0(c, 1);
    }
    c->f11c = 1;
    if (c->f2e8 != 0) {
        func_020ddf34(c);
    }
    func_020dc318(c, func_020da994());
    func_020dde08(c, c->fc >= c->f8 ? 1 : c->fc + 1);
    c->f11c = 0;
}
