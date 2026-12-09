/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

typedef struct {
    s32 a;
    s32 b;
    u16 f8;
    u16 fa;
    s32 c;
    s32 d;
} S;

typedef struct {
    s16 x;
    s16 y;
} P;

extern u8 data_0213d7b0[];
extern u8 *data_0213e434;
extern u8 data_0213d7d4[];
extern P data_02127964[];
extern u8 data_021424c8;

void func_020c400c(u8 *, u8 *);
void func_0203c7b0(s32, s32, s32, s32, s32, s16);
void func_02046384(void *, s32, s32);
u16 func_020c48e4(void);
void func_02051338(s32, s32, s32, u8 *, s32);
void func_0210a69c(void *, void *);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213e434 + 0x479c);
    if (idx < 0) {
        idx = func_020c48e4();
    }
    return g + 0x220 + idx * 0x44;
}

u8 func_020c9f40(u8 *arg0) {
    u8 buf[0x34];
    S s;
    u16 y    = 0x29;
    u8 count = 0;
    s32 i;

    func_020c400c(*(u8 **) (data_0213e434 + 0x479c) + 0x434, data_0213d7d4 + *(s32 *) (data_0213d7b0 + 0xa4) * 0x30);
    s = *(S *) (*(u8 **) (data_0213e434 + 0x479c) + 0x23c);
    if (s.f8 != *(u16 *) (arg0 + 0x2c)) {
        *(u16 *) (arg0 + 0x2c) = s.f8;
        func_0203c7b0(0, 0, 4, 0x20, 0x13, 0);
        for (i = 0; i < 4; i++) {
            y += 0x2e;
            if (s.f8 & (1 << (u16) i)) {
                func_02046384(buf, 0, 0x32);
                func_0210a69c(buf, GetPlayer(i) + 0x14);
                if ((s8) buf[0] != 0) {
                    func_02051338(y, data_02127964[i].x, data_02127964[i].y, buf, 0);
                } else {
                    *(u16 *) (arg0 + 0x2c) = 0;
                }
                count++;
            }
        }
        data_021424c8 = count;
    }
    return count;
}
