/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void func_020de414(void *);                         /* extern */
void func_020de448(void *);                         /* extern */
s32 func_020daea8(void);                            /* extern */
void func_020dc82c(void *, s32);                    /* extern */
void func_020dc5bc(void *, s32);                    /* extern */
u32 func_020daf90(s32, s32, s32);                   /* extern */
s32 func_020daf74(u32, s32, s32);                   /* extern */

typedef struct Func020dc404Sub {
    u8 unk_00[0x6C];
    s32 unk_6C;
} Func020dc404Sub;

typedef struct Func020dc404Obj {
    u8 unk_000[0x14];
    s32 unk_014;
    s32 unk_018;
    s32 unk_01C;
    u32 unk_020;
    u8 unk_024[0xB0];
    u32 unk_0D4;
    u8 unk_0D8[4];
    s32 unk_0DC;
    u8 unk_0E0[8];
    s32 unk_0E8;
    u8 unk_0EC[4];
    u8 unk_0F0[0x10];
    void (*unk_100)(void *);
    u8 unk_104[0x34];
    union {
        u32 u;
        s32 s;
    } unk_138;
    u32 unk_13C;
    u8 unk_140[0x118];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    s32 unk_270;
    u8 unk_274[0x14];
    s32 unk_288;
    u8 unk_28C[0x5C];
    s32 unk_2E8;
    u8 unk_2EC[4];
    Func020dc404Sub *unk_2F0;
    u8 unk_2F4[0x34];
    s32 unk_328;
    u32 unk_32C;
    s32 unk_330;
} Func020dc404Obj;

s32 func_020dc404(void *arg0) {
    Func020dc404Obj *p;
    s32 r5;
    s32 r4;
    s32 temp_r0_2;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r0_3;
    u32 temp_r1;
    u32 var_r1;

    p = (Func020dc404Obj *) arg0;
    if (arg0 == NULL) {
        return 0;
    }
    if ((p->unk_258 == 0 && p->unk_0DC == 0) || p->unk_01C != 0) {
        return 0;
    }
    r4 = p->unk_268;
    if (r4 == 0) {
        func_020de414(arg0);
        r4 = p->unk_268;
    }
    if (p->unk_2E8 != 0) {
        func_020de448(arg0);
    }
    r5 = func_020daea8();
    func_020dc82c(arg0, r5);
    func_020dc5bc(arg0, r5);
    if ((p->unk_0DC == 0) && ((p->unk_2E8 == 0) || (p->unk_288 != 0))) {
        if (p->unk_014 == 0) {
            return 0;
        }
        temp_r0_2 =
            func_020daf74(func_020daf90((p->unk_258 - p->unk_26C) * 1000, p->unk_018, p->unk_014), p->unk_2F0->unk_6C, 0x10);
        temp_r2 = r5 - (r4 + p->unk_328);
        if (temp_r2 >= temp_r0_2) {
            temp_r2_2 = temp_r2 - temp_r0_2;
            if (temp_r2_2 > p->unk_270) {
                if (p->unk_2E8 == 0) {
                    p->unk_268 = r5;
                    p->unk_26C = p->unk_258 - 1;
                    p->unk_330 = 0;
                } else {
                    p->unk_328 = temp_r2_2;
                    p->unk_32C = func_020daf90(p->unk_328, p->unk_018, p->unk_014);
                }
            }
            temp_r1   = p->unk_32C;
            temp_r0_3 = p->unk_328;
            if ((u32) temp_r0_3 < temp_r1) {
                p->unk_328 = 0;
            } else {
                p->unk_328 = temp_r0_3 - temp_r1;
            }
            return 0;
        }
    }
    if (p->unk_0E8 == 0) {
        if ((p->unk_020 & 0x08000000) != 0 ||
            (var_r1 = p->unk_0D4, var_r1 = (var_r1 < p->unk_138.u) ? var_r1 : p->unk_138.s, p->unk_13C < (var_r1 >> 1))) {
            p->unk_100(p->unk_0F0);
        }
    }
    return 1;
}
