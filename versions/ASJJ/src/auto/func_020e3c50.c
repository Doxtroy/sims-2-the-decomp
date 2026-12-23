/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: pixel copy loop of the asm blitters func_020e3924/4224/4618: `push {r4-..}` without lr, then `pop; mov pc, lr` (only
// these two of the 5010 ARM functions of the game; the compiler pops into pc in this library), saves registers while lr stays
// unused and r0/ip are free
// clang-format off
asm void func_020e3c50(void) {
    stmfd sp!, {r4, r5, r6, r7, r8, r9}
    sub r4, r3, r2
    movs r5, r4, lsr #0x3
    and r4, r4, #0x7
    beq L_020e41b8
L_020e4178:
    ldr r8, [r2], #0x4
    ldr r9, [r2], #0x4
    mov r6, r8, lsl #0x10
    mov r8, r8, lsr #0x10
    orr r6, r6, r6, lsr #0x10
    orr r8, r8, r8, lsl #0x10
    mov r7, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    orr r7, r7, r7, lsr #0x10
    orr r9, r9, r9, lsl #0x10
    subs r5, r5, #0x1
    str r6, [r1], #0x4
    str r8, [r1], #0x4
    str r7, [r1], #0x4
    str r9, [r1], #0x4
    bne L_020e4178
L_020e41b8:
    tst r4, #0x4
    beq L_020e41dc
    ldr r8, [r2], #0x4
    mov r6, r8, lsl #0x10
    mov r8, r8, lsr #0x10
    orr r6, r6, r6, lsr #0x10
    orr r8, r8, r8, lsl #0x10
    str r6, [r1], #0x4
    str r8, [r1], #0x4
L_020e41dc:
    tst r4, #0x2
    ldrneh r8, [r2], #0x2
    orrne r8, r8, r8, lsl #0x10
    strne r8, [r1], #0x4
    mov r0, r1
    ldmfd sp!, {r4, r5, r6, r7, r8, r9}
    mov pc, lr
}
// clang-format on
