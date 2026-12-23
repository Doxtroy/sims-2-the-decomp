/* compiler: 1.2/sp2p3 */
extern char data_02142408[];
extern char data_02142708[];
#include "m2c.h"

// ASM: audio mixer driver: calls the hand-asm loops with inputs in r8-r11 and inline data after the call, ldm lr! return,
// clz/smlal
// clang-format off
asm void func_01ff8330(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    mov r10, r0
    ldr ip, [pc, #380]
    ldrb r11, [ip, #0x10]
    cmp r11, #0x0
    beq L_01ff86fc
    ldr r0, [ip, #0x0]
    ldr r1, [ip, #0x4]
    add r0, r0, r1, lsl #0x1
    ldr r4, [ip, #0x8]
    ldr r5, [ip, #0xc]
    add r1, r0, r10, lsl #0x1
    tst r5, #0x10
    ldrne r2, [pc, #340]
    ldrne r3, [pc, #340]
    ldreq r3, [pc, #340]
    mov lr, sp
    stmfd sp!, {r0, r1, r2, r3, r4}
    ldr ip, [pc, #332]
    add ip, ip, r11, lsl #0x4
    add ip, ip, r11, lsl #0x3
L_01ff8384:
    ldmea ip!, {r0, r1, r2, r4, r5, r6}
    cmp r0, #0x0
    beq L_01ff8404
    tst r0, #0x80000000
    movne r4, r4, lsr #0x8
    bicne r4, r4, #0xff00
L_01ff839c:
    mov r8, r1
    mov r7, #0x0
    smlal r8, r7, r2, r10
    mov r7, r7, lsl #0x2
    orrs r7, r7, r8, lsr #0x1e
    bne L_01ff8418
L_01ff83b4:
    add r7, r0, r8, asr #0x10
    mov r8, r8, lsl #0x10
    mov r8, r8, lsr #0x10
    cmp r2, #0x0
    blt L_01ff8430
    cmp r7, r5
    bge L_01ff844c
L_01ff83d0:
    stmia ip, {r7, r8}
    cmp r4, #0x0
    beq L_01ff8404
    ldr r3, [pc, #236]
    cmp r2, #0x10000
    addlo r1, r2, r1, lsl #0x10
    movlo r2, r4
    addlo r3, r3, #0x8
    ldr r3, [r3, r0, lsr #0x1d]
    movlo r5, r0, lsr #0x1f
    movlo r0, r0, lsl r5
    stmlofd sp!, {r0, r1, r2, r3}
    stmhsfd sp!, {r0, r1, r2, r3, r4}
L_01ff8404:
    subs r11, r11, #0x1
    bne L_01ff8384
    ldr ip, [lr, #-0x4]!
    cmp r11, #0x1
    b L_01ff86c0
L_01ff8418:
    cmp r2, #0x0
    bge L_01ff8428
    cmn r7, #0x1
    bge L_01ff83b4
L_01ff8428:
    mov r2, r2, asr #0x1
    b L_01ff839c
L_01ff8430:
    cmp r7, r5
    blt L_01ff844c
    b L_01ff83d0
L_01ff843c:
    sub r7, r7, r6
    cmp r7, r5
    ble L_01ff843c
    b L_01ff848c
L_01ff844c:
    add r0, r0, r1, asr #0x10
    mov r1, r1, lsl #0x10
    mov r1, r1, lsr #0x10
    sub r3, r0, r5
    add r1, r1, r3, lsl #0x10
    mov r0, r5
    cmp r6, #0x0
    beq L_01ff849c
    ldr r3, [pc, #96]
    cmp r2, #0x0
    addlt r3, r3, #0x8
    ldr r3, [r3, r0, lsr #0x1d]
    blt L_01ff843c
L_01ff8480:
    sub r7, r7, r6
    cmp r7, r5
    bge L_01ff8480
L_01ff848c:
    stmia ip, {r7, r8}
    cmp r4, #0x0
    stmnefd sp!, {r0, r1, r2, r3, r4, r6}
    b L_01ff8404
L_01ff849c:
    str r6, [ip, #0x0]
    ldr r3, [pc, #48]
    cmp r2, #0x0
    addlt r3, r3, #0x8
    ldr r3, [r3, r0, lsr #0x1d]
    cmp r4, #0x0
    stmnefd sp!, {r0, r1, r2, r3, r4}
    b L_01ff8404
L_01ff84bc:
    dcd data_02142708
L_01ff84c0:
    dcd 0x1ff8704
L_01ff84c4:
    dcd 0x1ff84dc
L_01ff84c8:
    dcd 0x1ff85f0
L_01ff84cc:
    dcd data_02142408
L_01ff84d0:
    dcd 0x2001104
L_01ff84d4:
    dcd 0x2001124
L_01ff84d8:
    dcd 0x2001114
    sub r11, r4, r5
    swp r11, r11, [r10]
    sub ip, r0, r1
    add r4, r4, ip
    mov r4, r4, asr #0x6
    cmp r4, #0x7f00
    movgt r4, #0x7f00
    cmnlt r4, #0x7f00
    mvnlt r4, #0x7f00
    strh r4, [r8, #0x4]
    sub r5, r5, ip
    mov r5, r5, asr #0x6
    cmp r5, #0x7f00
    movgt r5, #0x7f00
    cmnlt r5, #0x7f00
    mvnlt r5, #0x7f00
    add r0, r0, r11
    mov r0, r0, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x7f00
    mvnlt r0, #0x7f00
    strh r0, [r8], #0x8
    sub r1, r1, r11
    mov r1, r1, asr #0x6
    cmp r1, #0x7f00
    movgt r1, #0x7f00
    cmnlt r1, #0x7f00
    mvnlt r1, #0x7f00
    ldr r11, [r10, #0x4]
    sub r0, r2, r3
    add r4, r6, r0
    mov r4, r4, asr #0x6
    cmp r4, #0x7f00
    movgt r4, #0x7f00
    cmnlt r4, #0x7f00
    mvnlt r4, #0x7f00
    strh r4, [r8, #-0x2]
    sub r6, r6, r7
    str r6, [r10, #0x4]
    sub r7, r7, r0
    mov r7, r7, asr #0x6
    cmp r7, #0x7f00
    movgt r7, #0x7f00
    cmnlt r7, #0x7f00
    mvnlt r7, #0x7f00
    add r2, r2, r11
    mov r2, r2, asr #0x6
    cmp r2, #0x7f00
    movgt r2, #0x7f00
    cmnlt r2, #0x7f00
    mvnlt r2, #0x7f00
    strh r2, [r8, #-0x6]
    sub r3, r3, r11
    mov r3, r3, asr #0x6
    cmp r3, #0x7f00
    movgt r3, #0x7f00
    cmnlt r3, #0x7f00
    mvnlt r3, #0x7f00
    add r0, r8, #0x1000
    strh r1, [r0, #-0x8]
    strh r3, [r0, #-0x6]
    strh r5, [r0, #-0x4]
    strh r7, [r0, #-0x2]
    ldr ip, [lr, #0x0]
    cmp r8, r9
    strlt r8, [lr, #-0x10]
    blt L_01ff86c0
    b L_01ff86f0
    add r10, r8, #0x1000
    mov r0, r0, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r8], #0x2
    mov r0, r2, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r8], #0x2
    mov r0, r4, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r8], #0x2
    mov r0, r6, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r8], #0x2
    mov r0, r1, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r10], #0x2
    mov r0, r3, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r10], #0x2
    mov r0, r5, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r10], #0x2
    mov r0, r7, asr #0x6
    cmp r0, #0x7f00
    movgt r0, #0x7f00
    cmnlt r0, #0x8000
    mvnlt r0, #0x7f00
    strh r0, [r10], #0x2
    ldr ip, [lr, #0x0]
    cmp r8, r9
    strlt r8, [lr, #-0x10]
L_01ff86c0:
    ldrltb r0, [ip], #0xd
    ldrltb r1, [ip], #0xd
    ldrltb r2, [ip], #0xd
    ldrltb r3, [ip], #0xd
    ldrltb r4, [ip], #0xd
    ldrltb r5, [ip], #0xd
    ldrltb r6, [ip], #0xd
    ldrltb r7, [ip], #0xd
    biclt ip, ip, #0x100
    strlt ip, [lr, #0x0]
    movlt lr, sp
    ldmltia lr!, {r8, r9, r10, pc}
L_01ff86f0:
    add sp, lr, #0x4
    ldr r11, [pc, #-576]
    str ip, [r11, #0x8]
L_01ff86fc:
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    bx lr
}
// clang-format on
