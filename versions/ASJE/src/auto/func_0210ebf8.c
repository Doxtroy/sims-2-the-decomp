/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float double compare: result returned in the CPSR flags (r0 never written)
extern void lbl_0210ed48();
// clang-format off
asm void func_0210ebf8(void) {
    mov ip, #0x200000
    cmn ip, r1, lsl #0x1
    bhs L_0210ed78
    cmn ip, r3, lsl #0x1
    bhs L_0210eda4
lbl_0210ed48:
    orrs ip, r3, r1
    bmi L_0210ed5c
    cmp r1, r3
    cmpeq r0, r2
    bx lr
L_0210ed5c:
    orr ip, r0, ip, lsl #0x1
    orrs ip, ip, r2
    cmpeq r1, r1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    bx lr
L_0210ed78:
    beq L_0210ed88
    mov ip, #0x0
    adds ip, ip, #0x0
    bx lr
L_0210ed88:
    cmp r0, #0x0
    bls L_0210ed9c
    mov ip, #0x0
    adds ip, ip, #0x0
    bx lr
L_0210ed9c:
    cmn ip, r3, lsl #0x1
    blo lbl_0210ed48
L_0210eda4:
    beq L_0210edb4
    mov ip, #0x0
    adds ip, ip, #0x0
    bx lr
L_0210edb4:
    cmp r2, #0x0
    bls lbl_0210ed48
    mov ip, #0x0
    adds ip, ip, #0x0
    bx lr
}
// clang-format on
