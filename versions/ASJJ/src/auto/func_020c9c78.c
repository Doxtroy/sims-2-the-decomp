/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 *data_02139a84;
extern u8 data_02141fec;
extern u8 data_02141fe4;
extern u8 data_02141fe0;
extern u8 data_02141fe8;
extern u8 data_0213d290;
extern u8 *data_0213d43c;
extern u8 data_021274c8;

void func_020c9a28(void);
s32 func_020c3b58(u8 *a);
void func_0204811c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204cc74(s32 a);
void func_020c6d3c(void);
s32 func_020c40dc(void);
void func_020c7c4c(void);
void func_02046858(u8 *a);
void func_020d54a8(s32 a);

static inline s32 hit(u8 *q) {
    // DECL-BEGIN
    u16 y   = *(u16 *) (q + 0x2c);
    u16 r26 = *(u16 *) (&data_021274c8 + 0x26);
    u16 r24 = *(u16 *) (&data_021274c8 + 0x24);
    u16 r22 = *(u16 *) (&data_021274c8 + 0x22);
    u16 r20 = *(u16 *) (&data_021274c8 + 0x20);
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
    func_0204811c(data_02139a84, 0x1e, 1, 0, 0, *(s32 *) (arg0 + 0x38));
    st = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    if (st == 0) {
        return;
    }
    func_020c6d3c();
    if (func_020c40dc() == 0) {
        func_020c7c4c();
        while (func_020c40dc() == 0) {
        }
    }
    func_02046858(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4));
    *(s32 *) (data_0213df5c + 0x4000 + 0x7a4) = 0;
}

void func_020c9c78(u8 *arg0) {
    u8 *st;
    s32 kind;
    u8 *q;

    func_020c9a28();
    st = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    st += 0x220;
    {
        typedef enum {
            O1C = 0x24
        } OE;
        OE o = O1C;
        if (func_020c3b58(st + o) <= 0) {
            func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0x2d, 1, 0xa20, 0, 0);
            return;
        }
    }
    st   = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    kind = *(s32 *) (st + 0x228);
    switch (kind) {
        case 3:
        case 4:
        case 5:
            func_0204cc74(*(u16 *) (st + 0x224));
            *(u16 *) &data_02141fec = *(u16 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x224);
            data_02141fe4           = 3;
            data_02141fe0           = 0;
            kind                    = *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x228);
            switch (kind) {
                case 3:
                    func_0204811c(data_02139a84, 0, 0, 0, 0, 0);
                    func_0204811c(data_02139a84, 0x10, 1, 1, 2, 0);
                    break;
                case 4:
                    func_0204811c(data_02139a84, 0x17, 0, 0, 0, 0);
                    func_0204811c(data_02139a84, 0x16, 1, 1, 2, data_02141fe8);
                    break;
                case 5:
                    func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
                    *(s32 *) (&data_0213d290 + 0xa4) = *(s32 *) (arg0 + 0x38);
                    func_0204811c(data_02139a84, 0x30, 1, 5, 0, 0);
                    break;
            }
            return;
        case 6:
            fin(arg0);
            return;
        default:
            break;
    }
    q = data_0213d43c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    if (!hit(q)) {
        return;
    }
    *(s32 *) (*(u8 **) (arg0 + 0x44) + 4) |= 1;
    *(s32 *) (*(u8 **) (arg0 + 0x48) + 4) &= ~1;
    func_020d54a8(0x160);
    fin(arg0);
}
