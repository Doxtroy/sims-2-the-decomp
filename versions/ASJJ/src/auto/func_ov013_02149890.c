/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 func_020d54a8(s32);

typedef struct FuncOv01302149D70Obj {
    u8 unk_00[0x46];
    u16 tile;
    u8 unk_48[8];
    s32 x;
    s32 y;
    u8 unk_58[0x40];
    s32 count;
    u8 mask[32][32];
    s32 unk_49C;
    s32 unk_4A0;
    s32 unk_4A4;
    s32 snd;
} FuncOv01302149D70Obj;

void func_ov013_02149890(FuncOv01302149D70Obj *o, s32 x, s32 y) {
    s32 cy;
    s32 cx;
    s32 oy;
    s32 ox;
    s32 j;
    s32 i;

    cy = o->y >> 12;
    cx = o->x >> 12;
    j  = y - 1;
    oy = cy - 16;
    ox = cx - 16;
    for (; j <= y + 1; j++) {
        s32 py = j - oy;
        if (py >= 0 && py < 32) {
            for (i = x - 1; i <= x + 1; i++) {
                s32 px = i - ox;
                if (px >= 0 && px < 32) {
                    if (o->mask[py][px] != 0) {
                        u16 *p;
                        s32 sx;
                        o->mask[py][px] = 0;
                        p               = (u16 *) (0x6600000 + ((o->tile + (py >> 3) * 4 + (px >> 3)) << 5));
                        sx              = px & 7;
                        p += (py & 7) * 2;
                        p[sx >> 2] &= ~(0xF << ((sx & 3) * 4));
                        if (o->snd == -1) {
                            o->snd = func_020d54a8(5);
                        }
                        o->unk_4A4 = 8;
                        if (o->count-- < 0x155) {
                            o->unk_4A0 = 2;
                            o->unk_49C = 0x20;
                        }
                    }
                }
            }
        }
    }
}
