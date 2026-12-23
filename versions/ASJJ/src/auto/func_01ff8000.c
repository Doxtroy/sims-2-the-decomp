/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: ITCM Huffman/LZ decoder: saves ip on the stack, keeps its bit buffer in r8/r9/ip across local bl subroutines that
// return with bx lr (was split at 01ff8114, one routine)
// clang-format off
asm void func_01ff8000(void) {
    stmfd sp!, {r1, r2, r4, r5, r6, r7, r8, r9, r10, r11, ip, lr}
    sub sp, sp, #0x24
    ldr r11, [r0], #0x4
    mov r5, #0xff
    and r3, r5, r11
    and r4, r5, r11, lsr #0x8
    mov r2, r11, lsr #0x10
    mov r5, r2, lsr #0x8
    rsb r5, r5, #0x8
    add r2, r5, r2, lsl #0x8
    add r5, sp, #0x4
L_01ff802c:
    ldr r11, [r0], #0x4
    str r11, [r5], #0x4
    subs r3, r3, #0x4
    bne L_01ff802c
    mov r8, #0x80000000
    mov ip, #0x0
    b L_01ff8140
L_01ff8048:
    mov r5, #0x1
    mov r9, r5
    adds r8, r8, r8
    ldreq r8, [r0], #0x4
    adceqs r8, r8, r8
    blo L_01ff8108
    add r9, r9, #0x1
L_01ff8064:
    adds r8, r8, r8
    ldreq r8, [r0], #0x4
    adceqs r8, r8, r8
    blo L_01ff8108
    add r9, r9, #0x1
    adds r8, r8, r8
    ldreq r8, [r0], #0x4
    adceqs r8, r8, r8
    blo L_01ff8108
    add r9, r9, #0x1
    adds r8, r8, r8
    ldreq r8, [r0], #0x4
    adceqs r8, r8, r8
    blo L_01ff8108
    add r9, r9, #0x1
    cmp r9, #0x8
    bne L_01ff8064
    subs r9, r9, #0x1
    bne L_01ff80c0
    bx lr
L_01ff80b4:
    ldr r8, [r0], #0x4
    adceqs r8, r8, r8
    bx lr
L_01ff80c0:
    movs r3, r8, lsl r9
    beq L_01ff80f8
    rsb r3, r9, #0x20
    mov r3, r8, lsr r3
    orr r5, r3, r5, lsl r9
    mov r8, r8, lsl r9
    bx lr
L_01ff80dc:
    movs r5, r8, lsl r9
    beq L_01ff80f8
    rsb r5, r9, #0x20
    mov r5, r8, lsr r5
    mov r8, r8, lsl r9
    bx lr
L_01ff80f4:
    mov r9, #0x8
L_01ff80f8:
    adds r8, r8, r8
    ldreq r8, [r0], #0x4
    adceqs r8, r8, r8
    adc r5, r5, r5
L_01ff8108:
    subs r9, r9, #0x1
    bne L_01ff80f8
    bx lr
L_01ff8114:
    movs r9, r2, lsr #0x10
    blne L_01ff80dc
    mov r11, r4
    mov r4, r5
    mov r5, r11
L_01ff8128:
    ands r9, r2, #0xff
    blne L_01ff80c0
    eors ip, ip, #0x1
    movne r10, r5
    addeq r10, r10, r5, lsl #0x8
    streqh r10, [r1], #0x2
L_01ff8140:
    mov r5, #0x0
    mov r11, #0x0
    movs r9, r2, lsr #0x10
    blne L_01ff80dc
    cmp r5, r4
    bne L_01ff8128
    bl L_01ff8048
    mov r6, r5
    movs r5, r5, lsr #0x1
    bne L_01ff8200
    adds r8, r8, r8
    bleq L_01ff80b4
    blo L_01ff8228
    adds r8, r8, r8
    bleq L_01ff80b4
    blo L_01ff8114
    bl L_01ff8048
    mov r6, r5
    cmp r5, #0x80
    blo L_01ff81a8
    adds r8, r8, r8
    bleq L_01ff80b4
    adc r6, r5, r5
    and r6, r6, #0xff
    bl L_01ff8048
    sub r11, r5, #0x1
L_01ff81a8:
    bl L_01ff8048
    cmp r5, #0x20
    addlo r5, r5, #0x3
    ldrlob r5, [sp, r5]
    movhs r9, #0x3
    blhs L_01ff80c0
    and r5, r5, #0xff
    add r6, r6, #0x1
    add r6, r6, r11, lsl #0x8
L_01ff81cc:
    tst ip, #0x1
    addne r10, r10, r5, lsl #0x8
    strneh r10, [r1], #0x2
    subne r6, r6, #0x1
    add r10, r5, r5, lsl #0x8
L_01ff81e0:
    and r5, r6, #0x1
    movs r6, r6, lsr #0x1
L_01ff81e8:
    strneh r10, [r1], #0x2
    subs r6, r6, #0x1
    bgt L_01ff81e8
    movs ip, r5
    andne r10, r10, #0xff
    b L_01ff8140
L_01ff8200:
    bl L_01ff8048
    cmp r5, #0xff
    beq L_01ff8308
    sub r11, r5, #0x1
    mov r9, r2, lsr #0x8
    ands r9, r9, #0xff
    beq L_01ff8228
    mov r11, r11, lsl r9
    bl L_01ff80dc
    orr r11, r11, r5
L_01ff8228:
    movs r5, r8, lsl #0x8
    movne r5, r8, lsr #0x18
    movne r8, r8, lsl #0x8
    bleq L_01ff80f4
    add r11, r5, r11, lsl #0x8
    sub r7, r1, r11
    sub r7, r7, #0x1
    add r7, r7, ip
    add r6, r6, #0x1
    sub r5, r1, r7
    cmp r5, #0x1
    bgt L_01ff8288
    bne L_01ff8278
    ldrb r5, [r7], #0x1
    tst ip, #0x1
    beq L_01ff81cc
    add r10, r10, r5, lsl #0x8
    strh r10, [r1], #0x2
    sub r6, r6, #0x1
    b L_01ff81e0
L_01ff8278:
    tst ip, #0x1
    ldreqb r5, [r7], #0x1
    andne r5, r10, #0xff
    b L_01ff81cc
L_01ff8288:
    tst r7, #0x1
    beq L_01ff82a8
    ldrb r5, [r7], #0x1
    eors ip, ip, #0x1
    movne r10, r5
    addeq r10, r10, r5, lsl #0x8
    streqh r10, [r1], #0x2
    subs r6, r6, #0x1
L_01ff82a8:
    movs r11, r6, lsr #0x1
    beq L_01ff82f0
    tst ip, #0x1
    bne L_01ff82cc
L_01ff82b8:
    ldrh r5, [r7], #0x2
    strh r5, [r1], #0x2
    subs r11, r11, #0x1
    bne L_01ff82b8
    b L_01ff82e8
L_01ff82cc:
    ldrh r5, [r7], #0x2
    add r5, r10, r5, lsl #0x8
    strh r5, [r1], #0x2
    mov r10, r5, lsr #0x10
    subs r11, r11, #0x1
    bne L_01ff82cc
    mov ip, #0x1
L_01ff82e8:
    tst r6, #0x1
    beq L_01ff8140
L_01ff82f0:
    ldrb r5, [r7], #0x1
    eors ip, ip, #0x1
    movne r10, r5
    addeq r10, r10, r5, lsl #0x8
    streqh r10, [r1], #0x2
    b L_01ff8140
L_01ff8308:
    tst ip, #0x1
    strneb r10, [r1], #0x1
    add sp, sp, #0x24
    ldmfd sp!, {r0, r2, r4, r5, r6, r7, r8, r9, r10, r11, ip, lr}
    cmp r2, #0x0
    bxeq lr
    subs r1, r1, r0
    str r1, [r2, #0x0]
    bx lr
    andeq r0, r0, r0
}
// clang-format on
