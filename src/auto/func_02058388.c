/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02001914(void);
void func_02001944(s32);
void func_0203d0a4(s32);
void func_020577e4(void *);
void func_020581d8(void *);

typedef struct Func02058388Obj {
    u8 unk_00[8];
    s32 state;
    u8 unk_0c[0x1c - 0xc];
    s32 unk_1c;
    u8 unk_20[0x30 - 0x20];
    s32 unk_30;
    u8 unk_34[0x54c - 0x34];
    s32 unk_54c;
    u8 unk_550[0xd84 - 0x550];
    u16 unk_d84;
    u16 unk_d86;
    u8 unk_d88[0xda4 - 0xd88];
    u8 unk_da4;
} Func02058388Obj;

void func_02058388(Func02058388Obj *o) {
    s32 st = o->state;
    if (st < 1) {
        return;
    }
    if (st == 5) {
        return;
    }
    if (st == 1 && o->unk_1c == 0) {
        return;
    }
    if (st == 4) {
        func_020581d8(o);
        return;
    }
    *(volatile u16 *) 0x04001048 = o->unk_d84;
    *(volatile u16 *) 0x0400104A = o->unk_d86;
    if (o->unk_30 != 0) {
        o->unk_30--;
    }
    func_02001944(1);
    func_020577e4(o);
    func_0203d0a4(0);
    if (o->unk_da4 != 0) {
        *(volatile u16 *) 0x04001054 = o->unk_54c;
    }
    func_02001914();
}
