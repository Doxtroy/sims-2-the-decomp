/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dbdb8Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the reader side (func_020dc120)
    volatile u32 unk_40;
    // volatile: stream read position, reread after every compare
    volatile u32 unk_44;
    // volatile: ring read pointer, moved by the producer func_020dbb68
    volatile u32 unk_48;
    // volatile: free ring space, raised here while the producer runs
    volatile u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
} Func020dbdb8Sub;

typedef struct Func020dbdb8Obj {
    u8 unk_00[0x20];
    // volatile: end-of-stream flag, polled by the consumer
    volatile s32 unk_20;
    s32 unk_24;
    u32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    // volatile: ring size, reread for the clamp
    volatile u32 unk_40;
    u32 unk_44;
    // volatile: refill threshold, reread right after the store
    volatile u32 unk_48;
    // volatile: buffered byte count, filled by the producer func_020dbb68
    volatile u32 unk_4C;
    s32 unk_50;
    Func020dbdb8Sub unk_54;
    // volatile: user file handle, reread on every use (see func_020dbb68)
    void *volatile unk_B0;
    // volatile: file base offset, set by func_020dba28
    volatile s32 unk_B4;
    // volatile: stream length, set by func_020dbd5c from another context
    volatile u32 unk_B8;
    s32 unk_BC;
} Func020dbdb8Obj;

u32 func_020daea8(void);
void *func_0210816c(void *, const void *, u32);
void func_020ff758(void *, s32, s32);
u32 func_020ff7c4(void *, void *, u32);
void func_020dc090(Func020dbdb8Obj *, u32, u32);

u32 func_020dbdb8(Func020dbdb8Obj *o, s32 unused, u32 pos, u8 *dst, u32 size) {
    u32 n;
    u32 t0;
    u32 t1;
    u32 t2;
    u32 d;
    u32 c;
    u32 k;
    u32 got;
    Func020dbdb8Sub *s;

    n = 0;
    if (o->unk_20 != 0) {
        return n;
    }
    t0 = func_020daea8();
    if (pos != (u32) -1 && o->unk_54.unk_44 != pos) {
        if (pos > o->unk_54.unk_44 && pos <= o->unk_54.unk_40) {
            d                = pos - o->unk_54.unk_44;
            o->unk_54.unk_44 = pos;
            s                = (Func020dbdb8Sub *) (void *) &o->unk_54;
            s->unk_4C += d;
            o->unk_4C -= d;
            s->unk_48 += d;
            if (o->unk_54.unk_48 > o->unk_54.unk_54) {
                s->unk_48 -= o->unk_40;
            }
        } else {
            func_020ff758(o->unk_B0 != 0 ? o->unk_B0 : &o->unk_54, pos + o->unk_B4, 0);
            o->unk_54.unk_40 = pos;
            o->unk_54.unk_44 = pos;
            o->unk_54.unk_4C = o->unk_40;
            o->unk_4C        = 0;
            o->unk_54.unk_48 = o->unk_54.unk_50;
            o->unk_54.unk_58 = o->unk_54.unk_50;
        }
    }
    c = o->unk_4C;
    if (c != 0) {
        if (c > size) {
            c = size;
        }
        s = (Func020dbdb8Sub *) (void *) &o->unk_54;
        s->unk_44 += c;
        k = o->unk_54.unk_54 - o->unk_54.unk_48;
        size -= c;
        n += c;
        if (k <= c) {
            func_0210816c(dst, (void *) o->unk_54.unk_48, k);
            o->unk_54.unk_48 = o->unk_54.unk_50;
            dst += k;
            o->unk_4C -= k;
            s = (Func020dbdb8Sub *) (void *) &o->unk_54;
            s->unk_4C += k;
            c -= k;
            if (c == 0) {
                goto done;
            }
        }
        func_0210816c(dst, (void *) o->unk_54.unk_48, c);
        s = (Func020dbdb8Sub *) (void *) &o->unk_54;
        s->unk_48 += c;
        dst += c;
        o->unk_4C -= c;
        s->unk_4C += c;
    }
done:
    if (size != 0) {
        t1  = func_020daea8();
        got = func_020ff7c4(o->unk_B0 != 0 ? o->unk_B0 : &o->unk_54, dst, size);
        if (got < size) {
            o->unk_20 = 1;
        }
        s = (Func020dbdb8Sub *) (void *) &o->unk_54;
        n += got;
        s->unk_40 += got;
        s->unk_44 += got;
        o->unk_28 += got;
        if (o->unk_BC != 0) {
            func_020dc090(o, got, t1);
        }
        t2 = func_020daea8();
        o->unk_30 += t2 - t1;
        o->unk_34 += t2 - t0;
    } else {
        o->unk_34 += func_020daea8() - t0;
    }
    d = o->unk_B8 - o->unk_54.unk_44;
    if (d >= o->unk_40) {
        d = o->unk_40;
    }
    o->unk_48 = d;
    if (o->unk_4C + 0x1000 > o->unk_48) {
        o->unk_48 = o->unk_4C;
    }
    return n;
}
