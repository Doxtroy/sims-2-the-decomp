/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: soft-float _fdiv: reciprocal table inside the code read through pc (sub r0, pc, #0x94), clz
// clang-format off
asm void func_0210e964(void) {
    stmfd sp!, {lr}
    mov ip, #0xff
    ands r3, ip, r0, lsr #0x17
    cmpne r3, #0xff
    beq L_0210f04c
    ands ip, ip, r1, lsr #0x17
    cmpne ip, #0xff
    beq L_0210f088
    orr r1, r1, #0x800000
    orr r0, r0, #0x800000
    bic r2, r0, #0xff000000
    bic lr, r1, #0xff000000
L_0210eea8:
    cmp r2, lr
    movlo r2, r2, lsl #0x1
    sublo r3, r3, #0x1
    teq r0, r1
    sub r0, pc, #0x94
    ldrb r1, [r0, lr, lsr #0xf]
    rsb lr, lr, #0x0
    mov r0, lr, asr #0x1
    mul r0, r1, r0
    add r0, r0, #0x80000000
    mov r0, r0, lsr #0x6
    mul r0, r1, r0
    mov r0, r0, lsr #0xe
    mul r1, lr, r0
    sub ip, r3, ip
    mov r1, r1, lsr #0xc
    mul r1, r0, r1
    mov r0, r0, lsl #0xe
    add r0, r0, r1, lsr #0xf
    umull r1, r0, r2, r0
    mov r3, r0
    orrmi r0, r0, #0x80000000
    adds ip, ip, #0x7e
    bmi L_0210f150
    cmp ip, #0xfe
    bge L_0210f204
    add r0, r0, ip, lsl #0x17
    mov ip, r1, lsr #0x1c
    cmp ip, #0x7
    beq L_0210f02c
    add r0, r0, r1, lsr #0x1f
    ldmfd sp!, {lr}
    bx lr
L_0210ef2c:
    dcd 0xfdfeffff
    dcd 0xf9fafbfc
    dcd 0xf5f6f7f8
    dcd 0xf1f2f3f4
    dcd 0xeeeff0f0
    dcd 0xeaebeced
    dcd 0xe7e8e9ea
    dcd 0xe4e5e6e6
    dcd 0xe1e2e2e3
    dcd 0xdedfdfe0
    dcd 0xdbdcdcdd
    dcd 0xd8d9d9da
    dcd 0xd5d6d7d7
    dcd 0xd2d3d4d4
    dcd 0xd0d0d1d2
    dcd 0xcdcececf
    dcd 0xcbcbcccc
    dcd 0xc8c9c9ca
    dcd 0xc6c6c7c8
    dcd 0xc3c4c5c5
    dcd 0xc1c2c2c3
    dcd 0xbfbfc0c0
    dcd 0xbdbdbebe
    dcd 0xbabbbcbc
    dcd 0xb8b9b9ba
    dcd 0xb6b7b7b8
    dcd 0xb4b5b5b6
    dcd 0xb2b3b3b4
    dcd 0xb0b1b1b2
    dcd 0xafafafb0
    dcd 0xadadaeae
    dcd 0xababacac
    dcd 0xa9aaaaaa
    dcd 0xa7a8a8a9
    dcd 0xa6a6a7a7
    dcd 0xa4a4a5a5
    dcd 0xa2a3a3a4
    dcd 0xa1a1a2a2
    dcd 0x9fa0a0a0
    dcd 0x9e9e9e9f
    dcd 0x9c9d9d9d
    dcd 0x9b9b9b9c
    dcd 0x999a9a9a
    dcd 0x98989999
    dcd 0x96979798
    dcd 0x95959696
    dcd 0x94949495
    dcd 0x92939393
    dcd 0x91919292
    dcd 0x90909191
    dcd 0x8f8f8f90
    dcd 0x8d8e8e8e
    dcd 0x8c8c8d8d
    dcd 0x8b8b8c8c
    dcd 0x8a8a8a8b
    dcd 0x8989898a
    dcd 0x88888888
    dcd 0x86878787
    dcd 0x85868686
    dcd 0x84858585
    dcd 0x83838484
    dcd 0x82828383
    dcd 0x81818282
    dcd 0x80808181
L_0210f02c:
    mov r1, r3, lsl #0x1
    add r1, r1, #0x1
    rsb lr, lr, #0x0
    mul r1, lr, r1
    cmp r1, r2, lsl #0x18
    addmi r0, r0, #0x1
    ldmfd sp!, {lr}
    bx lr
L_0210f04c:
    eor lr, r0, r1
    and lr, lr, #0x80000000
    cmp r3, #0x0
    beq L_0210f0a4
    movs r0, r0, lsl #0x9
    bne L_0210f1ec
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x9
    ands ip, ip, #0xff
    beq L_0210f1dc
    cmp ip, #0xff
    blt L_0210f1dc
    cmp r1, #0x0
    beq L_0210f1f8
    b L_0210f1d4
L_0210f088:
    eor lr, r0, r1
    and lr, lr, #0x80000000
    cmp ip, #0x0
    beq L_0210f108
L_0210f098:
    movs r1, r1, lsl #0x9
    bne L_0210f1d4
    b L_0210f224
L_0210f0a4:
    movs r2, r0, lsl #0x9
    beq L_0210f0d8
    clz r3, r2
    movs r2, r2, lsl r3
    rsb r3, r3, #0x0
    mov r2, r2, lsr #0x8
    ands ip, ip, r1, lsr #0x17
    beq L_0210f130
    cmp ip, #0xff
    beq L_0210f098
    orr r1, r1, #0x800000
    bic lr, r1, #0xff000000
    b L_0210eea8
L_0210f0d8:
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #0x9
    ands ip, ip, #0xff
    beq L_0210f0fc
    cmp ip, #0xff
    blt L_0210f224
    cmp r1, #0x0
    beq L_0210f224
    b L_0210f1d4
L_0210f0fc:
    cmp r1, #0x0
    beq L_0210f1f8
    b L_0210f224
L_0210f108:
    movs ip, r1, lsl #0x9
    beq L_0210f1dc
    mov lr, ip
    clz ip, lr
    movs lr, lr, lsl ip
    rsb ip, ip, #0x0
    mov lr, lr, lsr #0x8
    orr r0, r0, #0x800000
    bic r2, r0, #0xff000000
    b L_0210eea8
L_0210f130:
    movs ip, r1, lsl #0x9
    beq L_0210f1dc
    mov lr, ip
    clz ip, lr
    movs lr, lr, lsl ip
    rsb ip, ip, #0x0
    mov lr, lr, lsr #0x8
    b L_0210eea8
L_0210f150:
    and r0, r0, #0x80000000
    cmn ip, #0x18
    beq L_0210f1c4
    bmi L_0210f21c
    add r1, ip, #0x17
    mov r2, r2, lsl r1
    rsb ip, ip, #0x0
    mov r3, r3, lsr ip
    orr r0, r0, r3
    rsb lr, lr, #0x0
    mul r1, lr, r3
    cmp r1, r2
    ldmeqfd sp!, {lr}
    bxeq lr
    add r1, r1, lr
    cmp r1, r2
    beq L_0210f1b8
    addmi r0, r0, #0x1
    subpl r1, r1, lr
    add r1, lr, r1, lsl #0x1
    cmp r1, r2, lsl #0x1
    and r3, r0, #0x1
    addmi r0, r0, #0x1
    addeq r0, r0, r3
    ldmfd sp!, {lr}
    bx lr
L_0210f1b8:
    add r0, r0, #0x1
    ldmfd sp!, {lr}
    bx lr
L_0210f1c4:
    cmn r2, lr
    addne r0, r0, #0x1
    ldmfd sp!, {lr}
    bx lr
L_0210f1d4:
    mov r0, r1
    b L_0210f1ec
L_0210f1dc:
    mov r0, #0xff000000
    orr r0, lr, r0, lsr #0x1
    ldmfd sp!, {lr}
    bx lr
L_0210f1ec:
    mvn r0, #0x80000000
    ldmfd sp!, {lr}
    bx lr
L_0210f1f8:
    mvn r0, #0x80000000
    ldmfd sp!, {lr}
    bx lr
L_0210f204:
    tst r0, #0x80000000
    mov r0, #0xff000000
    movne r0, r0, asr #0x1
    moveq r0, r0, lsr #0x1
    ldmfd sp!, {lr}
    bx lr
L_0210f21c:
    ldmfd sp!, {lr}
    bx lr
L_0210f224:
    mov r0, lr
    ldmfd sp!, {lr}
    bx lr
}
// clang-format on
