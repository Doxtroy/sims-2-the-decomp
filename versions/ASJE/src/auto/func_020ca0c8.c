/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e2f4;
extern u8 *data_02139e64;
extern u8 data_0214238c;
extern u8 data_02142384;
extern u8 data_02142380;
extern u8 data_02142388;
extern u8 data_0213d670;
extern u8 *data_0213d81c;
extern u8 data_02127860;

void func_020c9e78(void);
void func_02048090(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204cbf0(s32 a);
void func_020c718c(void);
s32 func_020c452c(void);
void func_020c809c(void);
void func_020467cc(u8 *a);
void func_020d5880(s32 a);

static inline s32 hit(u8 *q) {
    // DECL-BEGIN
    u16 y   = *(u16 *) (q + 0x2c);
    u16 r26 = *(u16 *) (&data_02127860 + 0x26);
    u16 r24 = *(u16 *) (&data_02127860 + 0x24);
    u16 r22 = *(u16 *) (&data_02127860 + 0x22);
    u16 r20 = *(u16 *) (&data_02127860 + 0x20);
    u16 x   = *(u16 *) (q + 0x2a);
    // DECL-END
    if (x >= r20 && x < r20 + r24 && y >= r22 && y < r22 + r26) {
        return 1;
    }
    return 0;
}

static inline void fin(u8 *arg0) {
    u8 *st;
    *(s32 *) (arg0 + 0x24) = 0;
    func_02048090(data_02139e64, 0x1e, 1, 0, 0, *(s32 *) (arg0 + 0x38));
    st = *(u8 **) (data_0213e2f4 + 0x4000 + 0x79c);
    if (st == 0) {
        return;
    }
    func_020c718c();
    if (func_020c452c() == 0) {
        func_020c809c();
        while (func_020c452c() == 0) {
        }
    }
    func_020467cc(*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c));
    *(s32 *) (data_0213e2f4 + 0x4000 + 0x79c) = 0;
}

void func_020ca0c8(u8 *arg0) {
    u8 *st;
    s32 kind;
    u8 *q;

    func_020c9e78();
    st   = *(u8 **) (data_0213e2f4 + 0x4000 + 0x79c);
    kind = *(s32 *) (st + 0x228);
    switch (kind) {
        case 3:
        case 4:
        case 5:
            func_0204cbf0(*(u16 *) (st + 0x224));
            *(u16 *) &data_0214238c = *(u16 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x224);
            data_02142384           = 3;
            data_02142380           = 0;
            kind                    = *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x228);
            switch (kind) {
                case 3:
                    func_02048090(data_02139e64, 0, 0, 0, 0, 0);
                    func_02048090(data_02139e64, 0x10, 1, 1, 2, 0);
                    break;
                case 4:
                    func_02048090(data_02139e64, 0x17, 0, 0, 0, 0);
                    func_02048090(data_02139e64, 0x16, 1, 1, 2, data_02142388);
                    break;
                case 5:
                    func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
                    *(s32 *) (&data_0213d670 + 0xa4) = *(s32 *) (arg0 + 0x38);
                    func_02048090(data_02139e64, 0x30, 1, 5, 0, 0);
                    break;
            }
            return;
        case 6:
            fin(arg0);
            return;
        default:
            break;
    }
    q = data_0213d81c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(q)) {
        return;
    }
    *(s32 *) (*(u8 **) (arg0 + 0x44) + 4) |= 1;
    *(s32 *) (*(u8 **) (arg0 + 0x48) + 4) &= ~1;
    func_020d5880(0x160);
    fin(arg0);
}
