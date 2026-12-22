/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0200dc20Obj {
    u8 unk_00[0x1a4];
    u8 f1a4[0x226 - 0x1a4];
    u16 f226;
    u16 f228;
    u16 f22a;
    u16 f22c;
    u16 f22e;
    u16 f230;
    u16 f232;
    u16 f234;
    u16 f236;
} Func0200dc20Obj;

u8 *func_020444f4(u16);
void func_020bbc28(u8 *a, s32 b, u8 *c, s32 d, s32 e, s32 f);

static inline s32 HwRem(u32 num, u32 den) {
    *(volatile u16 *) 0x4000280 = 0;
    *(volatile u32 *) 0x4000290 = num;
    *(volatile u64 *) 0x4000298 = den;
    while (*(volatile u16 *) 0x4000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x40002a8;
}

void func_0200dc20(Func0200dc20Obj *o, s32 sel, u16 id) {
    s32 mode = 0;
    s32 size = 0;
    s32 ofs  = 0;
    s32 r;
    u8 *p = func_020444f4(id);
    switch (sel) {
        case 0:
            size = 0x40;
            p += o->f236 * size;
            break;
        case 8:
            ofs  = 0xa0;
            r    = HwRem(o->f230, 5);
            size = 0x60;
            p += r * size;
            break;
        case 1:
        case 2:
            ofs = 0x40;
            if (sel == 2) {
                r = HwRem(o->f234, 4);
            } else {
                r = HwRem(o->f232, 4);
            }
            size = 0x60;
            p += r * size;
            func_020bbc28(o->f1a4, 0, p, size, 0x40, 0);
            mode = 3;
            break;
        case 3:
            ofs  = 0xa0;
            r    = HwRem(o->f226, 5);
            size = 0x60;
            mode = 3;
            p += r * size;
            break;
        case 4:
            ofs  = 0x100;
            r    = HwRem(o->f228, 5);
            size = 0x60;
            p += r * size;
            break;
        case 5:
            ofs  = 0x160;
            r    = HwRem(o->f22a, 8);
            size = 0x40;
            p += r * size;
            break;
        case 6:
            ofs  = 0x1a0;
            r    = HwRem(o->f22c, 5);
            size = 0x60;
            mode = 3;
            p += r * size;
            break;
        case 7:
            ofs  = 0x1a0;
            r    = HwRem(o->f22e, 5);
            size = 0x60;
            p += r * size;
            break;
    }
    if (p == 0) {
        return;
    }
    func_020bbc28(o->f1a4, mode, p, size, ofs, 0);
}
