/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BgCnt {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 unk13 : 1;
    u16 size : 2;
} BgCnt;

extern s32 data_027e0000;

void func_020fca58(u16, void *, u32);
void func_020461e8(s32, s32, void *, u32, s32);

static inline void FillChar(BgCnt *cnt, s32 tile, s32 color) {
    u32 size   = (cnt->colorMode + 1) * 32;
    void *dest = (void *) (0x06000000 + data_027e0000 * 0x200000 + cnt->charBase * 0x4000 + size * tile);
    volatile u16 fill;
    u16 v;
    u16 f;
    if (cnt->colorMode == 0) {
        v = color & 0xf;
        f = (v << 12) + (v << 8) + (v << 4) + v;
    } else {
        v = color & 0xff;
        f = v + (v << 8);
    }
    fill = f;
    func_020fca58(fill, dest, size);
}

void func_0203cd00(BgCnt *cnt) {
    u32 size;

    FillChar(cnt, 0, 0);
    switch (cnt->size) {
        case 0:
            size = 0x800;
            break;
        case 1:
        case 2:
            size = 0x1000;
            break;
        case 3:
            size = 0x2000;
            break;
        default:
            size = 0;
            break;
    }
    func_020461e8(3, 0, (void *) (0x06000000 + data_027e0000 * 0x200000 + cnt->screenBase * 0x800), size, 0x10);
}
