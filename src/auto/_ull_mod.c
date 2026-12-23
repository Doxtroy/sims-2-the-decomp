/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: 64-bit division runtime: bne into the middle of _ll_sdiv (func_0210f908 + 0x74)
extern void lbl_0210f97c();
extern void lbl_0210fcec();
// clang-format off
asm void _ull_mod(void) {
    stmdb sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0x1
    orrs r5, r3, r2
    bne L_0210f8d4
    ldmia sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
L_0210f8d4:
    orrs r5, r1, r3
    bne lbl_0210f97c
    mov r1, r2
    bl lbl_0210fcec
    cmp r4, #0x0
    movne r0, r1
    mov r1, #0x0
    ldmia sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}
// clang-format on
