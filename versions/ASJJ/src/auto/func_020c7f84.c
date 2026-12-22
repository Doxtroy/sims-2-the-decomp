/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02134d2c;
extern u32 data_02134d34;
extern s32 data_02134d38;
extern s32 data_02134d3c;
extern u32 data_0213fccc;
extern s32 data_0213fcc0;
extern u32 data_0213fcb0;
extern u32 data_0213fcb4;
extern u32 data_0213fca8;
extern u32 data_0213fcd8;
extern u32 data_0213fcbc;
extern u16 data_0213fc94;
extern u16 data_0213fca4;
extern u32 data_0213fcd4;
extern u32 data_0213fcdc;
extern u32 data_0213fcb8;
extern char data_02135834[];
extern char data_0213584c[];
extern char data_02135a30[];
extern char data_02135a1c[];
extern char data_02134f74[];
extern u8 data_021408e0[];

void func_020c87d4(const char *fmt, ...);
u32 func_02046894(u32 size, s32 heap, s32 align);
s32 func_020c6d2c(void);
s32 func_02104d3c(void *a, u16 b);
s32 func_020c87ac(void);
void func_020c6bc4(s32 a);
void func_020c6cdc(s32 a);
s32 func_020c83d4(void);
s32 func_020c81ac(void);

static inline u32 *MaxU(u32 *a, u32 *b) {
    return *a < *b ? b : a;
}
static inline s32 *MaxS(s32 *a, s32 *b) {
    return *a < *b ? b : a;
}

s32 func_020c7f84(void) {
    s32 h;
    s32 r;
    data_0213fccc = *MaxU(&data_02134d2c, &data_02134d34);
    data_0213fcc0 = *MaxS(&data_02134d38, &data_02134d3c);
    if (data_0213fcb0 == 0) {
        func_020c87d4(data_02135834, data_0213fccc);
        data_0213fcb4 = func_02046894(data_0213fccc + 0x1f, 3, 4);
        data_0213fcb0 = (data_0213fcb4 + 0x1f) & ~0x1f;
    }
    if (data_0213fca8 == 0) {
        func_020c87d4(data_0213584c, data_0213fcc0);
        data_0213fcd8 = func_02046894(data_0213fcc0 + 0x1f, 3, 4);
        data_0213fca8 = (data_0213fcd8 + 0x1f) & ~0x1f;
    }
    func_020c87d4(data_02135834, data_0213fccc);
    func_020c87d4(data_0213584c, data_0213fcc0);
    data_0213fcbc = 0;
    data_0213fc94 = 0;
    data_0213fca4 = 1;
    data_0213fcd4 = 0;
    data_0213fcdc = 0;
    func_020c87d4(data_02135a30, data_02134f74, func_020c6d2c());
    data_0213fcb8 = 0x2e;
    h             = func_02104d3c(data_021408e0, 2);
    if (h != 0) {
        func_020c87d4(data_02135a1c, data_02134f74, func_020c87ac());
        func_020c6bc4(h);
        r = 0;
    } else {
        func_020c6cdc(3);
        if (func_020c83d4() == 0) {
            r = 0;
        } else if (func_020c81ac() == 0) {
            r = 0;
        } else {
            r = 1;
        }
    }
    return r != 0;
}
