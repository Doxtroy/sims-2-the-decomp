/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv013_02149bdcEnt {
    u8 unk_00[9];
    u8 state;
    u8 unk_0A[2];
} FuncOv013_02149bdcEnt;

typedef struct FuncOv013_02149bdcMgr {
    u8 unk_00[0x24];
    FuncOv013_02149bdcEnt ent[15];
    u16 count;
    u8 unk_DA[2];
    u8 unk_DC;
    u8 unk_DD;
    u16 unk_DE;
} FuncOv013_02149bdcMgr;

typedef struct FuncOv013_02149bdcObj {
    u8 unk_00[0xA];
    u16 idx;
    u8 unk_0C[0x3A];
    u16 tile;
    u8 unk_48[0x454];
    s32 timer;
    s32 state;
    s32 wait;
    s32 snd;
    FuncOv013_02149bdcMgr *mgr;
} FuncOv013_02149bdcObj;

void func_020d54c8(s32);
void func_020d5880(s32);
void func_02017454(FuncOv013_02149bdcObj *);

void func_ov013_02149a9c(FuncOv013_02149bdcObj *o) {
    s32 d;
    s32 k;
    s32 x;
    s32 y;
    s32 px;
    u16 *p;

    if (o->state == 2) {
        if (o->snd != -1) {
            func_020d54c8(o->snd);
            o->snd = -1;
            func_020d5880(0x165);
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
            o->mgr->unk_DC            = 0;
            o->mgr->unk_DE            = 0xffff;
            o->mgr->ent[o->idx].state = 2;
            o->mgr->count++;
        }
    } else if (o->state == 1) {
        if (o->snd != -1) {
            o->wait--;
            if (o->wait == 0) {
                func_020d54c8(o->snd);
                o->snd = -1;
            }
        }
    }
    func_02017454(o);
}
