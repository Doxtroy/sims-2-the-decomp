/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: pixel copy loop of the asm blitters func_020e3e38/4224/4618: `push {r4-..}` without lr, then `pop; mov pc, lr` (only
// these two of the 5010 ARM functions of the game; the compiler pops into pc in this library), saves registers while lr stays
// unused
// clang-format off
asm void func_020e4508(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    sub r4, r3, r2
    movs r5, r4, lsr #0x3
    and r4, r4, #0x7
    beq L_020e457c
L_020e451c:
    ldr r8, [r2], #0x4
    ldr r9, [r2], #0x4
    mov r10, r8, lsl #0x10
    mov r11, r8, lsr #0x10
    mov ip, r9, lsl #0x10
    mov r0, r9, lsr #0x10
    and r6, r8, #0xff
    and r8, r8, #0xff000000
    and r7, r9, #0xff
    and r9, r9, #0xff000000
    orr r10, r10, r10, lsr #0x18
    orr r11, r11, r11, lsl #0x18
    orr ip, ip, ip, lsr #0x18
    orr r0, r0, r0, lsl #0x18
    orr r6, r6, r10, ror #0x8
    orr r8, r8, r11, ror #0x18
    orr r7, r7, ip, ror #0x8
    orr r9, r9, r0, ror #0x18
    subs r5, r5, #0x1
    str r6, [r1], #0x4
    str r8, [r1], #0x4
    str r7, [r1], #0x4
    str r9, [r1], #0x4
    bne L_020e451c
L_020e457c:
    tst r4, #0x4
    beq L_020e45b0
    ldr r8, [r2], #0x4
    mov r10, r8, lsl #0x10
    mov r11, r8, lsr #0x10
    and r6, r8, #0xff
    and r8, r8, #0xff000000
    orr r10, r10, r10, lsr #0x18
    orr r11, r11, r11, lsl #0x18
    orr r6, r6, r10, ror #0x8
    orr r8, r8, r11, ror #0x18
    str r6, [r1], #0x4
    str r8, [r1], #0x4
L_020e45b0:
    tst r4, #0x2
    beq L_020e45d0
    ldrh r8, [r2], #0x2
    mov r10, r8, lsl #0x10
    and r6, r8, #0xff
    orr r10, r10, r10, lsr #0x18
    orr r6, r6, r10, ror #0x8
    str r6, [r1], #0x4
L_020e45d0:
    tst r4, #0x2
    ldrneb r8, [r2], #0x1
    orrne r8, r8, r8, lsl #0x8
    strneh r8, [r1], #0x2
    mov r0, r1
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10, r11}
    mov pc, lr
}
// clang-format on
