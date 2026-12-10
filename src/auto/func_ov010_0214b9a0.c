/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *func_0204688c(s32, s32, s32);
void func_0201716c(void *, u16);
void func_02046384(void *, s32, s32);
void func_02049b00(void *, s32);
typedef struct {
    u8 x;
    u8 y;
} XY;
typedef struct {
    s32 x;
    s32 y;
} Vec;
extern XY data_ov010_02152ca8[][4];
extern u8 data_ov010_02152e74[];

void *func_ov010_0214b9a0(void *arg0, s32 arg1, u8 arg2) {
    s32 a1[2];
    s32 a2[2];
    s32 v;
    u8 *o;
    s32 x;
    s32 y;

    o = (u8 *) func_0204688c(0xA4, 3, 4);
    if (o != NULL) {
        func_0201716c(o, (u16) (arg2 + (arg1 * 4 + 0xD)));
        *(void **) o          = (void *) data_ov010_02152e74;
        *(s32 *) (o + 0x74)   = 0;
        *(s32 *) (o + 0x78)   = 0;
        *(s32 *) (o + 0x7C)   = 0;
        *(s32 *) (o + 0x88)   = 0;
        *(s32 *) (o + 0x8C)   = 0;
        *(void **) (o + 0x90) = arg0;
        *(u8 *) (o + 0x9C)    = 0;
        *(u8 *) (o + 0x9D)    = 0;
        *(u8 *) (o + 0x9E)    = 0;
        *(u8 *) (o + 0x9F)    = 0;
        *(u8 *) (o + 0xA0)    = 0;
        *(u8 *) (o + 0xA1)    = 0;
        *(u8 *) (o + 0xA2)    = 0;
        *(u8 *) (o + 0xA3)    = 0;
        func_02046384(o + 0x80, 0, 8);
        *(s32 *) (o + 4)   = *(s32 *) (o + 4) & ~1;
        *(s16 *) (o + 0xC) = 0x12;
    }
    *(u8 *) (o + 0x87)  = arg2;
    *(s32 *) (o + 4)    = *(s32 *) (o + 4) | 0x200000;
    *(s32 *) (o + 0x14) = (*(s32 *) (o + 0x14) & ~0xC00) | 0xC00;
    if (*(u8 *) (o + 0x87) == 0) {
        func_02049b00(o, 8);
    } else {
        func_02049b00(o, 7);
    }
    y                   = (data_ov010_02152ca8[arg1][arg2].y + 16) << 12;
    x                   = (data_ov010_02152ca8[arg1][arg2].x + 8) << 12;
    ((Vec *) &a1[0])->y = y;
    ((Vec *) &a2[0])->y = y;
    ((Vec *) &a1[0])->x = x;
    ((Vec *) &a2[0])->x = x;
    *(s32 *) (o + 0x50) = x;
    v                   = ((Vec *) &a2[0])->y;
    *(s32 *) (o + 0x54) = v;
    return o;
}
