/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02135100;
extern u32 data_02135108;
extern s32 data_0213510c;
extern s32 data_02135110;
extern u32 data_02140064;
extern s32 data_02140058;
extern u32 data_02140048;
extern u32 data_0214004c;
extern u32 data_02140040;
extern u32 data_02140070;
extern u32 data_02140054;
extern u16 data_0214002c;
extern u16 data_0214003c;
extern u32 data_0214006c;
extern u32 data_02140074;
extern u32 data_02140050;
extern char data_02135c08[];
extern char data_02135c20[];
extern char data_02135e04[];
extern char data_02135df0[];
extern char data_02135348[];
extern u8 data_02140c80[];

void func_020c8c24(const char *fmt, ...);
u32 func_02046808(u32 size, s32 heap, s32 align);
s32 func_020c717c(void);
s32 func_02105114(void *a, u16 b);
s32 func_020c8bfc(void);
void func_020c7014(s32 a);
void func_020c712c(s32 a);
s32 func_020c8824(void);
s32 func_020c85fc(void);

static inline u32 *MaxU(u32 *a, u32 *b) {
    return *a < *b ? b : a;
}
static inline s32 *MaxS(s32 *a, s32 *b) {
    return *a < *b ? b : a;
}

s32 func_020c83d4(void) {
    s32 h;
    s32 r;
    data_02140064 = *MaxU(&data_02135100, &data_02135108);
    data_02140058 = *MaxS(&data_0213510c, &data_02135110);
    if (data_02140048 == 0) {
        func_020c8c24(data_02135c08, data_02140064);
        data_0214004c = func_02046808(data_02140064 + 0x1f, 3, 4);
        data_02140048 = (data_0214004c + 0x1f) & ~0x1f;
    }
    if (data_02140040 == 0) {
        func_020c8c24(data_02135c20, data_02140058);
        data_02140070 = func_02046808(data_02140058 + 0x1f, 3, 4);
        data_02140040 = (data_02140070 + 0x1f) & ~0x1f;
    }
    func_020c8c24(data_02135c08, data_02140064);
    func_020c8c24(data_02135c20, data_02140058);
    data_02140054 = 0;
    data_0214002c = 0;
    data_0214003c = 1;
    data_0214006c = 0;
    data_02140074 = 0;
    func_020c8c24(data_02135e04, data_02135348, func_020c717c());
    data_02140050 = 0x2e;
    h             = func_02105114(data_02140c80, 2);
    if (h != 0) {
        func_020c8c24(data_02135df0, data_02135348, func_020c8bfc());
        func_020c7014(h);
        r = 0;
    } else {
        func_020c712c(3);
        if (func_020c8824() == 0) {
            r = 0;
        } else if (func_020c85fc() == 0) {
            r = 0;
        } else {
            r = 1;
        }
    }
    return r != 0;
}
