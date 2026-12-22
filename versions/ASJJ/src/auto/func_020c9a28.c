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

extern u8 data_0213d290[];
extern u8 *data_0213df5c;
extern u8 data_0213d2b4[];
extern P data_02127490[];
extern u8 data_02141fe8;

void func_020c3af4(u8 *, u8 *);
void func_0203c7e4(s32, s32, s32, s32, s32, s16);
void func_02046398(void *, s32, s32);
u16 func_020c43cc(void);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_0210a188(void *, void *);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (data_0213df5c + 0x47a4);
    if (idx < 0) {
        idx = func_020c43cc();
    }
    return g + 0x220 + idx * 0x4c;
}

u8 func_020c9a28(u8 *arg0) {
    u8 buf[0x34];
    S s;
    u16 y    = 0x29;
    u8 count = 0;
    s32 i;

    func_020c3af4(*(u8 **) (data_0213df5c + 0x47a4) + 0x434, data_0213d2b4 + *(s32 *) (data_0213d290 + 0xa4) * 0x30);
    s = *(S *) (*(u8 **) (data_0213df5c + 0x47a4) + 0x244);
    if (s.f8 != *(u16 *) (arg0 + 0x2c)) {
        *(u16 *) (arg0 + 0x2c) = s.f8;
        func_0203c7e4(0, 0, 4, 0x20, 0x13, 0);
        for (i = 0; i < 4; i++) {
            y += 0x2e;
            if (s.f8 & (1 << (u16) i)) {
                func_02046398(buf, 0, 0x32);
                func_0210a188(buf, GetPlayer(i) + 0x14);
                if ((s8) buf[0] != 0) {
                    func_0205134c(y, data_02127490[i].x, data_02127490[i].y, buf, 0);
                } else {
                    *(u16 *) (arg0 + 0x2c) = 0;
                }
                count++;
            }
        }
        data_02141fe8 = count;
    }
    return count;
}
