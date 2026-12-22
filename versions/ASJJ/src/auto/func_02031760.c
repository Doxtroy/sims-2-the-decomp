/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} T4;

void func_020117e8();
u8 *func_02014ea4();
void func_02018ac4(void *);
void func_02019ccc(void *);
void func_0201c9f0(void *);
void func_0201d10c(void *);
void func_0201d554(void *);
void func_020269fc(void *);
void func_02027708(void *);
void func_02028774(void *);
void func_0204811c();
s32 func_0204ca7c(s32);
s32 func_020645f8(u8 *, T4);
extern u8 *data_02139a84;
extern u8 *data_0213df5c;

s32 func_02031760(u8 *arg0, s32 arg1, u8 *arg2) {
    u8 F0[4];   /* frame temps at sp+0x8 */
    T4 tm;
    u8 F[0x194];
    s32 t;
    s32 id;
    u8 *e;
    u8 *q;
    u8 *r;

    switch (arg1) {
        case 0xa:
            func_020269fc(F + 0x148);
            func_02027708(F + 0x40);
            func_0201d10c(F + 0x5c);
            func_02019ccc(F + 0x98);
            func_0201c9f0(F + 0xc8);
            func_0201d554(F + 0xfc);
            func_02028774(F + 0x120);
            func_020117e8(arg2, 0x22, F + 0xfc, 0);
            *(s16 *) (F + 0x178) = 0x2c;
            *(s16 *) (F + 0x164) = 0;
            func_020117e8(arg2, 8, F + 0x148, 0);
            *(u8 **) (F + 0x50) = *(u8 **) (arg0 + 4);
            *(s16 *) (F + 0x54) = 0x35;
            *(u8 **) (F + 0x58) = arg2;
            func_020117e8(arg2, 0x21, F + 0x40, 0);
            *(s16 *) (F + 0x8c) = 0x2b;
            *(u8 **) (F + 0x7c) = arg2;
            F[0x8f]             = 0;
            func_020117e8(arg2, 3, F + 0x5c, 0);
            *(s16 *) ((F + 0xf8) + 0x14) = 0x10;
            func_020117e8(arg2, 0x22, F + 0xfc, 0);
            *(s16 *) ((F + 0xf8) + 0x3a) = 0xe4;
            e                            = *(u8 **) (arg0 + 4);
            r                            = e + 0x78;
            t                            = *(s32 *) (e + 0x78);
            *(s32 *) (F + 0x4)           = t;
            *(s32 *) (F + 0x138)         = t;
            t                            = *(s32 *) (r + 4);
            *(s32 *) (F + 0x8)           = t;
            *(s32 *) (F + 0x13c)         = t;
            t                            = *(s32 *) (r + 8);
            *(s32 *) (F + 0xc)           = t;
            *(s32 *) (F + 0x140)         = t;
            func_020117e8(arg2, 0x2d, F + 0x120, 0);
            *(s16 *) (F + 0x8c) = 0x15;
            *(u8 **) (F + 0x7c) = arg2;
            func_020117e8(arg2, 3, F + 0x5c, 0);
            *(s16 *) ((F + 0xf8) + 0x3a) = 0x26d;
            e                            = *(u8 **) (arg0 + 4);
            r                            = e + 0x78;
            t                            = *(s32 *) (e + 0x78);
            *(s32 *) (F + 0x10)          = t;
            *(s32 *) (F + 0x138)         = t;
            t                            = *(s32 *) (r + 4);
            *(s32 *) (F + 0x14)          = t;
            *(s32 *) (F + 0x13c)         = t;
            t                            = *(s32 *) (r + 8);
            *(s32 *) (F + 0x18)          = t;
            *(s32 *) (F + 0x140)         = t;
            func_020117e8(arg2, 0x2d, F + 0x120, 0);
            *(u8 **) (F + 0x7c) = *(u8 **) (arg0 + 4);
            *(s16 *) (F + 0x8c) = 0x29;
            F[0x90]             = 1;
            func_020117e8(arg2, 3, F + 0x5c, 0);
            *(s16 *) ((F + 0xf8) + 0x3a) = 0xcb;
            e                            = *(u8 **) (arg0 + 4);
            r                            = e + 0x78;
            t                            = *(s32 *) (e + 0x78);
            *(s32 *) (F + 0x1c)          = t;
            *(s32 *) (F + 0x138)         = t;
            t                            = *(s32 *) (r + 4);
            *(s32 *) (F + 0x20)          = t;
            *(s32 *) (F + 0x13c)         = t;
            t                            = *(s32 *) (r + 8);
            *(s32 *) (F + 0x24)          = t;
            *(s32 *) (F + 0x140)         = t;
            func_020117e8(arg2, 0x2d, F + 0x120, 0);
            *(s16 *) (F + 0x8c) = 0x52;
            *(u8 **) (F + 0x7c) = arg2;
            func_020117e8(arg2, 3, F + 0x5c, 0);
            e                   = *(u8 **) (arg0 + 4);
            r                   = e + 0x78;
            t                   = *(s32 *) (e + 0x78);
            *(s32 *) (F + 0x28) = t;
            *(s32 *) (F + 0xa8) = t;
            t                   = *(s32 *) (r + 4);
            *(s32 *) (F + 0x2c) = t;
            *(s32 *) (F + 0xac) = t;
            t                   = *(s32 *) (r + 8);
            *(s32 *) (F + 0x30) = t;
            *(s32 *) (F + 0xb0) = t;
            *(s16 *) (F + 0xb4) = 7;
            func_020117e8(arg2, 0x10, F + 0x98, 0);
            q                   = func_02014ea4(*(u8 **) (arg0 + 4), arg2 + 0x78);
            t                   = *(s32 *) (q + 4);
            *(s32 *) (F + 0x34) = t;
            *(s32 *) (F + 0xd8) = t;
            r                   = q + 4;
            t                   = *(s32 *) (r + 4);
            *(s32 *) (F + 0x38) = t;
            *(s32 *) (F + 0xdc) = t;
            t                   = *(s32 *) (r + 8);
            *(s32 *) (F + 0x3c) = t;
            *(s32 *) (F + 0xe0) = t;
            *(s32 *) F0         = 0x1000;
            F[0xf6]             = 1;
            *(s32 *) (F + 0x0)  = 0x1000;
            *(s32 *) (F + 0xec) = 0x1000;
            func_020117e8(arg2, 0x1b, F + 0xc8, 0);
            func_02018ac4(F + 0x120);
            func_02018ac4(F + 0xfc);
            func_02018ac4(F + 0xc8);
            func_02018ac4(F + 0x98);
            func_02018ac4(F + 0x5c);
            func_02018ac4(F + 0x40);
            func_02018ac4(F + 0x148);
            return 2;
        case 0x35:
            id = func_0204ca7c(0x1e) + 0x935;
            if ((u32) (id - 0x937) <= 1) {
                tm.v = *(s32 *) (data_0213df5c + 0x4814);
                tm.v = tm.v + 0x15180;
                if (func_020645f8(data_0213df5c, tm) != 0) {
                    id = 0x937;
                } else {
                    id = 0x938;
                }
            }
            func_0204811c(data_02139a84, 0x21, 1, id, arg2, 0);
            return 2;
        default:
            return 0;
    }
}
