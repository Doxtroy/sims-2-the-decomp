/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct Ent {
    void *p;
    u8 pad4;
    u8 b5;
    u8 pad6[2];
    u16 id;
    u8 idx;
    u8 f0 : 1;
    u8 state : 6;
    u8 f7 : 1;
    u8 padC[0x1C - 0xC];
    s32 x1c;
    u8 pad20[0x44 - 0x20];
} Ent;

typedef struct G {
    u8 pad0[0xAC];
    Ent ents[16];
    u8 pad4ec[0x634 - 0x4EC];
    u8 arr[0x20];
    u16 mask;
} G;

extern G data_02142848;
extern u8 data_02142548[];

s32 func_020fd6a0(s32);
u16 func_020fded8(void);
s32 func_0204649c(void *);
void func_020d64d0(s32);
void func_020fd7c4(s32);

static inline void Release(Ent *e) {
    if (e->p != 0) {
        func_0204649c(e->p);
        e->p = 0;
    }
}

void func_020d8cb4(void) {
    s32 i;
    u32 m;
    Ent *e;

    e = &data_02142848.ents[15];
    for (i = 15; i >= 0; e--, i--) {
        if (e->p == 0) {
            continue;
        }
        if (e->f0 == 1) {
            m = 1 << e->idx;
            switch (e->state) {
                case 0:
                    if (!(e->b5 & 0x10) && func_020fd6a0(e->x1c) == 1 && (func_020fded8() & m) == 0) {
                        Release(e);
                        data_02142848.mask |= m;
                    } else if (e->f7) {
                        func_020d64d0(i | (data_02142848.ents[i].id << 8));
                    }
                    break;
                case 3:
                    func_020fd7c4(e->x1c);
                    Release(e);
                    data_02142848.mask |= m;
                    break;
                case 2:
                    if (func_020fd6a0(e->x1c) == 1) {
                        Release(e);
                        data_02142848.mask |= m;
                    }
                    break;
                case 1:
                    break;
            }
        } else {
            switch (e->state) {
                case 0:
                    if (*(s32 *) (data_02142548 + e->idx * 0x18) == 0) {
                        Release(e);
                        data_02142848.arr[e->idx] = 3;
                    } else if (e->f7) {
                        func_020d64d0(i | (data_02142848.ents[i].id << 8));
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    break;
            }
        }
    }
}
