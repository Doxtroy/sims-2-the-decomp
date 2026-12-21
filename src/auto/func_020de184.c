/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020DE184Plane {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func020DE184Plane;

typedef struct Func020DE184PlaneSet {
    Func020DE184Plane planes[4];
} Func020DE184PlaneSet;

typedef struct Func020DE184Buffers {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    Func020DE184PlaneSet unk_18;
    Func020DE184PlaneSet unk_48;
} Func020DE184Buffers;

typedef struct Func020DE184Obj {
    u8 unk_000[0x20];
    s32 unk_020;
    u8 unk_024[0x218];
    s32 unk_23C;
    s32 unk_240;
    u8 unk_244[0x13C];
    s32 unk_380;
} Func020DE184Obj;

void func_020de184(void *arg0, void *arg1) {
    Func020DE184Obj *obj     = arg0;
    Func020DE184Buffers *buf = arg1;
    s32 flag;

    buf->unk_14                  = 0;
    flag                         = 1;
    buf->unk_04                  = (obj->unk_23C + 7) & ~7;
    buf->unk_08                  = (obj->unk_240 + 7) & ~7;
    buf->unk_0C                  = (((u32) (obj->unk_23C + 1) >> 1) + 7) & ~7;
    buf->unk_10                  = (((u32) (obj->unk_240 + 1) >> 1) + 7) & ~7;
    buf->unk_18.planes[0].unk_00 = 1;
    buf->unk_18.planes[1].unk_00 = 1;
    buf->unk_18.planes[2].unk_00 = 1;
    if (!(obj->unk_020 & 0x100000)) {
        flag = 0;
    }
    buf->unk_18.planes[3].unk_00 = flag;
    buf->unk_18.planes[0].unk_04 = 0;
    buf->unk_18.planes[1].unk_04 = 0;
    buf->unk_18.planes[2].unk_04 = 0;
    buf->unk_18.planes[3].unk_04 = 0;
    buf->unk_18.planes[0].unk_08 = 0;
    buf->unk_18.planes[1].unk_08 = 0;
    buf->unk_18.planes[2].unk_08 = 0;
    buf->unk_18.planes[3].unk_08 = 0;
    if (obj->unk_380 != 0) {
        buf->unk_00 = 1;
        return;
    }
    buf->unk_00 = 2;
    buf->unk_48 = buf->unk_18;
}
