/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020f346cMap {
    u8 unk_00[6];
    u16 unk_06;
    u8 unk_08[4];
    u32 unk_0C[1];
} Func020f346cMap;

typedef struct Func020f346cObj {
    s32 unk_00;
    u8 unk_04[4];
    Func020f346cMap *unk_08;
} Func020f346cObj;

void func_020f346c(s32 *arg0, Func020f346cObj *arg1, s32 arg2) {
    u32 bit;
    Func020f346cMap *map;

    map   = arg1->unk_08;
    bit   = ((arg1->unk_00 >> 0xC) * map->unk_06) + arg2;
    *arg0 = map->unk_0C[bit >> 5] & (1 << (bit & 0x1F));
}
