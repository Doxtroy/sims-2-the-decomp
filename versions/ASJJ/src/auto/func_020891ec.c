/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020891ecItem {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func020891ecItem;

typedef struct Func020891ecObj {
    u8 unk_00[0x18];
    Func020891ecItem *unk_18[17];
    u16 unk_5C[0x13];
    s16 unk_82;
    s16 unk_84;
    u8 unk_86[0x36];
    u8 unk_BC[0x10];
    u8 unk_CC;
    u8 unk_CD;
    u8 unk_CE[2];
    u8 unk_D0;
} Func020891ecObj;

typedef struct Func020891ecArgs {
    u8 *str;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func020891ecArgs;

void func_02051b54(s32 a, s32 b, s32 c);
void *func_02018570(Func020891ecArgs *args);
void func_0201689c(void *a, s32 b);
s32 func_020519a8(u8 *s);

void func_020891ec(void *arg0, u8 *arg1) {
    Func020891ecObj *p;
    u8 buf[4];
    Func020891ecArgs args;
    s32 v;

    p = (Func020891ecObj *) arg0;
    if (p->unk_CC >= p->unk_CD) {
        return;
    }
    buf[0]                   = arg1[0];
    buf[1]                   = arg1[1];
    buf[2]                   = 0;
    p->unk_5C[p->unk_CC]     = *(u16 *) buf;
    p->unk_5C[p->unk_CC + 1] = 0;
    func_02051b54(3, 0, 0);
    args.str                     = buf;
    p->unk_18[p->unk_CC]         = func_02018570(&args);
    v                            = p->unk_82 << 12;
    args.unk_04                  = v;
    args.unk_0C                  = v;
    p->unk_18[p->unk_CC]->unk_50 = v;
    v                            = p->unk_84 << 12;
    args.unk_08                  = v;
    args.unk_10                  = v;
    p->unk_18[p->unk_CC]->unk_54 = v;
    func_0201689c(p->unk_18[p->unk_CC], p->unk_D0);
    p->unk_BC[p->unk_CC] = func_020519a8(buf);
    p->unk_82            = p->unk_82 + p->unk_BC[p->unk_CC];
    p->unk_CC            = p->unk_CC + 1;
}
