/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call), stores into the word before its own code (str r8, [pc, #-N])
// clang-format off
asm void func_01ff8d14(void) {
    add ip, r8, r9, asr #0x10
    ldrsh r11, [ip, ip]!
    ldrsh ip, [ip, #0x2]
    str r8, [pc, #-24]
    str lr, [sp, #-0x4]!
    ldr lr, [lr, #0x0]
    mov r8, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r8, r11
    adds r9, r9, r10
    ldrmi r8, [pc, #-60]
    smlawb r0, r11, lr, r0
    smlawt r1, r11, lr, r1
    addmi ip, r8, r9, asr #0x10
    ldrmish r11, [ip, ip]!
    ldrmish ip, [ip, #0x2]
    bpl L_01ff8df8
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r8, r11
    adds r9, r9, r10
    ldrmi r8, [pc, #-112]
    smlawb r2, ip, lr, r2
    smlawt r3, ip, lr, r3
    addmi ip, r8, r9, asr #0x10
    ldrmish r11, [ip, ip]!
    ldrmish ip, [ip, #0x2]
    bpl L_01ff8df8
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r8, r11
    adds r9, r9, r10
    ldrmi r8, [pc, #-164]
    smlawb r4, ip, lr, r4
    smlawt r5, ip, lr, r5
    addmi ip, r8, r9, asr #0x10
    ldrmish r11, [ip, ip]!
    ldrmish ip, [ip, #0x2]
    bpl L_01ff8df8
    mov r8, r9, lsl #0x10
    mov r8, r8, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r8, r11
    adds r9, r9, r10
    ldrmi r10, [sp], #0x4
    smlawb r6, ip, lr, r6
    smlawt r7, ip, lr, r7
    addmi lr, r10, #0x4
    strmi r9, [lr, #-0x10]
    ldmmiia lr!, {r8, r9, r10, pc}
L_01ff8df8:
    ldr lr, [sp], #0x4
    add r10, pc, #0x0
    str r10, [lr, #-0x4]
    add lr, lr, #0x4
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
