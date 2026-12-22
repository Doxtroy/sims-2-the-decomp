/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Crc {
    u16 v;
} Crc;

typedef struct Rec {
    u8 unk_00[0x1C];
    Crc crc;
    u8 unk_1E[2];
    u32 frame;
    u16 mask;
    u8 unk_26[6];
    u8 ready;
    u8 unk_2D[0x17];
} Rec;

typedef struct Sync {
    u8 unk_00[0x20];
    u8 send[0x200];
    Rec recs[4];
    u8 unk_330[0x420 - 0x330];
    Rec own;
    u8 valid[4];
    Crc hist[12];
    u8 active;
} Sync;

extern void *data_02139fa4;

void func_020fcc70(void *src, void *dst, u32 size);
s32 func_020c7244(void);
s32 func_020c711c(void *);
void *func_020c70fc(u16);
s32 func_020cbfd4(void);
void func_02048108(void *, s32, s32, s32, s32, s32);
Rec *func_020c4348(Sync *, s32);
s32 func_020c4330(void *, u16);
s32 func_020c4058(Crc *, Crc *);
void func_020c4008(Crc *);
void VBlankIntrWait(void);

static inline s32 Exchange(Sync *s) {
    u16 i;
    void *src;
    Rec *dst;

    func_020fcc70(&s->own, s->send, 0x44);
    if (func_020c7244() == 5) {
        while (func_020c711c(s->send) == 0) {
            if (func_020c7244() != 5) {
                return 0;
            }
            VBlankIntrWait();
        }
        for (i = 0; i < 4; i++) {
            src = func_020c70fc(i);
            dst = &s->recs[i];
            if (src != NULL) {
                func_020fcc70(src, dst, 0x44);
                s->valid[i] = 1;
            } else {
                s->valid[i] = 0;
            }
        }
    } else {
        if (func_020cbfd4() != 0) {
            func_02048108(data_02139fa4, 0x2E, 0, 0, 0, 0);
            func_02048108(data_02139fa4, 0x2D, 1, 0xA20, 0, 0);
        }
        for (i = 0; i < 3; i++) {
            s->valid[i] = 0;
        }
    }
    return 1;
}

static inline s32 Check(Sync *s) {
    s32 i;
    u16 idx;
    Crc c;
    Crc *h;

    if (func_020c4348(s, -1)->frame != 0 && func_020c4348(s, -1)->ready != 0) {
        for (i = 0; i < 4; i++) {
            if (func_020c4330(&func_020c4348(s, 0)->crc, i) != 0) {
                idx = func_020c4348(s, i)->frame & 0xB;
                c   = func_020c4348(s, i)->crc;
                h   = &s->hist[idx];
                if (func_020c4058(h, &c) == 0) {
                    func_020c4008(h);
                    func_020c4008(&c);
                    return 0;
                }
            }
        }
    }
    return 1;
}

s32 func_020c40a8(Sync *s) {
    if (s->active != 0) {
        s->own.frame++;
        s->hist[(u16) (s->own.frame & 0xB)].v = s->own.crc.v;
    }
    if (Exchange(s) == 0) {
        return 1;
    }
    if (s->active != 0) {
        if (Check(s) == 0) {
            return 2;
        }
    }
    return 0;
}
