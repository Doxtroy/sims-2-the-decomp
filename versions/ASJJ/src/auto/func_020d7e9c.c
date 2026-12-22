/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Chan {
    u8 *ptr;
    s32 pos;
    u32 step;
    u8 regs[0x20];
    u8 active;
    u8 pad[3];
} Chan;

typedef struct G {
    u8 pad0[0xc];
    u32 flags0c;
    u8 pad1[0x4ec - 0x10];
    u32 flags;
    u8 mode;
    u8 pad2[0x51c - 0x4f1];
    Chan ch[2];
    u8 *buf;
    u32 size;
    u8 pad3[0x58e - 0x584];
    u8 vol;
    u8 pan;
    u8 pad4[0x65b - 0x590];
    u8 b65b;
} G;

typedef struct H {
    u8 pad[0x8c];
    u16 h;
} H;

extern G data_02142368;
extern H data_02142868;
extern u8 data_021366ac[];
extern u8 data_02142864[];
extern u8 data_02142858[];
extern u8 data_02142890[];
extern u8 data_021428c0[];

void func_020fd220(s32);
void func_020fce8c(u32, u32, u32, u32);
void func_02046398(void *, s32, u32);
u8 *func_020462e0(u8 *, u8 *, u32);
void func_020d7cb0(u8 *);
void func_020fce40(s32, s32, void *, u32, s32, s32, s32);
void func_020fccc0(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
void func_020fcdfc(s32, s32, s32, void *, s32);
void lbl_020fcefc(u32, u32, u32, u32);
void func_020d7e38(void);

void func_020d7e9c(void) {
    s32 c;
    s32 r6;
    s32 a;
    s32 b;
    u32 f;
    u8 on;
    u32 div;
    u32 step;
    u32 s;
    s32 w;
    u16 h;

    r6 = 0;
    f  = data_02142368.flags;
    if (f == 0) {
        return;
    }
    if (!(f & 0x20)) {
        if (f != 0 && !(f & 0x20)) {
            func_020fd220(1);
            func_020fce8c(10, 3, 2, r6);
            data_02142368.flags |= 0x20;
        }
    }
    func_02046398(data_02142368.buf, 0, data_02142368.size * 2);
    if (data_02142368.mode != 7) {
        data_02142368.b65b |= 2;
        if (data_02142368.mode < 2) {
            func_020462e0(data_02142864, data_021366ac + data_02142368.mode * 0x20, 0x20);
        } else if (data_02142368.mode < 7) {
            func_020d7cb0(data_02142858);
        }
        f = data_02142368.flags;
        if (f & 0x10) {
            on                         = (f & 4) ? 1 : 0;
            div                        = (on == 1) ? 2 : 1;
            data_02142368.ch[0].active = on;
            data_02142368.ch[0].ptr    = data_02142368.buf;
            data_02142368.ch[0].pos    = 0;
            step                       = 0x1000 / div;
            data_02142368.ch[0].step   = step;
            func_02046398(data_02142890, 0, 0x20);
            data_02142368.ch[1].active = on;
            data_02142368.ch[1].ptr    = data_02142368.buf + 0x1000;
            data_02142368.ch[1].pos    = 0;
            data_02142368.ch[1].step   = step;
            func_02046398(data_021428c0, 0, 0x20);
        }
    } else {
        data_02142368.b65b &= ~2;
    }
    data_02142368.flags &= ~0x10;
    f = data_02142368.flags;
    if (f & 4) {
        a = 0;
        b = 1;
    } else {
        a = 1;
        b = 0;
    }
    switch (f & 3) {
        case 1:
            c = 1;
            break;
        case 2:
            c = 0;
            break;
    }
    func_020fd220(6);
    func_020fce40(0, a, data_02142368.buf, data_02142368.size >> 2, 1, c, c);
    func_020fccc0(1, b, data_02142368.buf, 1, 0, data_02142368.size >> 2, data_02142368.vol, 0, data_02142868.h,
                  data_02142368.pan);
    func_020fce40(1, a, data_02142368.buf + 0x1000, data_02142368.size >> 2, 1, c, c);
    func_020fccc0(3, b, data_02142368.buf + 0x1000, 1, 0, data_02142368.size >> 2, data_02142368.vol, 0, data_02142868.h,
                  0x7f - data_02142368.pan);
    if (data_02142368.mode != 7) {
        r6 = 2;
        s  = data_02142368.size >> 1;
        w  = 0x20;
        if (data_02142368.flags & 4) {
            s = (s32) s >> 1;
            w >>= 1;
        }
        h = data_02142868.h;
        w = w * (h >> 5) + h;
        func_020fcdfc(1, w, (s32) (h * s) / 32, func_020d7e38, 0);
    }
    if (data_02142368.flags0c & 4) {
        return;
    }
    lbl_020fcefc(10, 3, r6, 0);
}
