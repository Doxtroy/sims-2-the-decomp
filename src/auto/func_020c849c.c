/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u32 data_02135240;
extern u32 data_02135248;
extern s32 data_0213524c;
extern s32 data_02135250;
extern u32 data_021401a4;
extern s32 data_02140198;
extern u32 data_02140188;
extern u32 data_0214018c;
extern u32 data_02140180;
extern u32 data_021401b0;
extern u32 data_02140194;
extern u16 data_0214016c;
extern u16 data_0214017c;
extern u32 data_021401ac;
extern u32 data_021401b4;
extern u32 data_02140190;
extern char data_02135d48[];
extern char data_02135d60[];
extern char data_02135f44[];
extern char data_02135f30[];
extern char data_02135488[];
extern u8 data_02140dc0[];

void func_020c8cec(const char *fmt, ...);
u32 func_02046880(u32 size, s32 heap, s32 align);
s32 func_020c7244(void);
s32 func_02105250(void *a, u16 b);
s32 func_020c8cc4(void);
void func_020c70dc(s32 a);
void func_020c71f4(s32 a);
s32 func_020c88ec(void);
s32 func_020c86c4(void);

static inline u32 *MaxU(u32 *a, u32 *b) {
    return *a < *b ? b : a;
}
static inline s32 *MaxS(s32 *a, s32 *b) {
    return *a < *b ? b : a;
}

s32 func_020c849c(void) {
    s32 h;
    s32 r;
    data_021401a4 = *MaxU(&data_02135240, &data_02135248);
    data_02140198 = *MaxS(&data_0213524c, &data_02135250);
    if (data_02140188 == 0) {
        func_020c8cec(data_02135d48, data_021401a4);
        data_0214018c = func_02046880(data_021401a4 + 0x1f, 3, 4);
        data_02140188 = (data_0214018c + 0x1f) & ~0x1f;
    }
    if (data_02140180 == 0) {
        func_020c8cec(data_02135d60, data_02140198);
        data_021401b0 = func_02046880(data_02140198 + 0x1f, 3, 4);
        data_02140180 = (data_021401b0 + 0x1f) & ~0x1f;
    }
    func_020c8cec(data_02135d48, data_021401a4);
    func_020c8cec(data_02135d60, data_02140198);
    data_02140194 = 0;
    data_0214016c = 0;
    data_0214017c = 1;
    data_021401ac = 0;
    data_021401b4 = 0;
    func_020c8cec(data_02135f44, data_02135488, func_020c7244());
    data_02140190 = 0x2e;
    h             = func_02105250(data_02140dc0, 2);
    if (h != 0) {
        func_020c8cec(data_02135f30, data_02135488, func_020c8cc4());
        func_020c70dc(h);
        r = 0;
    } else {
        func_020c71f4(3);
        if (func_020c88ec() == 0) {
            r = 0;
        } else if (func_020c86c4() == 0) {
            r = 0;
        } else {
            r = 1;
        }
    }
    return r != 0;
}
