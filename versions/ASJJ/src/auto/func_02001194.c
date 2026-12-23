/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call)
// clang-format off
asm void func_02001194(void) {
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    ldr r8, [lr], #0x8
    adds r9, r9, r10
    add ip, ip, r11, lsl #0xf
    ldrlt r10, [lr, #-0x4]
    smlawb r0, ip, r8, r0
    smlawt r1, ip, r8, r1
    ldr r8, [lr, #-0x18]
L_020011cc:
    subles r9, r9, r10, lsl #0x10
    blt L_020011cc
    ldr r10, [lr, #-0x10]
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    ldr r8, [lr, #-0x8]
    adds r9, r9, r10
    add ip, ip, r11, lsl #0xf
    ldrlt r10, [lr, #-0x4]
    smlawb r2, ip, r8, r2
    smlawt r3, ip, r8, r3
    ldr r8, [lr, #-0x18]
L_02001210:
    subles r9, r9, r10, lsl #0x10
    blt L_02001210
    ldr r10, [lr, #-0x10]
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    ldr r8, [lr, #-0x8]
    adds r9, r9, r10
    add ip, ip, r11, lsl #0xf
    ldrlt r10, [lr, #-0x4]
    smlawb r4, ip, r8, r4
    smlawt r5, ip, r8, r5
    ldr r8, [lr, #-0x18]
L_02001254:
    subles r9, r9, r10, lsl #0x10
    blt L_02001254
    ldr r10, [lr, #-0x10]
    add ip, r8, r9, asr #0x10
    ldrsb r11, [ip, #0x0]
    ldrsb ip, [ip, #0x1]
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r8, ip
    ldr r8, [lr, #-0x8]
    adds r9, r9, r10
    add ip, ip, r11, lsl #0xf
    ldrlt r10, [lr, #-0x4]
    smlawb r6, ip, r8, r6
    smlawt r7, ip, r8, r7
L_02001294:
    subles r9, r9, r10, lsl #0x10
    blt L_02001294
    str r9, [lr, #-0x14]
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
