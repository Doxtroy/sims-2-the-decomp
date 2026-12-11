/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef struct {
    u8 pad0[0x14];
    s32 flags;
    s32 x;
    s32 y;
    u8 pad20[0x4a - 0x20];
    u16 pa;
    u16 pb;
    u16 pc;
    u16 pd;
    u8 pad52[2];
    s32 dx;
    s32 dy;
    u8 pad5c[0x74 - 0x5c];
} Bg;

typedef struct {
    u8 pad0[8];
    Bg bg[4];
} Scr;

extern s32 data_027e0000;
extern Scr data_02139438[];

void func_0203bca8(void) {
    s32 i;
    Bg *b;

    for (i = 0; i < 4; i++) {
        b = &data_02139438[data_027e0000].bg[i];
        if (b->flags & 0x500) {
            ((vu16 *) (0x4000010 + (data_027e0000 << 12)))[i << 1] = b->x >> 16;
            ((vu16 *) (0x4000012 + (data_027e0000 << 12)))[i << 1] = b->y >> 16;
            if (b->flags & 2) {
                if (i == 2) {
                    *(vu16 *) (0x4000020 + (data_027e0000 << 12)) = b->pa;
                    *(vu16 *) (0x4000022 + (data_027e0000 << 12)) = b->pb;
                    *(vu16 *) (0x4000024 + (data_027e0000 << 12)) = b->pc;
                    *(vu16 *) (0x4000026 + (data_027e0000 << 12)) = b->pd;
                    *(vu32 *) (0x4000028 + (data_027e0000 << 12)) = b->dx & ~0xf0000000;
                    *(vu32 *) (0x400002c + (data_027e0000 << 12)) = b->dy & ~0xf0000000;
                } else if (i == 3) {
                    *(vu16 *) (0x4000030 + (data_027e0000 << 12)) = b->pa;
                    *(vu16 *) (0x4000032 + (data_027e0000 << 12)) = b->pb;
                    *(vu16 *) (0x4000034 + (data_027e0000 << 12)) = b->pc;
                    *(vu16 *) (0x4000036 + (data_027e0000 << 12)) = b->pd;
                    *(vu32 *) (0x4000038 + (data_027e0000 << 12)) = b->dx & ~0xf0000000;
                    *(vu32 *) (0x400003c + (data_027e0000 << 12)) = b->dy & ~0xf0000000;
                }
            }
        }
    }
}
