/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float _fadd: bmi into the middle of _fsub (func_0210f4fc + 0xc)
extern void lbl_0210f508();
// clang-format off
asm void func_0210e178(void) {
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi lbl_0210f508
    subs ip, r0, r1
    sublo r0, r0, ip
    addlo r1, r1, ip
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #0x8
    ands ip, r3, #0xff
    cmpne ip, #0xff
    beq L_0210e218
    mov ip, r1, lsr #0x17
    orr r1, r2, r1, lsl #0x8
    ands r2, ip, #0xff
    beq L_0210e258
L_0210e1b8:
    subs ip, r3, ip
    beq L_0210e1d0
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #0x1
L_0210e1d0:
    adds r0, r0, r1
    blo L_0210e1f0
    and r1, r0, #0x1
    orr r0, r1, r0, rrx
    add r3, r3, #0x1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq L_0210e360
L_0210e1f0:
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
L_0210e218:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    ands r3, r3, #0xff
    beq L_0210e27c
    movs r0, r0, lsl #0x1
    bne L_0210e38c
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x9
    ands ip, ip, #0xff
    beq L_0210e380
    cmp ip, #0xff
    blt L_0210e380
    cmp r1, #0x0
    beq L_0210e380
    b L_0210e38c
L_0210e258:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq L_0210e2d8
L_0210e270:
    movs r1, r1, lsl #0x1
    bne L_0210e38c
    b L_0210e380
L_0210e27c:
    movs r0, r0, lsl #0x1
    beq L_0210e2b4
    mov r3, #0x1
    mov r0, r0, lsr #0x1
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x8
    ands ip, ip, #0xff
    beq L_0210e2d8
    cmp ip, #0xff
    beq L_0210e270
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #0x17
    orr ip, ip, r2, lsr #0x17
    b L_0210e1b8
L_0210e2b4:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #0x9
    ands r3, r3, #0xff
    beq L_0210e340
    cmp r3, #0xff
    blt L_0210e340
    cmp r0, #0x0
    beq L_0210e380
    b L_0210e378
L_0210e2d8:
    movs r1, r1, lsl #0x1
    beq L_0210e348
    mov r1, r1, lsr #0x1
    mov ip, #0x1
    orr r3, r3, r2, lsr #0x17
    orr ip, ip, r2, lsr #0x17
    cmp r0, #0x0
    bmi L_0210e1b8
    adds r0, r0, r1
    blo L_0210e30c
    and r1, r0, #0x1
    orr r0, r1, r0, rrx
    add ip, ip, #0x1
L_0210e30c:
    cmp r0, #0x0
    subge ip, ip, #0x1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #0x9
    orr r0, r0, ip, lsl #0x17
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
L_0210e340:
    mov r0, r1
    bx lr
L_0210e348:
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    orr r0, r2, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    bx lr
L_0210e360:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #0x1
    bx lr
L_0210e378:
    mvn r0, #0x80000000
    bx lr
L_0210e380:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #0x1
    bx lr
L_0210e38c:
    mvn r0, #0x80000000
    bx lr
}
// clang-format on
