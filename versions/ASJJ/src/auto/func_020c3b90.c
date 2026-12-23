/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Crc {
    u16 v;
} Crc;

typedef struct Rec {
    u8 unk_00[0x24];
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
    u8 unk_350[0x420 - 0x350];
    Rec own;
    u8 valid[4];
    Crc hist[12];
    u8 active;
} Sync;

extern void *data_02139a84;

void func_020fc75c(void *src, void *dst, u32 size);
s32 func_020c6d2c(void);
s32 func_020c6c04(void *);
void *func_020c6be4(u16);
s32 func_020cbac0(void);
void func_0204811c(void *, s32, s32, s32, s32, s32);
Rec *func_020c3e28(Sync *, s32);
s32 func_020c3e10(void *, u16);
s32 func_020c3b40(Crc *, Crc *);
void func_020c3af0(Crc *);
void VBlankIntrWait(void);

static inline s32 Exchange(Sync *s) {
    u16 i;
    void *src;
    Rec *dst;

    func_020fc75c(&s->own, s->send, 0x4c);
    if (func_020c6d2c() == 5) {
        while (func_020c6c04(s->send) == 0) {
            if (func_020c6d2c() != 5) {
                return 0;
            }
            VBlankIntrWait();
        }
        for (i = 0; i < 4; i++) {
            src = func_020c6be4(i);
            dst = &s->recs[i];
            if (src != NULL) {
                func_020fc75c(src, dst, 0x4c);
                s->valid[i] = 1;
            } else {
                s->valid[i] = 0;
            }
        }
    } else {
        if (func_020cbac0() != 0) {
            func_0204811c(data_02139a84, 0x2E, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0x2D, 1, 0xA20, 0, 0);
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

    if (func_020c3e28(s, -1)->frame != 0 && func_020c3e28(s, -1)->ready != 0) {
        for (i = 0; i < 4; i++) {
            if (func_020c3e10(&func_020c3e28(s, 0)->crc, i) != 0) {
                idx = func_020c3e28(s, i)->frame & 0xB;
                c   = func_020c3e28(s, i)->crc;
                h   = &s->hist[idx];
                if (func_020c3b40(h, &c) == 0) {
                    func_020c3af0(h);
                    func_020c3af0(&c);
                    return 0;
                }
            }
        }
    }
    return 1;
}

s32 func_020c3b90(Sync *s) {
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
