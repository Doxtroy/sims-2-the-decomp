/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void func_02064720(s32, s32, s32);
extern u8 *data_0213df5c;
typedef struct {
    u8 a, b;
} P2;
typedef struct {
    u8 unk_000[0x336];
    P2 e[2];
} SS;
static inline u32 look(SS *base, s32 key) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if (key == base->e[i].a) {
            return base->e[i].b;
        }
    }
    return 0x58;
}
static inline void setbit(u32 *a, s32 n, s32 v) {
    a[n >> 5] = (~(1 << (n & 0x1F)) & a[n >> 5]) | (v << (n & 0x1F));
}
void func_02073490(u8 *arg0, s32 arg1, s32 arg2) {
    u32 v;
    setbit((u32 *) (arg0 + 0x218), arg1, arg2);
    v = look((SS *) arg0, arg1);
    if (v != 0x58) {
        func_02064720((s32) data_0213df5c, v, 1);
        if (arg1 == arg0[0x336]) {
            arg0[0x336] = 0x21;
            arg0[0x337] = 0x58;
        }
    }
    if (arg1 != 0x1C) {
        return;
    }
    if (arg2 != 0) {
        u8 *d                 = data_0213df5c;
        *(s32 *) (d + 0x44dc) = *(s32 *) (d + 0x4814);
    }
}
