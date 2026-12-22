/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v;
} W;
typedef struct {
    s32 a, b;
} V;

extern u16 data_ov002_0214bc48;
extern u16 data_ov002_0214bc40;
extern u16 data_ov002_0214bc44;
extern u16 data_ov002_0214bbf4[];
extern u16 data_ov002_0214bbf0;
extern u8 data_ov002_0214bc08[];
extern u8 data_ov002_0214bc0a[];
extern u8 data_ov002_0214bbf8[];
extern u8 data_ov002_0214bc4c[];
extern u8 data_ov002_0214bc54[];
extern u8 data_ov002_0214bc5c[];
extern u8 data_ov002_0214bc64[];
extern u8 data_ov002_0214bc6c[];
extern u8 data_ov002_0214bc74[];
extern u8 data_ov002_0214bc7c[];
extern u8 data_ov002_0214bc84[];
extern u8 data_ov002_0214bc8c[];
extern u8 *data_0213e0a8;
extern u8 *data_0213df5c;

void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_ov002_0214a91c(u8 *);
void func_ov002_0214ae5c(u8 *);
void func_0203d23c(s32, H);
void func_0203e270(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203ded0(H, s32, s32, s32, s32, s32, s32, HH, B4, s32);
void func_0203cc3c(s32, s32);
void func_0203d0ac(s32);
void func_0203d0d8(s32);
void func_0203ce08(s32);
void func_02051dbc(H);
void func_02050718(s32, s32, s32, s32, s32);
void func_02049c88(void);
void func_02016f38(u8 *, s32, void *, W, s32, s32);
void func_0200fb30(u8 *, s32, s32);
void *func_0208aeec(s32);

typedef struct {
    W a;
    volatile s32 b;
} VW;

static inline void Mk(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    func_02016f38(o, id, res, v.a, y, 0);
}

static inline void Mk1(u8 *o, s32 id, void *res, s32 x, s32 y) {
    VW v;
    v.b   = y;
    v.a.v = x;
    func_02016f38(o, id, res, v.a, y, 1);
}

void func_ov002_0214b218(u8 *arg0) {
    u16 a20;
    u16 a22;
    u16 a24;
    u16 a26;
    u16 a28;
    V lv;
    struct {
        HH h7c;
        B4 b80;
        HH h84;
        B4 b88;
        HH h8c;
        B4 b90;
        HH h94;
        B4 b98;
        HH h9c;
        B4 ba0;
        HH ha4;
        B4 ba8;
        HH hac;
        B4 bb0;
    } fr;
    u8 *pp;
    s32 res;
    s32 off;
    s32 px;
    s32 py;
    u8 i;

    a20 = data_ov002_0214bc48;
    a22 = data_ov002_0214bc40;
    a24 = data_ov002_0214bc44;
    func_0203cfe4(0);
    func_0203cef8(0x1000);
    if (*(s32 *) (arg0 + 0x260) == 0x33) {
        func_ov002_0214a91c(arg0);
    } else {
        func_ov002_0214ae5c(arg0);
    }
    func_0203d23c(3, *(H *) &a22);
    if (arg0[0x26c] == 0) {
        pp                = (u8 *) &fr.b80;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.h7c;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203e270(3, 0x1dec, 1, 0, 0, 0x100, fr.h7c, fr.b80, 0);
    } else {
        pp                = (u8 *) &fr.b88;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.h84;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203e270(3, 0xd52, 1, 0, 0, 0x100, fr.h84, fr.b88, 1);
    }
    func_0203d23c(2, *(H *) &a20);
    if (arg0[0x26c] == 0) {
        pp                = (u8 *) &fr.b90;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.h8c;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203e270(2, 0x1deb, 1, 0, 0, 0x100, fr.h8c, fr.b90, 0);
    } else {
        pp                = (u8 *) &fr.b98;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.h94;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203e270(2, 0xd51, 1, 0, 0, 0x100, fr.h94, fr.b98, 1);
    }
    if (arg0[0x26c] == 0) {
        a26 = data_ov002_0214bbf4[1];
        func_0203d23c(1, *(H *) &a26);
        func_0203cc3c(1, 0);
        pp                = (u8 *) &fr.ba0;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.h9c;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203ded0(*(H *) &a26, 0x1dea, 1, 0, 0, 0, 0x100, fr.h9c, fr.ba0, 0);
        a28 = data_ov002_0214bbf4[0];
        func_0203d23c(1, *(H *) &a28);
        func_0203cc3c(1, 0);
        pp                = (u8 *) &fr.ba8;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.ha4;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203ded0(*(H *) &a28, 0x1de9, 1, 0, 0, 0, 0x100, fr.ha4, fr.ba8, 0);
        func_0203d0ac(1);
        func_0203d0d8(1);
    } else {
        res = 0xd59;
        switch (*(s32 *) (arg0 + 0x260)) {
            case 0x30:
                res = 0xd5b;
                break;
            case 0x29:
                res = 0xd5a;
                break;
            case 0x2f:
                break;
            case 0x2e:
                res = 0xd5c;
                break;
        }
        func_0203d23c(1, *(H *) &data_ov002_0214bbf0);
        pp                = (u8 *) &fr.bb0;
        pp[0]             = 0;
        pp[1]             = 0;
        pp[2]             = 0;
        pp[3]             = 0;
        pp                = (u8 *) &fr.hac;
        *(u16 *) pp       = 0;
        *(u16 *) (pp + 2) = 0;
        func_0203e270(1, res, 1, 0, 0, 0x100, fr.hac, fr.bb0, 6);
        func_0203ce08(1);
    }
    func_02051dbc(*(H *) &a24);
    func_0203d23c(0, *(H *) &a24);
    func_0203cc3c(0, 0);
    func_02050718(0x20, 0x21, 0x2e, 0x2e, 0);
    func_02049c88();
    *(s32 *) (arg0 + 0x268) = 0;
    off                     = arg0[0x26c] * 0x18;
    Mk1(arg0 + 0x214, 7, data_ov002_0214bc5c, *(s16 *) (data_ov002_0214bc08 + off) << 12,
        *(s16 *) (data_ov002_0214bc0a + off) << 12);
    *(u32 *) (*(u8 **) (arg0 + 0x214) + 4) &= ~1;
    if (arg0[0x26c] == 0) {
        Mk(arg0 + 0x218, 7, data_ov002_0214bc64, 0x2d000, 0xa8000);
        Mk(arg0 + 0x21c, 8, data_ov002_0214bc54, 0x2d000, 0xa8000);
        Mk(arg0 + 0x220, 7, data_ov002_0214bc7c, 0x4d000, 0xa8000);
        Mk(arg0 + 0x224, 8, data_ov002_0214bc84, 0x4d000, 0xa8000);
    }
    off = arg0[0x26c] * 4;
    Mk(arg0 + 0x228, 7, data_ov002_0214bc8c, (*(s16 *) (data_ov002_0214bbf8 + off) + 0x10) << 12,
       (*(s16 *) (data_ov002_0214bbf8 + 2 + off) + 0x10) << 12);
    off = arg0[0x26c] * 4;
    Mk(arg0 + 0x22c, 8, data_ov002_0214bc74, (*(s16 *) (data_ov002_0214bbf8 + off) + 0x10) << 12,
       (*(s16 *) (data_ov002_0214bbf8 + 2 + off) + 0x10) << 12);
    Mk(arg0 + 0x230, 7, data_ov002_0214bc6c, 0xeb000, 0x13000);
    Mk(arg0 + 0x234, 8, data_ov002_0214bc4c, 0xeb000, 0x13000);
    if (arg0[0x26c] == 0) {
        *(u32 *) (*(u8 **) (arg0 + 0x218) + 4) &= ~1;
        *(u32 *) (*(u8 **) (arg0 + 0x220) + 4) &= ~1;
    }
    *(u32 *) (*(u8 **) (arg0 + 0x228) + 4) &= ~1;
    *(u32 *) (*(u8 **) (arg0 + 0x230) + 4) &= ~1;
    arg0[0x238]             = 0;
    arg0[0x239]             = 0;
    arg0[0x23a]             = 0;
    *(s32 *) (arg0 + 0x254) = 0;
    *(s32 *) (arg0 + 0x258) = 1;
    arg0[0x25c]             = 1;
    arg0[0x25d]             = 0;
    func_0200fb30(*(u8 **) (data_0213e0a8 + 0xf8), 1, 0);
    px = 0xc1;
    py = 0x58;
    for (i = 0; i < 6; i++) {
        lv.b = py << 12;
        lv.a = px << 12;
        if (i < *(s32 *) (data_0213df5c + 0x2164)) {
            func_02016f38(arg0 + 0x23c + i * 4, i + 9, func_0208aeec(*(u16 *) (data_0213df5c + i * 2 + 0x28) + 0x3b),
                          *(W *) &lv, lv.b, 0);
        } else {
            func_02016f38(arg0 + 0x23c + i * 4, i + 9, func_0208aeec(0x3b), *(W *) &lv, lv.b, 0);
            *(u32 *) (((u8 **) (arg0 + 0x23c))[i] + 4) &= ~1;
        }
        px += 0x27;
        if (px >= 0x100) {
            px = 0xc1;
            py += 0x28;
        }
    }
}
