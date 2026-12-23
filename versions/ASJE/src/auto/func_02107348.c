/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

typedef struct {
    u16 f0;
    u16 f2;
} Lock;

typedef struct {
    u16 f0;
    u8 f2[3];
    u8 pad5;
    u16 f6;
    u32 f8;
} Hdr;

typedef struct {
    u8 pad0[0x80];
    u8 f80[0x2C];
    u32 fac;
    u16 fb0;
    u8 pad_b2[3];
    u8 fb5[3];
    u8 pad_b8[6];
    u16 fbe;
} RomHdr;

extern s32 data_021493e4;
extern Lock data_021493e0;
extern u8 data_02149400[];
extern u8 data_02149404[];

s32 _Z29AcknowledgeSpecificInterruptsj(s32);
void func_02106f90(u16, void *);
void func_02107044(void *);
void func_020fad20(void *, u32);
void func_020fc3b8(u32, const void *, void *, u32);
void func_02107010(void *);
void func_02106f68(u16, void *);
void func_020fc964(u32, void *, u32);
void func_020facec(void);
void func_02106f04(u32);
void WaitByLoop(s32);

static inline RomHdr *Rom(void) {
    return (RomHdr *) (u32) data_02149400;
}

static inline Hdr *Hw(void) {
    return (Hdr *) 0x027FFC30;
}

static inline u16 SetIme(u16 v) {
    u16 prev                     = *(volatile u16 *) 0x04000208;
    *(volatile u16 *) 0x04000208 = v;
    return prev;
}

void func_02107348(void) {
    s32 mask;
    u16 ime;
    s32 bit;
    s32 i;
    u32 lockInfo[2];
    u8 buf[12];

    if (data_021493e4 != 0) {
        return;
    }
    data_021493e4 = 1;
    if (!(*(volatile u16 *) 0x04000300 & 1)) {
        return;
    }
    mask = _Z29AcknowledgeSpecificInterruptsj(0x40000);
    ime  = SetIme(1);
    func_02106f90(data_021493e0.f2, lockInfo);
    bit = (*(volatile u16 *) 0x04000204 & 0x8000) >> 15;
    func_02107044(buf);
    *(volatile u16 *) 0x04000204 &= ~0x8000;
    func_020fad20(Rom()->f80, 0x40);
    func_020fc3b8(1, (void *) 0x08000080, Rom()->f80, 0x40);
    *(volatile u16 *) 0x04000204 = (*(volatile u16 *) 0x04000204 & ~0x8000) | (bit << 15);
    func_02107010(buf);
    func_02106f68(data_021493e0.f2, lockInfo);
    {
        RomHdr *rom = (RomHdr *) data_02149400;
        Hw()->f0    = rom->fbe;
        for (i = 0; i < 3; i++) {
            Hw()->f2[i] = rom->fb5[i];
        }
        Hw()->f6 = rom->fb0;
        Hw()->f8 = rom->fac;
    }
    func_020fc964(0xFFFF0020, data_02149404, 0x9C);
    func_020facec();
    func_02106f04(((u32) Rom() - 0x02000000) >> 5 << 6 | 1);
    while (data_021493e0.f0 != 1) {
        WaitByLoop(1);
    }
    SetIme(ime);
    _Z29AcknowledgeSpecificInterruptsj(mask);
}
