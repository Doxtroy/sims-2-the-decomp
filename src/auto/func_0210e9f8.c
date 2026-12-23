/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: result returned in the CPSR flags (r0 never written)
// clang-format off
asm void func_0210e9f8(void) {
    mov ip, #0x200000
    cmn ip, r1, lsl #0x1
    bhs L_0210ea38
    cmn ip, r3, lsl #0x1
    bhs L_0210ea5c
L_0210ea0c:
    orrs ip, r3, r1
    bmi L_0210ea20
    cmp r1, r3
    cmpeq r0, r2
    bx lr
L_0210ea20:
    orr ip, r0, ip, lsl #0x1
    orrs ip, ip, r2
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    bx lr
L_0210ea38:
    beq L_0210ea44
    movs ip, #0x1
    bx lr
L_0210ea44:
    cmp r0, #0x0
    bls L_0210ea54
    movs ip, #0x1
    bx lr
L_0210ea54:
    cmn ip, r3, lsl #0x1
    blo L_0210ea0c
L_0210ea5c:
    beq L_0210ea68
    movs ip, #0x1
    bx lr
L_0210ea68:
    cmp r2, #0x0
    bls L_0210ea0c
    movs ip, #0x1
    bx lr
}
// clang-format on
