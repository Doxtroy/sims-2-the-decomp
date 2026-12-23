/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float compare: result returned in the CPSR flags (r0 never written)
// clang-format off
asm void func_0210e174(void) {
    mov r3, #0xff000000
    cmp r3, r0, lsl #0x1
    cmphs r3, r1, lsl #0x1
    bhs L_0210e6a4
    mov r2, #0xff000000
    adds r2, r2, #0x10000000
    bx lr
L_0210e6a4:
    orr r3, r0, r1
    movs r3, r3, lsl #0x1
    cmpeq r0, r0
    bxeq lr
    orrs r2, r0, r1
    bmi L_0210e6c4
    cmp r0, r1
    bx lr
L_0210e6c4:
    cmp r1, r0
    bx lr
}
// clang-format on
