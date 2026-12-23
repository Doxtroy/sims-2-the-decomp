/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: 64-bit division runtime (signed remainder): branches into the middle of _ll_sdiv (func_0210f908 + 0x10)
extern void lbl_0210f918();
// clang-format off
asm void func_0210f8f8(void) {
    stmdb sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #0x1
    b lbl_0210f918
}
// clang-format on
