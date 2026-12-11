/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 pad[9];
    u8 state;
    u8 pad2[2];
} Ent;

typedef struct Mgr {
    u8 pad[0x24];
    Ent ent[15];
    u16 count;
    u8 pad2[2];
    u8 xdc;
    u8 pad3;
    u16 xde;
} Mgr;

typedef struct Obj {
    u8 pad0[0xa];
    u16 idx;
    u8 pad1[0x46 - 0xc];
    u16 tile;
    u8 pad2[0x49c - 0x48];
    s32 timer;
    s32 state;
    s32 wait;
    s32 snd;
    Mgr *mgr;
} Obj;

void func_020d5604(s32);
void func_020d59bc(s32);
void func_02017454(Obj *);

void func_ov013_02149bdc(Obj *o) {
    s32 d;
    s32 k;
    s32 x;
    s32 y;
    s32 px;
    u16 *p;

    if (o->state == 2) {
        if (o->snd != -1) {
            func_020d5604(o->snd);
            o->snd = -1;
            func_020d59bc(0x165);
        }
        d = (0x20 - o->timer) * 2;
        for (k = 0; k <= 1; k++) {
            x = d - 0x20;
            if (x > 0) {
                y = 0x1f;
            } else {
                y = d;
                x = 0;
            }
            do {
                p  = (u16 *) (((o->tile + (y >> 3) * 4 + (x >> 3)) << 5) + 0x6600000 + (y & 7) * 4);
                px = x & 7;
                p[px >> 2] &= ~(0xf << ((px & 3) * 4));
            } while (x++ < 0x1f && y-- != 0);
            d++;
        }
        if (o->timer-- == 0) {
            o->state                  = 3;
            o->mgr->xdc               = 0;
            o->mgr->xde               = 0xffff;
            o->mgr->ent[o->idx].state = 2;
            o->mgr->count++;
        }
    } else if (o->state == 1) {
        if (o->snd != -1) {
            o->wait--;
            if (o->wait == 0) {
                func_020d5604(o->snd);
                o->snd = -1;
            }
        }
    }
    func_02017454(o);
}
