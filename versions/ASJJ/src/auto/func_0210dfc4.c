/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float 3-way compare: constant kept in r3 + `cmp r3, rX, lsl #1`, conditional bx, bicmi/rsbmi (same family and same
// library object as func_0210e04c/0210e610)
// clang-format off
asm void func_0210dfc4(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #0x1
    movlo r0, #0x3
    bxlo lr
    cmp r3, r1, lsl #0x1
    movlo r0, #0x3
    bxlo lr
    cmp r0, #0x0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0x0
    cmp r1, #0x0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0x0
    cmp r0, r1
    moveq r0, #0x0
    movlt r0, #0x1
    movgt r0, #0x2
    bx lr
}
// clang-format on
