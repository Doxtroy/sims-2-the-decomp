/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func020bd660Mtx {
    u8 unk_00[8];
    s32 unk_08;
    u8 unk_0C[0xC];
    s32 unk_18;
    u8 unk_1C[0x10];
    s32 unk_2C;
} Func020bd660Mtx;

typedef struct Func020bd660Src {
    u8 unk_00[4];
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020bd660Src;

typedef struct Func020bd660Res {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func020bd660Res;

typedef struct Func020bd660Blk {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func020bd660Blk;

typedef struct Func020bd660Obj {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02[2];
    u8 unk_04[0x54];
    void *unk_58;
    Func020bd660Res *unk_5C;
    Func020bd660Src *unk_60;
    u8 unk_64[2];
    u16 unk_66;
} Func020bd660Obj;

void func_020ede08(void *);
void func_020ede74(void *, void *);
void func_020eebc0(void);
void func_020f0690(void *);
void func_020f078c(void *, s32, s32, s32);
void *func_020f0e9c(void *);

void func_020bd660(Func020bd660Obj *arg0) {
    Func020bd660Res *res;
    Func020bd660Mtx *mtx;
    Func020bd660Src *src;

    if (arg0->unk_66 & 1) {
        mtx         = func_020f0e9c(arg0->unk_58);
        src         = arg0->unk_60;
        mtx->unk_08 = src->unk_04;
        mtx->unk_18 = src->unk_08;
        mtx->unk_2C = src->unk_0C;
        func_020ede08(arg0->unk_5C);
        func_020ede74(arg0->unk_5C, func_020f0e9c(arg0->unk_58));
    }
    func_020eebc0();
    if (arg0->unk_01 == 0) {
        func_020f0690(arg0->unk_04);
        return;
    }
    res = arg0->unk_5C;
    func_020f078c((u8 *) res + ((Func020bd660Blk *) ((u8 *) res + res->unk_0E))->unk_0C, 0, 0, 1);
}
