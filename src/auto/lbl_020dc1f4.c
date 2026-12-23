/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Track Track;
struct Track {
    u8 pad00[0x18];
    s32 (*callback)(Track *, s32);
    u8 pad1C[0x10];
    s32 unk2C;
    u8 pad30[4];
    s32 unk34;
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
    u8 pad44[0x138];
};

typedef struct {
    u8 pad000[0xC];
    s32 unk00C;
    u8 pad010[0x258];
    s32 unk268;
    u8 pad26C[0x1C];
    s32 unk288;
    u8 pad28C[0x48];
    s32 unk2D4;
    u8 pad2D8[0x10];
    u32 count;
    u8 pad2EC[4];
    Track *tracks;
    u8 pad2F4[0x34];
    s32 unk328;
    u8 pad32C[4];
    s32 unk330;
} Player;

void func_020de6a4(Track *);

s32 lbl_020dc1f4(Player *p, s32 arg1) {
    s32 ret = 0;
    s32 r;
    u32 i;

    if (p != 0) {
        for (i = 0; i < p->count; i++) {
            if (p->tracks[i].callback != 0) {
                r = p->tracks[i].callback(&p->tracks[i], arg1 ? 1 : 0);
                if (r != 0) {
                    ret = 1;
                }
                if (r == 0 && p->unk288 != 0) {
                    p->tracks[i].unk34 = p->tracks[i].unk2C;
                    p->tracks[i].unk38 = p->tracks[i].unk2C;
                    p->tracks[i].unk40 = 0;
                    if (p->unk00C != 1 || p->unk2D4 == p->unk00C) {
                        func_020de6a4(&p->tracks[i]);
                    }
                    p->unk288 = 0;
                } else if (r != 0 && p->unk288 == 0) {
                    p->unk288 = 1;
                    p->unk268 = 0;
                    p->unk328 = 0;
                    p->unk330 = 0;
                }
            }
        }
    }
    return ret;
}
