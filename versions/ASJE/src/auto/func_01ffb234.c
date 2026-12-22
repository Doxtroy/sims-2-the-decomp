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

void func_020eceec(void);
void func_020461e4(s32 dma, void *src, void *dst, u32 size, s32 x);
void func_0203ea5c(void);
void func_0203bc30(void);
void func_0203eb24(void);
void *func_02046254(void *dst, void *src, u32 size);
void func_02053258(void *);
void func_020d5e80(void);

extern s32 data_027e0000;
/* HW_DTCM: linker symbol at the DTCM start (a separate pool word from data_027e0000) */
extern void DTCM_DATA_START(void);
extern s32 data_027e0004;
extern Sys *data_027e00c4;
extern OamMgr data_0213add0[];
extern void (*data_02131780[])(s32);
extern u8 data_0213e294;
extern s32 data_02139e00;
extern Xfer data_02139e04[];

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
        func_020eceec();
    }
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        if (data_027e00c4->dirty[i]) {
            m = &data_0213add0[i];
            if (m->disp == m->bufA) {
                func_020461e4(0, m->bufB + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                func_020461e4(0, m->bufA + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
            data_0213add0[data_027e0000].n = 0;
            func_0203ea5c();
            data_0213add0[data_027e0000].disp = data_0213add0[data_027e0000].cur;
            if (data_0213add0[data_027e0000].cur == data_0213add0[data_027e0000].bufA) {
                data_0213add0[data_027e0000].cur = data_0213add0[data_027e0000].bufB;
            } else {
                data_0213add0[data_027e0000].cur = data_0213add0[data_027e0000].bufA;
            }
        } else {
            m = &data_0213add0[i];
            if (m->disp == m->bufA) {
                func_020461e4(0, m->bufA + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            } else {
                func_020461e4(0, m->bufB + (data_027e00c4->toggle << 10), (void *) (0x7000000 + (i << 10)), 0x400, 0x20);
            }
        }
    }
    if (data_027e00c4->cb != 0) {
        data_027e00c4->cb();
    }
    for (j = 0; j < 2; j++) {
        data_027e0000 = j;
        func_0203bc30();
        func_0203eb24();
        if (data_027e00c4->slot[j].flag != 0) {
            data_027e00c4->slot[j].flag = 0;
            data_02131780[j](data_027e00c4->slot[j].arg);
        }
        if (data_027e00c4->dirty[j]) {
            data_027e00c4->dirty[j] = 0;
        }
    }
    data_027e0000 = saved;
    func_02053258(&data_0213e294);
    while (data_02139e00 != 0) {
        e = &data_02139e04[--data_02139e00];
        if (e->type == 4) {
            func_02046254(e->dst, e->src, e->size);
        } else {
            func_020461e4(e->type, e->src, e->dst, e->size, e->x);
        }
    }
    func_020d5e80();
}
