/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct {
    s32 v;
} W;

typedef struct G {
    u8 *p0;
    u8 pad[0x98];
    s32 x9c;
} G;

extern G data_0213d7b0;
extern u8 data_0211e854[];
extern u8 data_0211e8b4[];
extern u8 data_02131c44[];

void *func_0204688c(s32, s32, s32);
void func_02017768(void *, u16);
void func_02017380(void *, W, W, W, s32);
void func_02016708(void *, void *);

void func_02055814(u8 *arg0) {
    s32 fr[7];
    u16 flags;
    s32 i;
    s32 col;
    s32 row;
    s32 flag;
    u8 *o;
    u8 *tbl;
    u32 x;

    *(u32 *) (*(u8 **) (arg0 + 8) + 4) |= 1;
    if (data_0213d7b0.x9c != -1) {
        flags = *(u16 *) (data_0213d7b0.p0 + 0xc);
    } else {
        flags = 0;
    }
    tbl = data_0211e854;
    for (i = 0; i < 12; i++) {
        flag = (flags & (1 << i)) ? 1 : 0;
        o    = func_0204688c(0x90, 0, 4);
        if (o != NULL) {
            func_02017768(o, (u16) i);
            *(u8 **) o          = data_02131c44;
            o[0x8d]             = flag;
            x                   = *(u32 *) (o + 0x14);
            x                   = (x & ~0xf000) | ((((u16) i + 3) & 0xf) << 12);
            *(u32 *) (o + 0x14) = x;
            x                   = *(u32 *) (o + 0x14);
            x                   = (x & ~0xc00) | 0x400;
            *(u32 *) (o + 0x14) = x;
            fr[5]               = 0x20000;
            fr[4]               = 0x28000;
            fr[3]               = 0;
            fr[2]               = 0;
            func_02017380(o, *(W *) &fr[2], *(W *) &fr[3], *(W *) &fr[4], 0x20000);
        }
        col = i & 3;
        row = i >> 2;
        if (flag) {
            func_02016708(o, tbl);
        } else {
            func_02016708(o, data_0211e8b4);
        }
        fr[0]                         = (col * 0x30 + 0x39) << 12;
        fr[1]                         = (row * 0x28 + 0x49) << 12;
        *(s32 *) (o + 0x50)           = fr[0];
        fr[6]                         = fr[1];
        *(s32 *) (o + 0x54)           = fr[6];
        *(u8 **) (arg0 + 0xc + i * 4) = o;
        tbl += 8;
    }
}
