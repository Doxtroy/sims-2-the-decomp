/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float _fsub: bmi into the middle of _fadd (func_0210dda0 + 0xc), clz
extern void lbl_0210ddac();
// clang-format off
asm void func_0210f124(void) {
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi lbl_0210ddac
    subs ip, r0, r1
    eorlo ip, ip, #0x80000000
    sublo r0, r0, ip
    addlo r1, r1, ip
    mov r2, #0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #0x8
    ands ip, r3, #0xff
    cmpne ip, #0xff
    beq L_0210f24c
    mov ip, r1, lsr #0x17
    orr r1, r2, r1, lsl #0x8
    ands r2, ip, #0xff
    beq L_0210f28c
L_0210f168:
    subs ip, r3, ip
    beq L_0210f1b0
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #0x1
    subs r0, r0, r1
    bpl L_0210f1f4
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
L_0210f1b0:
    subs r0, r0, r1
    beq L_0210f358
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0x0
    bgt L_0210f1e4
    rsb r3, r3, #0x9
    orr r0, r2, r0, lsr r3
    bx lr
L_0210f1e4:
    add r0, r0, r0
    orr r0, r2, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    bx lr
L_0210f1f4:
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0x0
    bgt L_0210f220
    rsb r3, r3, #0x9
    orr r0, r2, r0, lsr r3
    bx lr
L_0210f220:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #0x1
    addne r0, r0, #0x1
    bx lr
L_0210f24c:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    ands r3, r3, #0xff
    beq L_0210f2b4
    movs r0, r0, lsl #0x1
    bne L_0210f38c
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x9
    ands ip, ip, #0xff
    beq L_0210f380
    cmp ip, #0xff
    blt L_0210f380
    cmp r1, #0x0
    beq L_0210f394
    b L_0210f38c
L_0210f28c:
    cmp ip, #0x100
    movge r2, #0x80000000
    movlt r2, #0x0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq L_0210f31c
L_0210f2a4:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #0x1
    bne L_0210f38c
    b L_0210f380
L_0210f2b4:
    movs r0, r0, lsl #0x1
    beq L_0210f2ec
    mov r0, r0, lsr #0x1
    mov r3, #0x1
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x8
    ands ip, ip, #0xff
    beq L_0210f31c
    cmp ip, #0xff
    beq L_0210f2a4
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #0x17
    orr ip, ip, r2, lsr #0x17
    b L_0210f168
L_0210f2ec:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #0x9
    ands r2, r3, #0xff
    beq L_0210f310
    cmp r2, #0xff
    blt L_0210f338
    cmp r0, #0x0
    bne L_0210f378
    b L_0210f380
L_0210f310:
    cmp r0, #0x0
    beq L_0210f358
    b L_0210f338
L_0210f31c:
    movs r1, r1, lsl #0x1
    beq L_0210f340
    mov r1, r1, lsr #0x1
    mov ip, #0x1
    orr ip, ip, r2, lsr #0x17
    orr r3, r3, r2, lsr #0x17
    b L_0210f168
L_0210f338:
    mov r0, r1
    bx lr
L_0210f340:
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    orr r0, r2, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    bx lr
L_0210f358:
    mov r0, #0x0
    bx lr
    cmp r0, #0x0
    subges r3, r3, #0x1
    add r0, r0, r0
    mov r0, r0, lsr #0x9
    orr r0, r0, r3, lsl #0x17
    bx lr
L_0210f378:
    mvn r0, #0x80000000
    bx lr
L_0210f380:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #0x1
    bx lr
L_0210f38c:
    mvn r0, #0x80000000
    bx lr
L_0210f394:
    mvn r0, #0x80000000
    bx lr
}
// clang-format on
