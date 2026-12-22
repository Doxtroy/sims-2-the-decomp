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

extern u8 data_0213d670[];
extern u8 *data_0213e2f4;
extern u8 data_0213d694[];
extern P data_02127828[];
extern u8 data_02142388;

void func_020c3f44(u8 *, u8 *);
void func_0203c738(s32, s32, s32, s32, s32, s16);
void func_0204630c(void *, s32, s32);
u16 func_020c481c(void);
void func_020512c0(s32, s32, s32, u8 *, s32);
void func_0210a560(void *, void *);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213e2f4 + 0x479c);
    if (idx < 0) {
        idx = func_020c481c();
    }
    return g + 0x220 + idx * 0x44;
}

u8 func_020c9e78(u8 *arg0) {
    u8 buf[0x34];
    S s;
    u16 y    = 0x29;
    u8 count = 0;
    s32 i;

    func_020c3f44(*(u8 **) (data_0213e2f4 + 0x479c) + 0x434, data_0213d694 + *(s32 *) (data_0213d670 + 0xa4) * 0x30);
    s = *(S *) (*(u8 **) (data_0213e2f4 + 0x479c) + 0x23c);
    if (s.f8 != *(u16 *) (arg0 + 0x2c)) {
        *(u16 *) (arg0 + 0x2c) = s.f8;
        func_0203c738(0, 0, 4, 0x20, 0x13, 0);
        for (i = 0; i < 4; i++) {
            y += 0x2e;
            if (s.f8 & (1 << (u16) i)) {
                func_0204630c(buf, 0, 0x32);
                func_0210a560(buf, GetPlayer(i) + 0x14);
                if ((s8) buf[0] != 0) {
                    func_020512c0(y, data_02127828[i].x, data_02127828[i].y, buf, 0);
                } else {
                    *(u16 *) (arg0 + 0x2c) = 0;
                }
                count++;
            }
        }
        data_02142388 = count;
    }
    return count;
}
