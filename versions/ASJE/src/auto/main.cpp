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
void func_0204c650(void);
void func_020fbbec(void);
void func_0210156c(void);
void func_02101dec(void);
void func_02102810(void);
void func_020f64f8(void);
void func_020f62bc(s32);
void func_020f6450(void);
void func_02103224(void);
void func_020fd308(void);
void func_020f9a04(s32, void (*)(void));
void func_02001980(void);
u32 _Z24EnableSpecificInterruptsj(u32);
void func_020fc950(s32, void *, s32);
void func_02044594(void);
void func_02045284(void);
void func_020465f0(void);
void *func_02046814(s32, s32, s32);
void func_02042f34(void *);
void func_0204cc80(void);
void func_02065a68(void *);
void func_020654c0(void *);
void func_02051ca0(void);
void func_02052220(void);
void func_0203e584(void);
s32 func_0203b83c(void);
void func_0204e6b0(void *);
void func_0204d3d4(void);
void func_02056190(void *, Fx32);
void func_020560ac(void *, Fx32, s32);
void func_020bcc98(void *);
void func_0204ef30(void);
void func_0204ef08(s32, s32);
void func_020f6348(void *, s32);
void func_0204edb8(s32, s32);
void func_0204814c(void *);
void func_02050250(void);
void func_0203d2a4(void);
void func_0201084c(void);
void func_0203f290(void);
void func_020494c4(void);
void func_0204fc48(void *);
void func_02088108(void *);
void func_020f6498(s32);
void func_020d6240(void);
void func_02045230(void);
void func_02048090(void *, s32, s32, s32, s32, s32);
void func_0204dfd0(u8 *);
void func_02047b78(void *);
u32 func_02048070(void *);
void func_02064364(void *);
void VBlankIntrWait(void);
s32 func_020c43fc(void);
s32 func_020cbe98(void);
void func_02064108(void *);
void func_020d61b4(void);
void func_02101fb4(s32, s32, s32);
void func_020d6164(void);
void func_02063fe0(void *);

extern s32 data_027e0000;
extern u32 data_027e0004;
extern Timer *data_027e00c4;
extern s32 data_021390e4;
extern u8 data_021390e8[];
extern u32 data_021390e0;
extern u8 *data_0213e2f4;
extern Opts data_0213d670;
extern void *data_0213f84c;
extern void *data_0213d81c;
extern void *data_02139e64;
extern u8 *data_0213d728;

static inline void Fill(void *d, s32 n) {
    volatile s32 v;
    v = 2;
    func_020fc950(v, d, n);
}

void main(void) {
    s32 r;
    s32 saved;
    void *p;

    func_0204c650();
    func_020fbbec();
    func_0210156c();
    func_02101dec();
    func_02102810();
    func_020f64f8();
    func_020f62bc(2);
    *(vu16 *) 0x4000304 = (*(vu16 *) 0x4000304 & ~0x20e) | 0x20e;
    func_020f6450();
    *(vu32 *) 0x4001000 &= ~0x10000;
    func_02103224();
    func_020fd308();
    func_020f9a04(1, func_02001980);
    _Z24EnableSpecificInterruptsj(0x40001);
    *(vu16 *) 0x4000208;
    *(vu16 *) 0x4000208 = 1;
    data_027e0004       = 0;
    data_027e0000       = 0;
    data_021390e4       = 0;
    Fill(data_021390e8, 0x10);
    data_021390e0 = 2;
    func_02044594();
    func_02045284();
    func_020465f0();
    p = func_02046814(0x40, 3, 4);
    if (p != 0) {
        func_02042f34(p);
    }
    func_0204cc80();
    p = func_02046814(0x4824, 3, 4);
    if (p != 0) {
        func_02065a68(p);
    }
    func_020654c0(data_0213e2f4);
    func_02051ca0();
    func_02052220();
    func_0203e584();
    r = func_0203b83c();
    if (r != 0) {
        p = func_02046814(8, 3, 4);
        if (p != 0) {
            func_0204e6b0(p);
        }
        func_0204d3d4();
        if (data_0213d670.x9c != -1) {
            func_02056190(data_0213e2f4 + 0x2f70, data_0213d670.cfg->a);
            func_020560ac(data_0213e2f4 + 0x2f70, data_0213d670.cfg->b, 0);
        } else {
            func_02056190(data_0213e2f4 + 0x2f70, Fx32(0x1000));
            func_020560ac(data_0213e2f4 + 0x2f70, Fx32(0x1000), 0);
        }
    }
    func_020bcc98(data_0213f84c);
    func_0204ef30();
    data_027e0000 = 1;
    func_0204ef08(0x3f, -16);
    func_020f6348((void *) 0x400006c, -16);
    func_0204edb8(0x3f, 0);
    data_027e0000 = 0;
    func_0204ef08(0x3f, -16);
    func_020f6348((void *) 0x400106c, -16);
    func_0204edb8(0x3f, 0);
    p = func_02046814(0xe44, 3, 4);
    if (p != 0) {
        func_0204814c(p);
    }
    func_02050250();
    func_0203d2a4();
    func_0201084c();
    func_0203f290();
    func_020494c4();
    func_0204fc48(data_0213d81c);
    p = func_02046814(0x17c, 3, 4);
    if (p != 0) {
        func_02088108(p);
    }
    func_020f6498(1);
    func_020d6240();
    func_02045230();
    if (r == 0) {
        func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x2b, 1, 4, 0x97d, 0);
    } else if (data_0213d728[5] != 0) {
        func_0204dfd0(data_0213d728);
        func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x2b, 1, 4, 0x97f, 1);
    } else {
        func_02048090(data_02139e64, 0x26, 0, 0x18, 0, 3);
        func_02048090(data_02139e64, 0x2b, 1, 3, 0x32, 0);
    }
    for (;;) {
        saved = data_027e0000;
        func_02047b78(data_02139e64);
        if (func_02048070(data_02139e64) % 30 == 0) {
            func_02064364(data_0213e2f4);
        }
        do {
            VBlankIntrWait();
        } while (data_027e00c4->now - data_027e00c4->last < data_021390e0);
        if (func_020c43fc() != 0) {
            func_02048090(data_02139e64, 0, 0, 0, 0, 0);
            func_02048090(data_02139e64, 0x2d, 1, 0xa20, 0, 0);
        }
        data_027e00c4->last = data_027e00c4->now;
        data_027e0000       = saved;
        if ((u8) ((*(vu16 *) 0x27fffa8 & 0x8000) >> 15) == 1) {
            if (func_020cbe98() != 0) {
                func_02048090(data_02139e64, 0, 0, 0, 0, 0);
                func_02048090(data_02139e64, 0x2d, 1, 0xa20, 0, 0);
            }
            if ((data_027e0004 & 0x200000) == 0) {
                func_02064108(data_0213e2f4);
                func_020d61b4();
                func_02101fb4(0xc, 0, 0);
                func_020d6164();
                func_02063fe0(data_0213e2f4);
            }
        }
        data_027e00c4->frame++;
    }
}
}
