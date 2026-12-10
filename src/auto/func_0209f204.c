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

void func_02046384(s32, s32, s32);
u8 *func_02051d90(u32, u8 *);
void func_0209e910(s32, s32, u8 *, s32);
void func_0209e9ac(s32, s32, u8 *, s32);
void func_0209ea48(void);
void func_0209ed6c(void);
void func_0209efcc(void);
s32 func_020bbde8(u8 *, s32, s32, s32, u8);
extern u8 data_02124b3c[];
extern u8 data_02124b4c[];
extern u8 data_02124b5c[][5];
extern u8 *data_0213e434;
extern s32 data_0213e6cc;
extern Ctx *data_0213e6d0;

void func_0209f204(void) {
    u8 y;
    u8 *t;
    u8 x;
    u8 *s;
    s32 c;

    func_02046384(data_0213e6cc, 0, 0x1000);
    func_0209ed6c();
    func_0209ea48();
    func_0209efcc();
    func_0209e9ac((u8) data_0213e6d0->v88, 0x74, data_02124b3c, 1);
    s = func_02051d90(data_0213e6d0->v80, data_0213e6d0->v99);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_0209e910(x, 2, data_02124b5c[c - '0'], 1);
            x += 4;
        }
    }
    t = func_02051d90(data_0213e6d0->v84, data_0213e6d0->v99);
    y = 0x20;
    for (c = *t; c != 0; c = *++t) {
        if (c >= '0' && c <= '9') {
            func_0209e910(y, 2, data_02124b5c[c - '0'], 1);
            y += 4;
        }
    }
    func_0209e9ac((u8) data_0213e6d0->v8c, (u8) data_0213e6d0->v8e, data_02124b4c, 3);
    if (data_0213e6d0->v98 == 0) {
        if (data_0213e6d0->v84 >= *(u32 *) (data_0213e434 + 0x4688)) {
            *(u32 *) (data_0213e434 + 0x4688) = data_0213e6d0->v84;
        }
    }
    func_020bbde8(data_0213e6d0->v94 + 0x1a4, 1, data_0213e6cc, 0x1000, 0);
}
