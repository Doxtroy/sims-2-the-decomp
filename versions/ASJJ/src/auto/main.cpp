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
void func_0204c6d4(void);
void func_020fb814(void);
void func_02101194(void);
void func_02101a14(void);
void func_02102438(void);
void func_020f6120(void);
void func_020f5ee4(s32);
void func_020f6078(void);
void func_02102e4c(void);
void func_020fcf30(void);
void func_020f962c(s32, void (*)(void));
void func_02001980(void);
u32 _Z24EnableSpecificInterruptsj(u32);
void func_020fc578(s32, void *, s32);
void func_02044620(void);
void func_02045310(void);
void func_0204667c(void);
void *func_020468a0(s32, s32, s32);
void func_02042fc0(void *);
void func_0204cd04(void);
void func_02065afc(void *);
void func_0206555c(void *);
void func_02051f54(void);
void func_020524e8(void);
void func_0203e664(void);
s32 func_0203b8e8(void);
void func_0204e6c4(void *);
void func_0204d3e8(void);
void func_02056418(void *, Fx32);
void func_02056334(void *, Fx32, s32);
void func_020bc894(void *);
void func_0204ef44(void);
void func_0204ef1c(s32, s32);
void func_020f5f70(void *, s32);
void func_0204edcc(s32, s32);
void func_020481d8(void *);
void func_02050264(void);
void func_0203d350(void);
void func_0201084c(void);
void func_0203f370(void);
void func_02049550(void);
void func_0204fc5c(void *);
void func_02088060(void *);
void func_020f60c0(s32);
void func_020d5e68(void);
void func_020452bc(void);
void func_0204811c(void *, s32, s32, s32, s32, s32);
void func_0204dfe4(u8 *);
void func_02047c04(void *);
u32 func_020480fc(void *);
void func_020644a0(void *);
void VBlankIntrWait(void);
s32 func_020c3fac(void);
s32 func_020cbac0(void);
void func_0206423c(void *);
void func_020d5ddc(void);
void func_02101bdc(s32, s32, s32);
void func_020d5d8c(void);
void func_02064114(void *);

extern s32 data_027e0000;
extern u32 data_027e0004;
extern Timer *data_027e00c4;
extern s32 data_02138d04;
extern u8 data_02138d08[];
extern u32 data_02138d00;
extern u8 *data_0213df5c;
extern Opts data_0213d290;
extern void *data_0213f4b4;
extern void *data_0213d43c;
extern void *data_02139a84;
extern u8 *data_0213d348;

static inline void Fill(void *d, s32 n) {
    volatile s32 v;
    v = 2;
    func_020fc578(v, d, n);
}

void main(void) {
    s32 r;
    s32 saved;
    void *p;

    func_0204c6d4();
    func_020fb814();
    func_02101194();
    func_02101a14();
    func_02102438();
    func_020f6120();
    func_020f5ee4(2);
    *(vu16 *) 0x4000304 = (*(vu16 *) 0x4000304 & ~0x20e) | 0x20e;
    func_020f6078();
    *(vu32 *) 0x4001000 &= ~0x10000;
    func_02102e4c();
    func_020fcf30();
    func_020f962c(1, func_02001980);
    _Z24EnableSpecificInterruptsj(0x40001);
    *(vu16 *) 0x4000208;
    *(vu16 *) 0x4000208 = 1;
    data_027e0004       = 0;
    data_027e0000       = 0;
    data_02138d04       = 0;
    Fill(data_02138d08, 0x10);
    data_02138d00 = 2;
    func_02044620();
    func_02045310();
    func_0204667c();
    p = func_020468a0(0x40, 3, 4);
    if (p != 0) {
        func_02042fc0(p);
    }
    func_0204cd04();
    p = func_020468a0(0x482c, 3, 4);
    if (p != 0) {
        func_02065afc(p);
    }
    func_0206555c(data_0213df5c);
    func_02051f54();
    func_020524e8();
    func_0203e664();
    r = func_0203b8e8();
    if (r != 0) {
        p = func_020468a0(8, 3, 4);
        if (p != 0) {
            func_0204e6c4(p);
        }
        func_0204d3e8();
        if (data_0213d290.x9c != -1) {
            func_02056418(data_0213df5c + 0x2f78, data_0213d290.cfg->a);
            func_02056334(data_0213df5c + 0x2f78, data_0213d290.cfg->b, 0);
        } else {
            func_02056418(data_0213df5c + 0x2f78, Fx32(0x1000));
            func_02056334(data_0213df5c + 0x2f78, Fx32(0x1000), 0);
        }
    }
    func_020bc894(data_0213f4b4);
    func_0204ef44();
    data_027e0000 = 1;
    func_0204ef1c(0x3f, -16);
    func_020f5f70((void *) 0x400006c, -16);
    func_0204edcc(0x3f, 0);
    data_027e0000 = 0;
    func_0204ef1c(0x3f, -16);
    func_020f5f70((void *) 0x400106c, -16);
    func_0204edcc(0x3f, 0);
    p = func_020468a0(0xe44, 3, 4);
    if (p != 0) {
        func_020481d8(p);
    }
    func_02050264();
    func_0203d350();
    func_0201084c();
    func_0203f370();
    func_02049550();
    func_0204fc5c(data_0213d43c);
    p = func_020468a0(0x17c, 3, 4);
    if (p != 0) {
        func_02088060(p);
    }
    func_020f60c0(1);
    func_020d5e68();
    func_020452bc();
    if (r == 0) {
        func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
        func_0204811c(data_02139a84, 0x2b, 1, 4, 0x97d, 0);
    } else if (data_0213d348[5] != 0) {
        func_0204dfe4(data_0213d348);
        func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
        func_0204811c(data_02139a84, 0x2b, 1, 4, 0x97f, 1);
    } else {
        func_0204811c(data_02139a84, 0x26, 0, 0x18, 0, 3);
        func_0204811c(data_02139a84, 0x2b, 1, 3, 0x32, 0);
    }
    for (;;) {
        saved = data_027e0000;
        func_02047c04(data_02139a84);
        if (func_020480fc(data_02139a84) % 30 == 0) {
            func_020644a0(data_0213df5c);
        }
        do {
            VBlankIntrWait();
        } while (data_027e00c4->now - data_027e00c4->last < data_02138d00);
        if (func_020c3fac() != 0) {
            func_0204811c(data_02139a84, 0, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0x2d, 1, 0xa20, 0, 0);
        }
        data_027e00c4->last = data_027e00c4->now;
        data_027e0000       = saved;
        if ((u8) ((*(vu16 *) 0x27fffa8 & 0x8000) >> 15) == 1) {
            if (func_020cbac0() != 0) {
                func_0204811c(data_02139a84, 0, 0, 0, 0, 0);
                func_0204811c(data_02139a84, 0x2d, 1, 0xa20, 0, 0);
            }
            if ((data_027e0004 & 0x200000) == 0) {
                func_0206423c(data_0213df5c);
                func_020d5ddc();
                func_02101bdc(0xc, 0, 0);
                func_020d5d8c();
                func_02064114(data_0213df5c);
            }
        }
        data_027e00c4->frame++;
    }
}
}
