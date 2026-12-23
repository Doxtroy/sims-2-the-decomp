/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: audio mixer inner loop: inputs in r8-r11 and lr, writes r4-r11 without saving them, returns with ldm lr!,{...,pc}
// (inline data after the call)
// clang-format off
asm void func_01ff8b58(void) {
    ldrsh r11, [r8, #0x0]
    ldrsh ip, [r8, #0x2]!
    str lr, [sp, #-0x4]!
    mov lr, r9, lsr #0x10
    mov r11, r11, lsl #0x10
    sub ip, ip, r11, asr #0x10
    mla lr, ip, lr, r11
    adds r9, r9, r9, lsl #0x10
    addhs r11, ip, r11, asr #0x10
    ldrhssh ip, [r8, #0x2]!
    smlawb r0, lr, r10, r0
    smlawt r1, lr, r10, r1
    mov lr, r9, lsr #0x10
    movhs r11, r11, lsl #0x10
    subhs ip, ip, r11, asr #0x10
    mla lr, ip, lr, r11
    adds r9, r9, r9, lsl #0x10
    addhs r11, ip, r11, asr #0x10
    ldrhssh ip, [r8, #0x2]!
    smlawb r2, lr, r10, r2
    smlawt r3, lr, r10, r3
    mov lr, r9, lsr #0x10
    movhs r11, r11, lsl #0x10
    subhs ip, ip, r11, asr #0x10
    mla lr, ip, lr, r11
    adds r9, r9, r9, lsl #0x10
    addhs r11, ip, r11, asr #0x10
    ldrhssh ip, [r8, #0x2]!
    smlawb r4, lr, r10, r4
    smlawt r5, lr, r10, r5
    mov lr, r9, lsr #0x10
    movhs r11, r11, lsl #0x10
    subhs ip, ip, r11, asr #0x10
    mla r11, ip, lr, r11
    adds r9, r9, r9, lsl #0x10
    sublo r8, r8, #0x2
    ldr lr, [sp], #0x4
    smlawb r6, r11, r10, r6
    smlawt r7, r11, r10, r7
    str r8, [lr, #-0x10]
    str r9, [lr, #-0xc]
    ldmia lr!, {r8, r9, r10, pc}
}
// clang-format on
