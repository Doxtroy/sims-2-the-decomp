/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020b91f4Flags {
    u16 unk_0 : 2;
    u16 unk_2 : 1;
    u16 unk_3 : 13;
} Func020b91f4Flags;

typedef struct Func020b91f4Obj {
    u8 unk_00[0xAC];
    Func020b91f4Flags unk_AC;
    u8 unk_AE[6];
    u16 unk_B4[5]; /* ring buffer: unk_BE = first, unk_BF = count */
    u8 unk_BE;
    u8 unk_BF;
} Func020b91f4Obj;

void func_020b9348(Func020b91f4Obj *, u16, s32, s32, s32);

void func_020b91f4(Func020b91f4Obj *o, u16 v) {
    o->unk_B4[(o->unk_BE + o->unk_BF) % 5] = v;
    o->unk_BF++;
    if (o->unk_AC.unk_2) {
        return;
    }
    func_020b9348(o, v, 0, 1, 0);
}
