/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_02078420(void *);                      /* extern */

typedef struct Func020825B0EntA {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[2];
    s8 unk_1A;
    s8 unk_1B;
    s8 unk_1C;
    s8 unk_1D;
    u8 unk_1E[2];
    s32 unk_20;
    s32 unk_24;
    s8 unk_28;
} Func020825B0EntA;

typedef struct Func020825B0EntB {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s8 unk_1C;
    s8 unk_1D;
    s8 unk_1E;
    s8 unk_1F;
    s32 unk_20;
    s16 unk_24;
    s8 unk_26;
    s8 unk_27;
    s32 unk_28;
    s32 unk_2C;
    s16 unk_30;
    s16 unk_32;
    s8 unk_34;
    s8 unk_35;
    s8 unk_36;
    s32 unk_38;
    s16 unk_3C;
    u8 unk_3E[6];
    s8 unk_44;
    s32 unk_48;
} Func020825B0EntB;

typedef struct Func020825B0Obj {
    Func020825B0EntA unk_000[57];
    u8 unk_9CC[0x40];
    Func020825B0EntB unk_A0C[10];
} Func020825B0Obj;

void *func_020825b0(void *arg0) {
    Func020825B0Obj *obj = arg0;
    Func020825B0EntB *b;
    Func020825B0EntA *a;

    a = obj->unk_000;
    do {
        a->unk_00 = 0x80000000;
        a->unk_14 = 0;
        a->unk_20 = 0x80000000;
        a->unk_1A = 0;
        a->unk_1B = 3;
        a->unk_1C = 0;
        a->unk_1D = 0;
        a->unk_14 = 0;
        a->unk_28 = 0;
        a->unk_04 = 0x21;
        a->unk_08 = 0x21;
        a->unk_0C = -1;
        a->unk_10 = 0;
        a->unk_00 = 0x80000000;
        a->unk_24 = 0;
        a->unk_14 = a->unk_14 & ~1;
        a++;
    } while (a != &obj->unk_000[57]);
    b = obj->unk_A0C;
    do {
        b->unk_00 = 0x80000000;
        b->unk_04 = 0x80000000;
        b->unk_08 = 0x80000000;
        b->unk_20 = 0;
        b->unk_24 = 0;
        b->unk_26 = 1;
        b->unk_27 = 0;
        b->unk_28 = 0x47;
        b->unk_0C = 0;
        b->unk_10 = 0;
        b->unk_14 = 0;
        b->unk_18 = 0;
        b->unk_1D = 0;
        b->unk_1C = 0;
        b->unk_1E = 0;
        b->unk_1F = 0;
        b->unk_44 = 0;
        b->unk_48 = -1;
        b->unk_3C = 0;
        b->unk_2C = 0;
        b->unk_30 = 0;
        b->unk_32 = 0;
        b->unk_34 = 0;
        b->unk_35 = 1;
        b->unk_36 = 0;
        b->unk_38 = 0;
        b++;
    } while (b != &obj->unk_A0C[10]);
    func_02078420(obj);
    return obj;
}
