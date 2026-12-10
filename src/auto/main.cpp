/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

struct Cfg {
    s32 unk0;
    Fx32 a;
    Fx32 b;
};

struct Opts {
    Cfg *cfg;
    u8 pad[0x98];
    s32 x9c;
};

struct Timer {
    u8 pad[0x1c];
    u32 now;
    u32 last;
    u8 pad24[0xc];
    u8 frame;
};

extern "C" {
void func_0204c6c8(void);
void func_020fbd28(void);
void func_021016a8(void);
void func_02101f28(void);
void func_0210294c(void);
void func_020f6634(void);
void func_020f63f8(s32);
void func_020f658c(void);
void func_02103360(void);
void func_020fd444(void);
void func_020f9b40(s32, void (*)(void));
void func_02001980(void);
u32 _Z24EnableSpecificInterruptsj(u32);
void func_020fca8c(s32, void *, s32);
void func_0204460c(void);
void func_020452fc(void);
void func_02046668(void);
void *func_0204688c(s32, s32, s32);
void func_02042fac(void *);
void func_0204ccf8(void);
void func_02065ae0(void *);
void func_02065538(void *);
void func_02051d18(void);
void func_02052298(void);
void func_0203e5fc(void);
s32 func_0203b8b4(void);
void func_0204e728(void *);
void func_0204d44c(void);
void func_02056208(void *, Fx32);
void func_02056124(void *, Fx32, s32);
void func_020bcd60(void *);
void func_0204efa8(void);
void func_0204ef80(s32, s32);
void func_020f6484(void *, s32);
void func_0204ee30(s32, s32);
void func_020481c4(void *);
void func_020502c8(void);
void func_0203d31c(void);
void func_0201084c(void);
void func_0203f308(void);
void func_0204953c(void);
void func_0204fcc0(void *);
void func_02088180(void *);
void func_020f65d4(s32);
void func_020d637c(void);
void func_020452a8(void);
void func_02048108(void *, s32, s32, s32, s32, s32);
void func_0204e048(u8 *);
void func_02047bf0(void *);
u32 func_020480e8(void *);
void func_020643dc(void *);
void VBlankIntrWait(void);
s32 func_020c44c4(void);
s32 func_020cbfd4(void);
void func_02064180(void *);
void func_020d62f0(void);
void func_021020f0(s32, s32, s32);
void func_020d62a0(void);
void func_02064058(void *);

extern s32 data_027e0000;
extern u32 data_027e0004;
extern Timer *data_027e00c4;
extern s32 data_02139224;
extern u8 data_02139228[];
extern u32 data_02139220;
extern u8 *data_0213e434;
extern Opts data_0213d7b0;
extern void *data_0213f98c;
extern void *data_0213d95c;
extern void *data_02139fa4;
extern u8 *data_0213d868;

static inline void Fill(void *d, s32 n) {
    volatile s32 v;
    v = 2;
    func_020fca8c(v, d, n);
}

void main(void) {
    s32 r;
    s32 saved;
    void *p;

    func_0204c6c8();
    func_020fbd28();
    func_021016a8();
    func_02101f28();
    func_0210294c();
    func_020f6634();
    func_020f63f8(2);
    *(vu16 *) 0x4000304 = (*(vu16 *) 0x4000304 & ~0x20e) | 0x20e;
    func_020f658c();
    *(vu32 *) 0x4001000 &= ~0x10000;
    func_02103360();
    func_020fd444();
    func_020f9b40(1, func_02001980);
    _Z24EnableSpecificInterruptsj(0x40001);
    *(vu16 *) 0x4000208;
    *(vu16 *) 0x4000208 = 1;
    data_027e0004       = 0;
    data_027e0000       = 0;
    data_02139224       = 0;
    Fill(data_02139228, 0x10);
    data_02139220 = 2;
    func_0204460c();
    func_020452fc();
    func_02046668();
    p = func_0204688c(0x40, 3, 4);
    if (p != 0) {
        func_02042fac(p);
    }
    func_0204ccf8();
    p = func_0204688c(0x4824, 3, 4);
    if (p != 0) {
        func_02065ae0(p);
    }
    func_02065538(data_0213e434);
    func_02051d18();
    func_02052298();
    func_0203e5fc();
    r = func_0203b8b4();
    if (r != 0) {
        p = func_0204688c(8, 3, 4);
        if (p != 0) {
            func_0204e728(p);
        }
        func_0204d44c();
        if (data_0213d7b0.x9c != -1) {
            func_02056208(data_0213e434 + 0x2f70, data_0213d7b0.cfg->a);
            func_02056124(data_0213e434 + 0x2f70, data_0213d7b0.cfg->b, 0);
        } else {
            func_02056208(data_0213e434 + 0x2f70, Fx32(0x1000));
            func_02056124(data_0213e434 + 0x2f70, Fx32(0x1000), 0);
        }
    }
    func_020bcd60(data_0213f98c);
    func_0204efa8();
    data_027e0000 = 1;
    func_0204ef80(0x3f, -16);
    func_020f6484((void *) 0x400006c, -16);
    func_0204ee30(0x3f, 0);
    data_027e0000 = 0;
    func_0204ef80(0x3f, -16);
    func_020f6484((void *) 0x400106c, -16);
    func_0204ee30(0x3f, 0);
    p = func_0204688c(0xe44, 3, 4);
    if (p != 0) {
        func_020481c4(p);
    }
    func_020502c8();
    func_0203d31c();
    func_0201084c();
    func_0203f308();
    func_0204953c();
    func_0204fcc0(data_0213d95c);
    p = func_0204688c(0x17c, 3, 4);
    if (p != 0) {
        func_02088180(p);
    }
    func_020f65d4(1);
    func_020d637c();
    func_020452a8();
    if (r == 0) {
        func_02048108(data_02139fa4, 0x2e, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0x2b, 1, 4, 0x97d, 0);
    } else if (data_0213d868[5] != 0) {
        func_0204e048(data_0213d868);
        func_02048108(data_02139fa4, 0x2e, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0x2b, 1, 4, 0x97f, 1);
    } else {
        func_02048108(data_02139fa4, 0x26, 0, 0x18, 0, 3);
        func_02048108(data_02139fa4, 0x2b, 1, 3, 0x32, 0);
    }
    for (;;) {
        saved = data_027e0000;
        func_02047bf0(data_02139fa4);
        if (func_020480e8(data_02139fa4) % 30 == 0) {
            func_020643dc(data_0213e434);
        }
        do {
            VBlankIntrWait();
        } while (data_027e00c4->now - data_027e00c4->last < data_02139220);
        if (func_020c44c4() != 0) {
            func_02048108(data_02139fa4, 0, 0, 0, 0, 0);
            func_02048108(data_02139fa4, 0x2d, 1, 0xa20, 0, 0);
        }
        data_027e00c4->last = data_027e00c4->now;
        data_027e0000       = saved;
        if ((u8) ((*(vu16 *) 0x27fffa8 & 0x8000) >> 15) == 1) {
            if (func_020cbfd4() != 0) {
                func_02048108(data_02139fa4, 0, 0, 0, 0, 0);
                func_02048108(data_02139fa4, 0x2d, 1, 0xa20, 0, 0);
            }
            if ((data_027e0004 & 0x200000) == 0) {
                func_02064180(data_0213e434);
                func_020d62f0();
                func_021020f0(0xc, 0, 0);
                func_020d62a0();
                func_02064058(data_0213e434);
            }
        }
        data_027e00c4->frame++;
    }
}
}
