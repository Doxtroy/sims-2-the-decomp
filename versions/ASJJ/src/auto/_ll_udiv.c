/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: 64-bit division runtime: second entry of _ull_mod, branches to its third instruction
extern void lbl_0210f3b0();
// clang-format off
asm void _ll_udiv(void) {
    stmdb sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0x0
    b lbl_0210f3b0
}
// clang-format on
