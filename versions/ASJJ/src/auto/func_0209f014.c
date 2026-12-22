/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x80];
    u32 v80;
    u32 v84;
    s16 v88;
    s16 pad8a;
    s16 v8c;
    s16 v8e;
    u8 pad90[4];
    u8 *v94;
    u8 v98;
    u8 v99[1];
} Ctx;

void func_02046398(s32, s32, s32);
u8 *func_02051fe0(u32, u8 *);
void func_0209e720(s32, s32, u8 *, s32);
void func_0209e7bc(s32, s32, u8 *, s32);
void func_0209e858(void);
void func_0209eb7c(void);
void func_0209eddc(void);
s32 func_020bb91c(u8 *, s32, s32, s32, u8);
extern u8 data_02124668[];
extern u8 data_02124678[];
extern u8 data_02124688[][5];
extern u8 *data_0213df5c;
extern s32 data_0213e1f4;
extern Ctx *data_0213e1f8;

void func_0209f014(void) {
    u8 y;
    u8 *t;
    u8 x;
    u8 *s;
    s32 c;

    func_02046398(data_0213e1f4, 0, 0x1000);
    func_0209eb7c();
    func_0209e858();
    func_0209eddc();
    func_0209e7bc((u8) data_0213e1f8->v88, 0x74, data_02124668, 1);
    s = func_02051fe0(data_0213e1f8->v80, data_0213e1f8->v99);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_0209e720(x, 2, data_02124688[c - '0'], 1);
            x += 4;
        }
    }
    t = func_02051fe0(data_0213e1f8->v84, data_0213e1f8->v99);
    y = 0x20;
    for (c = *t; c != 0; c = *++t) {
        if (c >= '0' && c <= '9') {
            func_0209e720(y, 2, data_02124688[c - '0'], 1);
            y += 4;
        }
    }
    func_0209e7bc((u8) data_0213e1f8->v8c, (u8) data_0213e1f8->v8e, data_02124678, 3);
    if (data_0213e1f8->v98 == 0) {
        if (data_0213e1f8->v84 >= *(u32 *) (data_0213df5c + 0x4690)) {
            *(u32 *) (data_0213df5c + 0x4690) = data_0213e1f8->v84;
        }
    }
    func_020bb91c(data_0213e1f8->v94 + 0x1a4, 1, data_0213e1f4, 0x1000, 0);
}
