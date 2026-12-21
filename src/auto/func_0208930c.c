/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0208930cItem {
    u8 unk_00[0x50];
    s32 unk_50;
    s32 unk_54;
} Func0208930cItem;

typedef struct Func0208930cObj {
    u8 unk_00[0x18];
    Func0208930cItem *unk_18[17];
    u8 unk_5C[0x16];
    s16 unk_72;
    s16 unk_74;
    u8 unk_76[0x36];
    u8 unk_AC[0x10];
    u8 unk_BC;
    u8 unk_BD;
    u8 unk_BE[2];
    u8 unk_C0;
} Func0208930cObj;

typedef struct Func0208930cArgs {
    u8 *str;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func0208930cArgs;

void func_02051a50(s32 a, s32 b, s32 c);
void *func_02018578(Func0208930cArgs *args);
void func_020168a4(void *a, s32 b);
s32 func_020518a4(u8 *s);

void func_0208930c(void *arg0, u8 *arg1) {
    Func0208930cObj *p;
    u8 buf[2];
    Func0208930cArgs args;
    s32 v;

    p = (Func0208930cObj *) arg0;
    if (p->unk_BC >= p->unk_BD) {
        return;
    }
    buf[0]                   = arg1[0];
    buf[1]                   = 0;
    p->unk_5C[p->unk_BC]     = buf[0];
    p->unk_5C[p->unk_BC + 1] = 0;
    func_02051a50(3, 0, 0);
    args.str                     = buf;
    p->unk_18[p->unk_BC]         = func_02018578(&args);
    v                            = p->unk_72 << 12;
    args.unk_04                  = v;
    args.unk_0C                  = v;
    p->unk_18[p->unk_BC]->unk_50 = v;
    v                            = p->unk_74 << 12;
    args.unk_08                  = v;
    args.unk_10                  = v;
    p->unk_18[p->unk_BC]->unk_54 = v;
    func_020168a4(p->unk_18[p->unk_BC], p->unk_C0);
    p->unk_AC[p->unk_BC] = func_020518a4(buf);
    p->unk_72            = p->unk_72 + p->unk_AC[p->unk_BC];
    p->unk_BC            = p->unk_BC + 1;
}
