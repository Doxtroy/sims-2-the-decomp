/* compiler: 1.2/b56 -nointerworking */
#include "m2c.h"

/* Mixes two channels of n samples each (the right one follows the left one) into interleaved 16-bit pairs. */
void func_020e00b0(s32 *dst, s32 *src, s32 gain, s32 n) {
    s32 *out;
    s32 l, r;
    s32 max;
    s32 tmp;
    s32 right;
    s32 mask;

    src--;
    max   = 0x7fff;
    out   = dst - 1;
    mask  = 0xffff;
    right = n * 4 - 4;
    asm {
    loop:
        ldr l, [src, #4]!
        ldr r, [src, right]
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
        str l, [out, #4]!
        subs n, n, #1
        bne loop
    }
}
