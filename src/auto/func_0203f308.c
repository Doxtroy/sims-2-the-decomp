/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_02046548(s32, s32, s32);
void func_020444f8(void);
void func_02046384(void *, s32, s32);
extern u8 data_021397f0[];
extern u8 data_021397f8[];
extern u8 data_02139800[];
extern u8 data_02139810[];
extern u8 data_02139830[];
extern u8 data_021399f0[];
extern s32 data_027e0000;

typedef struct {
    s32 buf;
    s32 addr;
} Sub;

static inline void InitSub(Sub *s, s32 addr) {
    s->buf  = func_02046548(0x200, 3, 4);
    s->addr = addr;
}

void func_0203f308(void) {
    s32 i;
    s32 j;
    u8 *p;
    u32 k;
    u32 m;
    u8 *ptr;
    s32 idx;
    s32 off;

    for (i = 0; i < 2; i++) {
        InitSub((Sub *) (data_02139810 + data_027e0000 * 16), 0x5000000 + data_027e0000 * 0x400);
        InitSub((Sub *) (data_02139810 + data_027e0000 * 16 + 8), 0x5000200 + data_027e0000 * 0x400);
        j = 0;
        p = data_021399f0 + data_027e0000 * 0x120;
        do {
            *(u16 *) (p + 0x14) = 0xFFFF;
            p += 0x18;
            j++;
        } while (j < 12);
        *(s32 *) (data_021397f8 + data_027e0000 * 4) = 0;
        for (m = 0; m < 12; m++) {
            func_02046384(data_02139830 + data_027e0000 * 0x60 + m * 8, 0, 8);
        }
        idx                                = data_027e0000;
        *(s32 *) (data_021397f0 + idx * 4) = 0;
        k                                  = 0;
        off                                = 0;
        do {
            ptr = data_021399f0 + idx * 0x120 + off;
            if (*(u16 *) (ptr + 0x14) != 0xFFFF) {
                func_020444f8();
                *(u16 *) (ptr + 0x14) = 0xFFFF;
            }
            func_02046384(ptr, 0, 0x18);
            *(u16 *) (ptr + 0x14) = 0xFFFF;
            idx                   = data_027e0000;
            k += 1;
            if (*(s32 *) (data_021397f0 + idx * 4) != 0) {
                *(s32 *) (data_021397f0 + idx * 4) -= 1;
            }
            off += 0x18;
        } while (k < 12);
        *(s32 *) (data_02139800 + idx * 4) = 0;
        if (idx == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
    }
}
