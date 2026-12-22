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

void func_0204630c(s32, s32, s32);
u8 *func_02051d18(u32, u8 *);
void func_0209e848(s32, s32, u8 *, s32);
void func_0209e8e4(s32, s32, u8 *, s32);
void func_0209e980(void);
void func_0209eca4(void);
void func_0209ef04(void);
s32 func_020bbd20(u8 *, s32, s32, s32, u8);
extern u8 data_02124a00[];
extern u8 data_02124a10[];
extern u8 data_02124a20[][5];
extern u8 *data_0213e2f4;
extern s32 data_0213e58c;
extern Ctx *data_0213e590;

void func_0209f13c(void) {
    u8 y;
    u8 *t;
    u8 x;
    u8 *s;
    s32 c;

    func_0204630c(data_0213e58c, 0, 0x1000);
    func_0209eca4();
    func_0209e980();
    func_0209ef04();
    func_0209e8e4((u8) data_0213e590->v88, 0x74, data_02124a00, 1);
    s = func_02051d18(data_0213e590->v80, data_0213e590->v99);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_0209e848(x, 2, data_02124a20[c - '0'], 1);
            x += 4;
        }
    }
    t = func_02051d18(data_0213e590->v84, data_0213e590->v99);
    y = 0x20;
    for (c = *t; c != 0; c = *++t) {
        if (c >= '0' && c <= '9') {
            func_0209e848(y, 2, data_02124a20[c - '0'], 1);
            y += 4;
        }
    }
    func_0209e8e4((u8) data_0213e590->v8c, (u8) data_0213e590->v8e, data_02124a10, 3);
    if (data_0213e590->v98 == 0) {
        if (data_0213e590->v84 >= *(u32 *) (data_0213e2f4 + 0x4688)) {
            *(u32 *) (data_0213e2f4 + 0x4688) = data_0213e590->v84;
        }
    }
    func_020bbd20(data_0213e590->v94 + 0x1a4, 1, data_0213e58c, 0x1000, 0);
}
