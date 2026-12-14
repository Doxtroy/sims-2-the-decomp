/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dc120Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the producer side (func_020dbdb8)
    volatile s32 unk_40;
    // volatile: stream read position, reread right after the store
    volatile s32 unk_44;
} Func020dc120Sub;

typedef struct Func020dc120Obj {
    u8 unk_00[0x20];
    s32 unk_20;
    u8 unk_24[0x1C];
    // volatile: ring size, reread for the clamp
    volatile u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u8 unk_4C[8];
    Func020dc120Sub unk_54;
    u8 unk_9C[0x14];
    // volatile: user file handle, reread on every use (see func_020dbb68)
    void *volatile unk_B0;
    // volatile: file base offset, set by func_020dba28
    volatile s32 unk_B4;
    // volatile: stream length, set by func_020dbd5c from another context
    volatile s32 unk_B8;
} Func020dc120Obj;

void func_020ff758(void *, s32, s32);
s32 func_020ff7c4(void *, s32, s32);

s32 func_020dc120(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Func020dc120Obj *o = (Func020dc120Obj *) arg0;
    s32 r;
    u32 d;
    Func020dc120Sub *s;

    if (arg1 != -1 && o->unk_54.unk_40 != arg1) {
        func_020ff758(o->unk_B0 != 0 ? o->unk_B0 : &o->unk_54, arg1 + o->unk_B4, 0);
        o->unk_54.unk_40 = arg1;
    }
    r = func_020ff7c4(o->unk_B0 != 0 ? o->unk_B0 : &o->unk_54, arg2, arg3);
    if (r != arg3) {
        o->unk_20 = 1;
    }
    s = (Func020dc120Sub *) (void *) &o->unk_54;
    s->unk_40 += r;
    o->unk_54.unk_44 = o->unk_54.unk_40;
    d                = o->unk_B8 - o->unk_54.unk_44;
    if (d >= o->unk_40) {
        d = o->unk_40;
    }
    o->unk_48 = d;
    return r;
}
