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

extern G data_02142708;
extern H data_02142c08;
extern u8 data_02136a80[];
extern u8 data_02142c04[];
extern u8 data_02142bf8[];
extern u8 data_02142c30[];
extern u8 data_02142c60[];

void func_020fd5f8(s32);
void func_020fd264(u32, u32, u32, u32);
void func_0204630c(void *, s32, u32);
u8 *func_02046254(u8 *, u8 *, u32);
void func_020d8088(u8 *);
void func_020fd218(s32, s32, void *, u32, s32, s32, s32);
void func_020fd098(s32, s32, void *, s32, s32, s32, s32, s32, s32, s32);
void func_020fd1d4(s32, s32, s32, void *, s32);
void lbl_020fd2d4(u32, u32, u32, u32);
void func_020d8210(void);

void func_020d8274(void) {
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
    f  = data_02142708.flags;
    if (f == 0) {
        return;
    }
    if (!(f & 0x20)) {
        if (f != 0 && !(f & 0x20)) {
            func_020fd5f8(1);
            func_020fd264(10, 3, 2, r6);
            data_02142708.flags |= 0x20;
        }
    }
    func_0204630c(data_02142708.buf, 0, data_02142708.size * 2);
    if (data_02142708.mode != 7) {
        data_02142708.b65b |= 2;
        if (data_02142708.mode < 2) {
            func_02046254(data_02142c04, data_02136a80 + data_02142708.mode * 0x20, 0x20);
        } else if (data_02142708.mode < 7) {
            func_020d8088(data_02142bf8);
        }
        f = data_02142708.flags;
        if (f & 0x10) {
            on                         = (f & 4) ? 1 : 0;
            div                        = (on == 1) ? 2 : 1;
            data_02142708.ch[0].active = on;
            data_02142708.ch[0].ptr    = data_02142708.buf;
            data_02142708.ch[0].pos    = 0;
            step                       = 0x1000 / div;
            data_02142708.ch[0].step   = step;
            func_0204630c(data_02142c30, 0, 0x20);
            data_02142708.ch[1].active = on;
            data_02142708.ch[1].ptr    = data_02142708.buf + 0x1000;
            data_02142708.ch[1].pos    = 0;
            data_02142708.ch[1].step   = step;
            func_0204630c(data_02142c60, 0, 0x20);
        }
    } else {
        data_02142708.b65b &= ~2;
    }
    data_02142708.flags &= ~0x10;
    f = data_02142708.flags;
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
    func_020fd5f8(6);
    func_020fd218(0, a, data_02142708.buf, data_02142708.size >> 2, 1, c, c);
    func_020fd098(1, b, data_02142708.buf, 1, 0, data_02142708.size >> 2, data_02142708.vol, 0, data_02142c08.h,
                  data_02142708.pan);
    func_020fd218(1, a, data_02142708.buf + 0x1000, data_02142708.size >> 2, 1, c, c);
    func_020fd098(3, b, data_02142708.buf + 0x1000, 1, 0, data_02142708.size >> 2, data_02142708.vol, 0, data_02142c08.h,
                  0x7f - data_02142708.pan);
    if (data_02142708.mode != 7) {
        r6 = 2;
        s  = data_02142708.size >> 1;
        w  = 0x20;
        if (data_02142708.flags & 4) {
            s = (s32) s >> 1;
            w >>= 1;
        }
        h = data_02142c08.h;
        w = w * (h >> 5) + h;
        func_020fd1d4(1, w, (s32) (h * s) / 32, func_020d8210, 0);
    }
    if (data_02142708.flags0c & 4) {
        return;
    }
    lbl_020fd2d4(10, 3, r6, 0);
}
