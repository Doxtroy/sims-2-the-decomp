/* compiler: 1.2/sp3 */
#include "globals.h"
#include "m2c.h"

typedef struct Func020dbb68Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the reader side (func_020dc120 rereads it too)
    volatile u32 unk_40;
    u8 unk_44[0x8];
    // volatile: free ring space, raised by the consumer while this producer runs
    volatile u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
} Func020dbb68Sub;

typedef struct Func020dbb68Obj {
    u8 unk_00[0x20];
    // volatile: end-of-stream flag, polled by the consumer
    volatile s32 unk_20;
    s32 unk_24;
    u32 unk_28;
    // volatile: set by another thread; sampled before and after the read and compared
    volatile s32 unk_2C;
    s32 unk_30;
    u8 unk_34[0x4];
    s32 unk_38;
    s32 unk_3C;
    u8 unk_40[0x4];
    u32 unk_44;
    u32 unk_48;
    // volatile: buffered byte count, drained by the consumer (reread right after the store)
    volatile u32 unk_4C;
    s32 unk_50;
    Func020dbb68Sub unk_54;
    // volatile: user file handle, reread on every use here and in func_020dba28/func_020dbd1c/func_020dc120
    void *volatile unk_B0;
    u8 unk_B4[0x4];
    // volatile: stream length, set by func_020dbd5c from another context
    volatile u32 unk_B8;
    s32 unk_BC;
} Func020dbb68Obj;

u32 func_020daea8(void);
u32 func_020ff7c4(void *, u32, u32);
void func_020dc090(Func020dbb68Obj *, u32, u32);

u32 func_020dbb68(Func020dbb68Obj *o) {
    u32 n;
    u32 t0;
    s32 busy;
    u32 avail;
    s32 dt;
    Func020dbb68Sub *s;
    Func020dbb68Sub *s2;

    busy = o->unk_2C;
    n    = 0;

    if (o->unk_20 != 0) {
        return n;
    }
    if (o->unk_50 != 0) {
        return n;
    }
    data_02142ed0++;
    avail = o->unk_B8 - o->unk_54.unk_40;
    if (o->unk_54.unk_4C >= 0x1000 && avail >= 0x1000) {
        t0        = func_020daea8();
        o->unk_24 = 1;
        n         = func_020ff7c4(o->unk_B0 != NULL ? o->unk_B0 : &o->unk_54, o->unk_54.unk_58, 0x1000);
        o->unk_24 = 0;
        if (n < 0x1000) {
            o->unk_20 = 1;
        }
        o->unk_28 += n;
        s = (Func020dbb68Sub *) (void *) &o->unk_54;
        s->unk_40 += n;
        s->unk_58 += n;
        if (o->unk_54.unk_58 >= o->unk_54.unk_54) {
            o->unk_54.unk_58 = o->unk_54.unk_50;
        }
        s2 = (Func020dbb68Sub *) (void *) &o->unk_54;
        s2->unk_4C -= n;
        o->unk_4C += n;
        if (o->unk_4C > o->unk_44) {
            o->unk_44 = o->unk_4C;
        }
        if (o->unk_BC != 0) {
            func_020dc090(o, n, t0);
        }
        dt = func_020daea8() - t0;
        o->unk_30 += dt;
        if (busy != 0 || o->unk_2C != 0) {
            o->unk_3C += dt;
        } else {
            o->unk_38 += dt;
        }
    } else {
        o->unk_48 = o->unk_4C;
    }
    data_02142ed0--;
    return n;
}
