/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call)
// clang-format off
asm void func_01ff8a80(void) {
    add ip, r9, r10, lsl #0x2
    str ip, [lr, #-0xc]
    add r8, r8, r9, asr #0x10
    ldrsh r11, [r8, r8]!
    ldrsh ip, [r8, #0x2]
    mov r8, r8, lsr #0x1
    str lr, [sp, #-0x4]!
    ldr lr, [lr, #0x0]
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r9, r11
    add r9, r9, r10
    add r8, r8, r9, asr #0x10
    smlawb r0, r11, lr, r0
    smlawt r1, r11, lr, r1
    ldrsh r11, [r8, r8]!
    ldrsh ip, [r8, #0x2]
    mov r8, r8, lsr #0x1
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r9, r11
    add r9, r9, r10
    add r8, r8, r9, asr #0x10
    smlawb r2, r11, lr, r2
    smlawt r3, r11, lr, r3
    ldrsh r11, [r8, r8]!
    ldrsh ip, [r8, #0x2]
    mov r8, r8, lsr #0x1
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r9, r11
    add r9, r9, r10
    add r8, r8, r9, asr #0x10
    smlawb r4, r11, lr, r4
    smlawt r5, r11, lr, r5
    ldrsh r11, [r8, r8]!
    ldrsh ip, [r8, #0x2]
    mov r8, r8, lsr #0x1
    mov r9, r9, lsl #0x10
    mov r9, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla r11, ip, r9, r11
    ldr r8, [sp], #0x4
    smlawb r6, r11, lr, r6
    smlawt r7, r11, lr, r7
    add lr, r8, #0x4
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
