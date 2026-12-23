/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: result returned in the CPSR flags (r0 never written)
extern void lbl_0210eba0();
// clang-format off
asm void func_0210e678(void) {
    mov ip, #0x200000
    cmn ip, r1, lsl #0x1
    bhs L_0210ebd0
    cmn ip, r3, lsl #0x1
    bhs L_0210ebfc
lbl_0210eba0:
    orrs ip, r3, r1
    bmi L_0210ebb4
    cmp r1, r3
    cmpeq r0, r2
    bx lr
L_0210ebb4:
    orr ip, r0, ip, lsl #0x1
    orrs ip, ip, r2
    cmpeq r1, r1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    bx lr
L_0210ebd0:
    beq L_0210ebe0
    mov ip, #0xff000000
    adds ip, ip, #0x10000000
    bx lr
L_0210ebe0:
    cmp r0, #0x0
    bls L_0210ebf4
    mov ip, #0xff000000
    adds ip, ip, #0x10000000
    bx lr
L_0210ebf4:
    cmn ip, r3, lsl #0x1
    blo lbl_0210eba0
L_0210ebfc:
    beq L_0210ec0c
    mov ip, #0xff000000
    adds ip, ip, #0x10000000
    bx lr
L_0210ec0c:
    cmp r2, #0x0
    bls lbl_0210eba0
    mov ip, #0xff000000
    adds ip, ip, #0x10000000
    bx lr
}
// clang-format on
