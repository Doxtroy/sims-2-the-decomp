/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

// ASM: NitroSDK MI_UncompressRL16 (Thumb): the branch uses the carry left by `lsr r3, r6, #8`; same instructions as `asm void
// MI_UncompressRL16` in pret/pmd-sky and RushRE/SonicRushAdventure-Decomp, lib/NitroSDK/src/mi/mi_uncompress.c
// clang-format off
asm void func_020fce40(register const void *src, register void *dst)
{
    push {r4-r7}
    sub sp, #0xc
    mov r7, #0x0
    ldmia r0!, {r3}
    lsr r5, r3, #0x8
    mov r4, #0x0
@L020fcf88:
    cmp r5, #0x0
    ble @L020fcfde
    ldrb r3, [r0, #0x0]
    str r3, [sp, #0x4]
    add r0, #0x1
    ldr r3, [sp, #0x4]
    lsl r2, r3, #0x19
    lsr r2, r2, #0x19
    ldr r6, [sp, #0x4]
    lsr r3, r6, #0x8
    bcs @L020fcfbc
    add r2, #0x1
    sub r5, r5, r2
@L020fcfa2:
    ldrb r6, [r0, #0x0]
    lsl r6, r4
    orr r7, r6
    add r0, #0x1
    mov r3, #0x8
    eor r4, r3
    bne @L020fcfb6
    strh r7, [r1, #0x0]
    add r1, #0x2
    mov r7, #0x0
@L020fcfb6:
    sub r2, r2, #0x1
    bgt @L020fcfa2
    b @L020fcf88
@L020fcfbc:
    add r2, #0x3
    sub r5, r5, r2
    ldrb r6, [r0, #0x0]
    str r6, [sp, #0x8]
    add r0, #0x1
@L020fcfc6:
    ldr r6, [sp, #0x8]
    lsl r6, r4
    orr r7, r6
    mov r3, #0x8
    eor r4, r3
    bne @L020fcfd8
    strh r7, [r1, #0x0]
    add r1, #0x2
    mov r7, #0x0
@L020fcfd8:
    sub r2, r2, #0x1
    bgt @L020fcfc6
    b @L020fcf88
@L020fcfde:
    add sp, #0xc
    pop {r4-r7}
    bx lr
}
// clang-format on
