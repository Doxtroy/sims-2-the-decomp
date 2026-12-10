/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct OamMgr {
    u8 *cur;
    u8 *disp;
    u8 bufA[0x800];
    u8 bufB[0x800];
    u8 pad[0x321];
    u8 n;
    u8 pad2[2];
} OamMgr;

typedef struct Slot {
    s32 arg;
    s32 flag;
} Slot;

typedef struct Sys {
    void (*cb)(void);
    s32 f4;
    s32 f8;
    Slot slot[2];
    s32 frame;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 toggle;
    u8 dirty[2];
    u8 frames;
    u8 cnt;
    u8 fps;
} Sys;

typedef struct Xfer {
    void *src;
    void *dst;
    u16 size;
    u8 x;
    u8 type;
} Xfer;

void func_020ed028(void);
void func_0204625c(s32 dma, void *src, void *dst, u32 size, s32 x);
void func_0203ead4(void);
void func_0203bca8(void);
void func_0203eb9c(void);
void *func_020462cc(void *dst, void *src, u32 size);
void func_020532d0(void *);
void func_020d5fbc(void);

extern s32 data_027e0000;
/* HW_DTCM: linker symbol at the DTCM start (a separate pool word from data_027e0000) */
extern void DTCM_DATA_START(void);
extern s32 data_027e0004;
extern Sys *data_027e00c4;
extern OamMgr data_0213af10[];
extern void (*data_021318c0[])(s32);
extern u8 data_0213e3d4;
extern s32 data_02139f40;
extern Xfer data_02139f44[];

void func_01ffb234(void) {
    s32 saved;
    s32 i;
    s32 j;
    Xfer *e;
    OamMgr *m;

    saved = data_027e0000;
    *(volatile u32 *) ((u32) DTCM_DATA_START + 0x3FF8) |= 1; /* OS_SetIrqCheckFlag(V_BLANK) */
    data_027e00c4->frame++;
    data_027e00c4->toggle ^= 1;
    data_027e00c4->frames++;
    if (data_027e00c4->frames >= 60) {
        data_027e00c4->fps    = data_027e00c4->cnt;
        data_027e00c4->cnt    = 0;
        data_027e00c4->frames = data_027e00c4->cnt;
    }
    if ((data_027e0004 & 0x200) != 0x200) {
        func_020ed028();
    }
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        if (data_027e00c4->dirty[i]) {
            m = &data_0213af10[i];
            if (m->disp == m->bufA) {
                func_0204625c(0, m->bufB + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                func_0204625c(0, m->bufA + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
            data_0213af10[data_027e0000].n = 0;
            func_0203ead4();
            data_0213af10[data_027e0000].disp = data_0213af10[data_027e0000].cur;
            if (data_0213af10[data_027e0000].cur == data_0213af10[data_027e0000].bufA) {
                data_0213af10[data_027e0000].cur = data_0213af10[data_027e0000].bufB;
            } else {
                data_0213af10[data_027e0000].cur = data_0213af10[data_027e0000].bufA;
            }
        } else {
            m = &data_0213af10[i];
            if (m->disp == m->bufA) {
                func_0204625c(0, m->bufA + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                func_0204625c(0, m->bufB + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
        }
    }
    if (data_027e00c4->cb != 0) {
        data_027e00c4->cb();
    }
    for (j = 0; j < 2; j++) {
        data_027e0000 = j;
        func_0203bca8();
        func_0203eb9c();
        if (data_027e00c4->slot[j].flag != 0) {
            data_027e00c4->slot[j].flag = 0;
            data_021318c0[j](data_027e00c4->slot[j].arg);
        }
        if (data_027e00c4->dirty[j]) {
            data_027e00c4->dirty[j] = 0;
        }
    }
    data_027e0000 = saved;
    func_020532d0(&data_0213e3d4);
    while (data_02139f40 != 0) {
        e = &data_02139f44[--data_02139f40];
        if (e->type == 4) {
            func_020462cc(e->dst, e->src, e->size);
        } else {
            func_0204625c(e->type, e->src, e->dst, e->size, e->x);
        }
    }
    func_020d5fbc();
}
