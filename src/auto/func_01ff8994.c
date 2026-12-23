/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call), stores into the word before its own code (str r8, [pc, #-N])
// clang-format off
asm void func_01ff8994(void) {
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    str lr, [sp, #-0x4]!
    str r8, [pc, #-28]
    ldr lr, [lr, #0x0]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    adds r9, r9, r10
    ldr r8, [pc, #-56]
    add ip, ip, r11, lsl #0xf
    bpl L_01ff8a68
    smlawb r0, ip, lr, r0
    smlawt r1, ip, lr, r1
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    adds r9, r9, r10
    ldr r8, [pc, #-108]
    add ip, ip, r11, lsl #0xf
    bpl L_01ff8a68
    smlawb r2, ip, lr, r2
    smlawt r3, ip, lr, r3
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    adds r9, r9, r10
    ldr r8, [pc, #-160]
    add ip, ip, r11, lsl #0xf
    bpl L_01ff8a68
    smlawb r4, ip, lr, r4
    smlawt r5, ip, lr, r5
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    adds r9, r9, r10
    add ip, ip, r11, lsl #0xf
    smlawbmi r6, ip, lr, r6
    smlawtmi r7, ip, lr, r7
L_01ff8a68:
    ldr lr, [sp], #0x4
    str r9, [lr, #-0xc]
    addpl r10, pc, #0x0
    strpl r10, [lr, #-0x4]
    add lr, lr, #0x4
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
