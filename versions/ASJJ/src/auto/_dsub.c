/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float _dsub: bmi into the middle of _dadd (+0x10), clz
extern void lbl_0210d110();
// clang-format off
asm void _dsub(void) {
    stmfd sp!, {r4, lr}
    eors ip, r1, r3
    eormi r3, r3, #0x80000000
    bmi lbl_0210d110
    subs ip, r0, r2
    sbcs lr, r1, r3
    bhs L_0210da1c
    eor lr, lr, #0x80000000
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
L_0210da1c:
    mov lr, #0x80000000
    mov ip, r1, lsr #0x14
    orr r1, lr, r1, lsl #0xb
    orr r1, r1, r0, lsr #0x15
    mov r0, r0, lsl #0xb
    movs r4, ip, lsl #0x15
    cmnne r4, #0x200000
    beq L_0210dc20
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #0xb
    orr r3, r3, r2, lsr #0x15
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq L_0210dc68
L_0210da54:
    subs r4, ip, r4
    beq L_0210dafc
    cmp r4, #0x20
    ble L_0210da90
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #0x1
    subs r0, r0, r2
    sbcs r1, r1, #0x0
    bmi L_0210dab8
    b L_0210dba8
L_0210da90:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #0x1
    subs r0, r0, r2
    sbcs r1, r1, r3
    bpl L_0210dba8
L_0210dab8:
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
L_0210dafc:
    subs r0, r0, r2
    sbc r1, r1, r3
    orrs lr, r1, r0
    beq L_0210dd8c
    mov lr, ip, lsl #0x14
    and lr, lr, #0x80000000
    bic ip, ip, #0x800
    cmp r1, #0x0
    bmi L_0210db84
    bne L_0210db34
    sub ip, ip, #0x20
    movs r1, r0
    mov r0, #0x0
    bmi L_0210db50
L_0210db34:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub ip, ip, r4
L_0210db50:
    cmp ip, #0x0
    bgt L_0210db8c
    rsb ip, ip, #0xc
    cmp ip, #0x20
    movge r0, r1
    movge r1, #0x0
    subge ip, ip, #0x20
    rsb r4, ip, #0x20
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmfd sp!, {r4, lr}
    bx lr
L_0210db84:
    cmp r1, #0x0
    subges ip, ip, #0x1
L_0210db8c:
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, lr, r1, lsr #0xc
    orr r1, r1, ip, lsl #0x14
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dba8:
    mov lr, ip, lsl #0x14
    and lr, lr, #0x80000000
    bic ip, ip, #0x800
    cmp r1, #0x0
    bne L_0210dbcc
    sub ip, ip, #0x20
    movs r1, r0
    mov r0, #0x0
    bmi L_0210dbe8
L_0210dbcc:
    clz r4, r1
    movs r1, r1, lsl r4
    rsb r4, r4, #0x20
    orr r1, r1, r0, lsr r4
    rsb r4, r4, #0x20
    mov r0, r0, lsl r4
    sub ip, ip, r4
L_0210dbe8:
    cmp ip, #0x0
    orrgt ip, ip, lr, lsr #0x14
    bgt L_0210dab8
    rsb ip, ip, #0xc
    cmp ip, #0x20
    movge r0, r1
    movge r1, #0x0
    subge ip, ip, #0x20
    rsb r4, ip, #0x20
    mov r0, r0, lsr ip
    orr r0, r0, r1, lsl r4
    orr r1, lr, r1, lsr ip
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dc20:
    cmp ip, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bics ip, ip, #0x800
    beq L_0210dc8c
    orrs r4, r0, r1, lsl #0x1
    bne L_0210dd68
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #0x15
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq L_0210dd54
    cmn r4, #0x200000
    bne L_0210dd54
    orrs r4, r2, r3, lsl #0x1
    beq L_0210dd7c
    b L_0210dd68
L_0210dc68:
    cmp r4, #0x800
    movge lr, #0x80000000
    movlt lr, #0x0
    bic ip, ip, #0x800
    bics r4, r4, #0x800
    beq L_0210dd04
    orrs r4, r2, r3, lsl #0x1
    bne L_0210dd68
    b L_0210dd54
L_0210dc8c:
    orrs r4, r0, r1, lsl #0x1
    beq L_0210dccc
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
    beq L_0210dc68
    orr r3, r3, #0x80000000
    orr ip, ip, lr, lsr #0x14
    b L_0210da54
L_0210dccc:
    mov ip, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #0x15
    mov r0, r2, lsl #0xb
    movs r4, ip, lsl #0x15
    beq L_0210dcf8
    cmn r4, #0x200000
    bne L_0210dd20
    orrs r4, r0, r1, lsl #0x1
    bne L_0210dd6c
    b L_0210dd54
L_0210dcf8:
    orrs r4, r0, r1, lsl #0x1
    beq L_0210dd8c
    b L_0210dd20
L_0210dd04:
    orrs r4, r2, r3, lsl #0x1
    beq L_0210dd30
    mov r4, #0x1
    bic r3, r3, #0x80000000
    orr ip, ip, lr, lsr #0x14
    orr r4, r4, lr, lsr #0x14
    b L_0210da54
L_0210dd20:
    mov r1, r3
    mov r0, r2
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dd30:
    cmp r1, #0x0
    subges ip, ip, #0x1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, lr, r1, lsr #0xc
    orr r1, r1, ip, lsl #0x14
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dd54:
    ldr r1, =0x7ff00000
    orr r1, lr, r1
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dd68:
    mov r1, r3
L_0210dd6c:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dd7c:
    mvn r0, #0x0
    bic r1, r0, #0x80000000
    ldmfd sp!, {r4, lr}
    bx lr
L_0210dd8c:
    mov r1, #0x0
    mov r0, #0x0
    ldmfd sp!, {r4, lr}
    bx lr
}
// clang-format on
