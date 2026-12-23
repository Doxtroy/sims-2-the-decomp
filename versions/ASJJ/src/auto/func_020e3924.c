/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: video frame blit: allocates its frame with `str r0, [sp, #-0xc]!`: in the 5010 ARM functions of the game only this
// family and the hand-asm func_0200160c do it, the compiler never does
extern char data_02142b80[];
// clang-format off
asm void func_020e3924(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0x4
    ldr r11, [r0, #0x4]
    ldr r10, [r0, #0x8]
    ldr r9, [r0, #0xc]
    ldr r7, [r0, #0x0]
    ldr r8, [r0, #0x10]
    str r0, [sp, #-0xc]!
    mov r6, r1
    str lr, [sp, #0x8]
    ldr r5, =0x68104a89
    ldr r4, =data_02142b80
    ldr r4, [r4, #0x0]
    add r4, r4, r4
    ldr r0, =0x1140114
    ldr lr, =0x2d802d8
    ldr ip, =0x3440344
    add r4, r4, r0
    cmp r6, #0x1
    eorne r0, r2, r6
    andne r0, r0, #0x1
    subne r6, r6, r0
    sub r0, r1, r6
    str r0, [sp, #0x4]
    tst r6, #0x1
    mov r6, r6, lsr #0x1
    beq L_020e3f58
    and r0, r2, #0x1
    mov r0, r0, lsl #0x4
    ldrb r3, [r11], #0x1
    ldrb r2, [r10], #0x1
    ldrb r1, [r9], #0x1
    and r3, r3, #0xff
    mov r3, r3, lsl #0x3
    smulwt r2, r2, r5
    smulwb r3, r3, r5
    smulwt r1, r1, r5
    mov r0, r4, ror r0
    add r3, r3, r4, ror r0
    add r0, r3, r2, lsl #0x3
    add r2, r1, r2, lsl #0x1
    add r1, r1, r1, lsl #0x2
    add r1, r3, r1, lsl #0x1
    subs r0, r0, lr
    tst r0, #0x8000
    movne r0, #0x0
    subs r1, r1, ip
    tst r1, #0x8000
    mov r1, r0
    subs r2, r3, r2, lsl #0x1
    tst r2, #0x8000
    mov r2, r0
    mov r0, r0, lsr #0x4
    mov r1, r1, lsr #0x4
    mov r2, r2, lsr #0x4
    and r0, r0, #0xff
    and r1, r1, #0xff
    and r2, r2, #0xff
    cmp r0, #0x1f
    movgt r0, #0x1f
    cmp r1, #0x1f
    mov r1, r0
    cmp r2, #0x1f
    mov r2, r0
    ldrb r3, [r8], #0x1
    bic r3, r3, #0x7f
    orr r0, r0, r1, lsl #0xa
    orr r0, r0, r2, lsl #0x5
    orr r0, r0, r3, lsl #0x8
    cmp r6, #0x0
    strh r0, [r7], #0x2
    beq L_020e406c
L_020e3f58:
    add r4, r4, #0x800
L_020e3f5c:
    ldrh r3, [r11], #0x2
    ldrb r2, [r10], #0x1
    mov r0, r3, lsr #0x8
    ldrb r1, [r9], #0x1
    and r3, r3, #0xff
    mov r0, r0, lsl #0x3
    mov r3, r3, lsl #0x3
    smulwt r2, r2, r5
    smulwb r3, r3, r5
    smulwb r0, r0, r5
    smulwt r1, r1, r5
    orr r3, r3, r0, lsl #0x10
    orr r2, r2, r2, lsl #0x10
    orr r1, r1, r1, lsl #0x10
    add r3, r3, r4
    add r0, r3, r2, lsl #0x3
    add r2, r1, r2, lsl #0x1
    add r1, r1, r1, lsl #0x2
    add r1, r3, r1, lsl #0x1
    subs r0, r0, lr
    andlt r0, r0, #0xff0
    subs r1, r1, ip
    andlt r1, r1, #0xff0
    subs r2, r3, r2, lsl #0x1
    andlt r2, r2, #0xff0
    tst r0, #0x800
    andeq r0, r0, #0xff00000
    tst r2, #0x800
    andeq r2, r2, #0xff00000
    tst r1, #0x800
    andeq r1, r1, #0xff00000
    mov r3, #0xf000
    mov r0, r0, lsr #0x4
    orr r3, r3, #0x80
    mov r1, r1, lsr #0x4
    mov r2, r2, lsr #0x4
    bic r0, r0, r3
    bic r1, r1, r3
    bic r2, r2, r3
    mov r3, #0x1f0000
    cmp r0, #0x1f0000
    bicgt r0, r0, #0xfe00000
    orrgt r0, r0, #0x1f0000
    cmp r2, #0x1f0000
    bicgt r2, r2, #0xfe00000
    orrgt r2, r2, #0x1f0000
    cmp r1, #0x1f0000
    bicgt r1, r1, #0xfe00000
    orrgt r1, r1, #0x1f0000
    cmp r3, r0, lsl #0x10
    biclt r0, r0, #0xfe0
    orrlt r0, r0, #0x1f
    cmp r3, r2, lsl #0x10
    biclt r2, r2, #0xfe0
    orrlt r2, r2, #0x1f
    cmp r3, r1, lsl #0x10
    biclt r1, r1, #0xfe0
    orrlt r1, r1, #0x1f
    ldrh r3, [r8], #0x2
    orr r0, r0, r1, lsl #0xa
    ldr r1, =0x80008000
    orr r3, r3, r3, lsl #0x10
    orr r0, r0, r2, lsl #0x5
    and r3, r3, r1
    subs r6, r6, #0x1
    orr r0, r0, r3, lsl #0x8
    str r0, [r7], #0x4
    bne L_020e3f5c
L_020e406c:
    ldr r0, [sp, #0x0]
    str r11, [r0, #0x4]
    str r10, [r0, #0x8]
    str r9, [r0, #0xc]
    str r7, [r0, #0x0]
    str r8, [r0, #0x10]
    ldr r0, [sp, #0x4]
    ldr lr, [sp, #0x8]
    add sp, sp, #0xc
    add sp, sp, #0x4
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11, pc}
}
// clang-format on
