/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call)
// clang-format off
asm void func_01ff870c(void) {
    add r8, r8, r9, asr #0x10
    ldrsb r11, [r8, #0x0]
    ldrsb ip, [r8, #0x1]
    str lr, [sp, #-0x4]!
    ldr lr, [lr, #0x0]
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r9, ip
    add r9, r10, r9, lsl #0x1
    add ip, ip, r11, lsl #0xf
    smlawb r0, ip, lr, r0
    smlawt r1, ip, lr, r1
    add r8, r8, r9, asr #0x10
    ldrsb r11, [r8, #0x0]
    ldrsb ip, [r8, #0x1]
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r9, ip
    add r9, r10, r9, lsl #0x1
    add ip, ip, r11, lsl #0xf
    smlawb r2, ip, lr, r2
    smlawt r3, ip, lr, r3
    add r8, r8, r9, asr #0x10
    ldrsb r11, [r8, #0x0]
    ldrsb ip, [r8, #0x1]
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x11
    sub ip, ip, r11
    smulbb ip, r9, ip
    add r9, r10, r9, lsl #0x1
    add ip, ip, r11, lsl #0xf
    smlawb r4, ip, lr, r4
    smlawt r5, ip, lr, r5
    add r8, r8, r9, asr #0x10
    ldrsb r11, [r8, #0x0]
    ldrsb ip, [r8, #0x1]
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x11
    add r10, r10, r9, lsl #0x1
    sub ip, ip, r11
    smulbb ip, r9, ip
    ldr r9, [sp], #0x4
    add ip, ip, r11, lsl #0xf
    smlawb r6, ip, lr, r6
    smlawt r7, ip, lr, r7
    add lr, r9, #0x4
    str r8, [lr, #-0x14]
    str r10, [lr, #-0x10]
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
