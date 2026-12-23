/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern u8 *data_02139a84;
extern u16 data_02141fec;
extern u8 data_02141fe4;
extern u8 data_02141fe0;
extern u8 data_02141fe8;
extern u8 data_0213d290;
extern u8 *data_0213d43c;
extern u8 data_021274c8;

void func_020c9a28(void);
void func_0203c878(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_020c3b58(u8 *a);
s32 func_020c43a0(s32 a);
void func_0204811c(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204cc74(s32 a);
void func_020c6d3c(void);
s32 func_020c40dc(void);
void func_020c7c4c(void);
void func_02046858(u8 *a);
void func_020d54a8(s32 a);
s32 func_0204ca7c(s32 a);
void func_020c3b84(u8 *a, s32 b, s32 c);

static inline s32 hit(u32 x, u32 y) {
    u16 r26 = *(u16 *) (&data_021274c8 + 0x26);
    u16 r24 = *(u16 *) (&data_021274c8 + 0x24);
    u16 r22 = *(u16 *) (&data_021274c8 + 0x22);
    u16 r20 = *(u16 *) (&data_021274c8 + 0x20);
    if (x >= r20 && (s32) x < r20 + r24 && y >= r22 && (s32) y < r22 + r26) {
        return 1;
    }
    return 0;
}

static inline s32 hit2(u32 x, u32 y) {
    if (x >= 0xa8 && (s32) x < 0xd0 && y >= 0x20 && (s32) y < 0x40) {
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

static inline void clr(void) {
    u8 *st                = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    st[0x488]             = 0;
    st[0x454]             = 0;
    *(s32 *) (st + 0x448) = 0;
}

void func_020ca75c(u8 *arg0) {
    u8 *p;
    s32 h;
    u32 y;
    u8 *st;
    u32 x;
    u8 *q;
    s32 kind;

    func_020c9a28();
    func_0203c878(0, 0, 0xa0, 0x100, 0xc0);
    st = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    st += 0x220;
    {
        typedef enum {
            O1C = 0x24
        } OE;
        OE o = O1C;
        if (func_020c3b58(st + o) != 0) {
            *(s32 *) (*(u8 **) (arg0 + 0x58) + 4) |= 1;
        } else {
            *(s32 *) (*(u8 **) (arg0 + 0x58) + 4) &= ~1;
        }
    }
    st   = *(u8 **) (data_0213df5c + 0x4000 + 0x7a4);
    kind = *(s32 *) (st + 0x228);
    switch (kind) {
        case 3:
        case 4:
        case 5:
            func_0204cc74(*(u16 *) (st + 0x224));
            data_02141fec = *(u16 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x224);
            data_02141fe4 = 2;
            data_02141fe0 = 1;
            kind          = *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x228);
            switch (kind) {
                case 3:
                    func_020c43a0(0);
                    func_0204811c(data_02139a84, 0, 0, 0, 0, 0);
                    func_0204811c(data_02139a84, 0x10, 1, 1, 1, 0);
                    break;
                case 4:
                    func_020c43a0(0);
                    func_0204811c(data_02139a84, 0x17, 0, 0, 0, 0);
                    func_0204811c(data_02139a84, 0x16, 1, 1, 1, data_02141fe8);
                    break;
                case 5:
                    func_020c43a0(0);
                    func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
                    *(s32 *) (&data_0213d290 + 0xa4) = *(s32 *) (arg0 + 0x38);
                    func_0204811c(data_02139a84, 0x30, 1, 0, 0, 0);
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
    if ((((u32) (q[0] << 27)) >> 31) != 0) {
        x = *(u16 *) (q + 0x2a);
        y = *(u16 *) (q + 0x2c);
        if (hit(x, y)) {
            *(s32 *) (*(u8 **) (arg0 + 0x44) + 4) |= 1;
            *(s32 *) (*(u8 **) (arg0 + 0x48) + 4) &= ~1;
            func_020d54a8(0x160);
            *(s32 *) (*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x428) = 6;
            return;
        }
        switch (*(s32 *) (arg0 + 0x24)) {
            case 1:
            case 3:
                if (data_02141fe8 > 1 && hit2(x, y)) {
                    *(s32 *) (*(u8 **) (arg0 + 0x50) + 4) |= 1;
                    *(s32 *) (*(u8 **) (arg0 + 0x58) + 4) &= ~1;
                    func_020d54a8(0x159);
                    h = func_0204ca7c(5000);
                    if (*(s32 *) (arg0 + 0x24) == 1) {
                        func_020c3b84(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x424, 3, h);
                    } else {
                        func_020c3b84(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x424, 5, h);
                    }
                    clr();
                    return;
                }
                break;
            case 2:
                if (data_02141fe8 > 1 && hit2(x, y)) {
                    *(s32 *) (*(u8 **) (arg0 + 0x50) + 4) |= 1;
                    *(s32 *) (*(u8 **) (arg0 + 0x58) + 4) &= ~1;
                    func_020d54a8(0x159);
                    h = func_0204ca7c(5000);
                    func_020c3b84(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x424, 4, h);
                    clr();
                    return;
                }
                break;
        }
    }
    p = st + 0x420;
    switch (*(s32 *) (arg0 + 0x24)) {
        case 1:
            kind = 0;
            break;
        case 2:
            kind = 1;
            break;
        default:
            kind = 2;
            break;
    }
    func_020c3b84(p + 4, kind, 0);
}
