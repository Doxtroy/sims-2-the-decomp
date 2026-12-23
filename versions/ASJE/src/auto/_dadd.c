/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float _dadd: bmi into the middle of _dsub (+0x10), rrx carry chains
extern void lbl_0210ddd4();
// clang-format off
asm void _dadd(void) {
    stmfd sp!, {r4, lr}
    eors ip, r1, r3
    eormi r3, r3, #0x80000000
    bmi lbl_0210ddd4
    subs ip, r0, r2
    sbcs lr, r1, r3
    bhs L_0210d504
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
L_0210d504:
    mov lr, #0x80000000
    mov ip, r1, lsr #0x14
    orr r1, lr, r1, lsl #0xb
    orr r1, r1, r0, lsr #0x15
    mov r0, r0, lsl #0xb
    movs r4, ip, lsl #0x15
    cmnne r4, #0x200000
    beq L_0210d600
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #0xb
    orr r3, r3, r2, lsr #0x15
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq L_0210d648
L_0210d53c:
    subs r4, ip, r4
    beq L_0210d594
    cmp r4, #0x20
    ble L_0210d578
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #0x1
    adds r0, r0, r2
    adcs r1, r1, #0x0
    blo L_0210d5bc
    b L_0210d5a0
L_0210d578:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #0x1
L_0210d594:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo L_0210d5bc
L_0210d5a0:
    add ip, ip, #0x1
    and r4, r0, #0x1
    movs r1, r1, rrx
    orr r0, r4, r0, rrx
    mov lr, ip, lsl #0x15
    cmn lr, #0x200000
    beq L_0210d7cc
L_0210d5bc:
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #0x15
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, ip, lsl #0x14
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #0x1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #0x1
    adc r1, r1, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
L_0210d600:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bics ip, ip, #0x800
    beq L_0210d66c
    orrs r4, r0, r1, lsl #0x1
    bne L_0210d7a8
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #0x15
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq L_0210d794
    cmn r4, #0x200000
    bne L_0210d794
    orrs r4, r2, r3, lsl #0x1
    beq L_0210d794
    b L_0210d7a8
L_0210d648:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bic ip, ip, #0x800
    bics r4, r4, #0x800
    beq L_0210d6d8
    orrs r4, r2, r3, lsl #0x1
    bne L_0210d7a8
    b L_0210d794
L_0210d66c:
    orrs r4, r0, r1, lsl #0x1
    beq L_0210d6ac
    mov ip, #0x1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #0x15
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    cmnne r4, #0x200000
    mov r4, r4, lsr #0x15
    orr r4, r4, lr, lsr #0x14
    beq L_0210d648
    orr r3, r3, #0x80000000
    orr ip, ip, lr, lsr #0x14
    b L_0210d53c
L_0210d6ac:
    mov ip, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #0x15
    mov r0, r2, lsl #0xb
    movs r4, ip, lsl #0x15
    beq L_0210d760
    cmn r4, #0x200000
    bne L_0210d760
    orrs r4, r0, r1, lsl #0x1
    beq L_0210d794
    b L_0210d7ac
L_0210d6d8:
    orrs r4, r2, r3, lsl #0x1
    beq L_0210d770
    mov r4, #0x1
    bic r3, r3, #0x80000000
    cmp r1, #0x0
    bpl L_0210d6fc
    orr ip, ip, lr, lsr #0x14
    orr r4, r4, lr, lsr #0x14
    b L_0210d53c
L_0210d6fc:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo L_0210d71c
    add ip, ip, #0x1
    and r4, r0, #0x1
    movs r1, r1, rrx
    mov r0, r0, rrx
    orr r0, r0, r4
L_0210d71c:
    cmp r1, #0x0
    subges ip, ip, #0x1
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, lr, r1, lsr #0xc
    orr r1, r1, ip, lsl #0x14
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    tst r2, #0x80000000
    ldmeqfd sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #0x1
    andeqs r2, r0, #0x1
    ldmeqfd sp!, {r4, lr}
    bxeq lr
L_0210d760:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
L_0210d770:
    cmp r1, #0x0
    subges ip, ip, #0x1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, lr, r1, lsr #0xc
    orr r1, r1, ip, lsl #0x14
    ldmfd sp!, {r4, lr}
    bx lr
L_0210d794:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
L_0210d7a8:
    mov r1, r3
L_0210d7ac:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
L_0210d7cc:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
}
// clang-format on
