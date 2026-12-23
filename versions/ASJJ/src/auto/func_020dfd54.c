/* compiler: 1.2/b56 -nointerworking */
#include "m2c.h"

/* 8.24 fixed point multiply */
static inline s32 MulQ24(s32 a, s32 b) {
    s32 hi;
    s32 lo;

    lo = b;
    asm {
        smull lo, hi, a, lo
        mov hi, hi, lsl #8
        orr hi, hi, lo, lsr #24
    }
    return hi;
}

static inline s32 Clamp16(s32 x) {
    return (x >= 0x7fff) ? 0x7fff : (x > -0x8000) ? (s16) x : -0x8000;
}

/* Converts n samples of one channel to 16 bits. */
void func_020dfd54(s16 *dst, s32 *src, s32 gain, u32 n) {
    u32 pairs;
    s32 l;
    s32 r;
    s32 x;
    s32 tmp;
    s32 max;
    s32 mask;

    if ((u32) dst & 2) {
        x      = MulQ24(*src, gain) >> 10;
        *dst++ = Clamp16(x);
        src++;
        n--;
    }
    pairs = n >> 1;
    if (pairs != 0) {
        n -= pairs * 2;
        max = 0x7fff;
        src--;
        dst -= 2;
        mask = 0xffff;
        asm {
        loop:
            ldr l, [src, #4]!
            ldr r, [src, #4]!
            smull tmp, l, l, gain
            smull tmp, r, r, gain
            mov l, l, asr #2
            mov r, r, asr #2
            cmp l, max
            movgt l, max
            cmp r, max
            mov r, l
            cmn l, max
            rsblt l, max, #0
            cmn r, max
            mov r, l
            and l, l, mask
            orr l, l, r, lsl #16
            str l, [dst, #4]!
            subs pairs, pairs, #1
            bne loop
        }
        src++;
        dst -= 2;
    }
    if (n != 0) {
        x    = MulQ24(*src, gain) >> 10;
        *dst = Clamp16(x);
    }
}
