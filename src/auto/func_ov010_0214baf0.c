/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *func_0204688c(s32, s32, s32);
void func_0201716c(void *, u16);
void func_02046384(void *, s32, s32);
void func_02049b00(void *, s32);
void func_02016708(void *, s32);
void func_ov010_02149e7c(void);

typedef struct {
    s32 x;
    s32 y;
} Vec;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} R16;
typedef struct {
    u8 x;
    u8 pad[7];
} TX;
typedef struct {
    s32 id;
    s32 pad;
} TI;
extern TX data_ov010_02152c7c[];
extern TI data_ov010_02152c78[];
extern R16 data_ov010_02152de0;
extern u8 data_ov010_02152e74[];

void *func_ov010_0214baf0(void *arg0, s32 arg1) {
    s32 a1[2];
    R16 r;
    s32 a2[2];
    u8 *o;
    s32 x;
    s32 y;

    o = (u8 *) func_0204688c(0xA4, 3, 4);
    if (o != NULL) {
        func_0201716c(o, (u16) (arg1 + 7));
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
    *(s32 *) (o + 0x14) = (*(s32 *) (o + 0x14) & ~0xC00) | 0xC00;
    func_02049b00(o, arg1 + 1);
    *(s32 *) (o + 4)    = *(s32 *) (o + 4) | 0x200009;
    y                   = 0x20000;
    ((Vec *) &a1[0])->y = y;
    ((Vec *) &a2[0])->y = y;
    x                   = (data_ov010_02152c7c[arg1].x + 8) << 12;
    ((Vec *) &a1[0])->x = x;
    ((Vec *) &a2[0])->x = x;
    *(s32 *) (o + 0x50) = x;
    *(s32 *) (o + 0x54) = ((Vec *) &a2[0])->y;
    func_02016708(o, data_ov010_02152c78[arg1].id);
    *(void **) (o + 0x7C) = (void *) func_ov010_02149e7c;
    r                     = data_ov010_02152de0;
    r.x                   = *(s32 *) (o + 0x50) >> 12;
    r.y                   = *(s32 *) (o + 0x54) >> 12;
    *(R16 *) (o + 0x94)   = r;
    return o;
}
