/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_027e0000;
extern s32 data_0213e2f4;
extern u8 data_0213e440;

u32 func_0204c9f8(u32 n);
void func_020645f4(s32 a, s32 b, s32 c);
void func_020117e8(void *obj, s32 kind, void *buf, s32 zero);
void func_02018acc(void *p);
void func_0201d0ac(void *p);
void func_02026b70(void *p);
void func_02019cdc(void *p);
void func_0202693c(void *p);
void func_0201c990(void *p);
void func_0202785c(void *p);

typedef struct {
    volatile s32 s1[2];
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 buf20[0x3c];
    u8 buf5c[0x1c];
    u8 buf78[0x30];
    u8 bufA8[0x34];
    u8 bufDC[0x14];
    u8 bufF0[0x4c];
} Fr;

s32 func_02096290(u8 *arg0) {
    Fr f;
    u8 *g;
    s32 prev;
    s32 now;
    s32 d;
    u8 *obj;
    s32 *v;
    s32 t0, t1, t2;

    g                   = *(u8 **) &data_0213e2f4;
    now                 = *(s32 *) (g + 0x480c);
    prev                = *(s32 *) (g + 0x40);
    *(s32 *) (g + 0x40) = now;
    d                   = now - prev;
    if (func_0204c9f8(100) < 10 || (d < 0x15180 && (s32) func_0204c9f8(0x5460) > d / 4)) {
        func_020645f4(data_0213e2f4, 0x55, 1);
        return 6;
    }
    obj = *(u8 **) (*(u8 **) &data_0213e440 + 0xf8);
    func_0201d0ac(f.buf20);
    func_02026b70(f.buf5c);
    func_02019cdc(f.buf78);
    func_0202693c(f.bufF0);
    func_0201c990(f.bufA8);
    func_0202785c(f.bufDC);
    if (*(s32 *) &data_027e0000 == 0) {
        *(s32 *) &data_027e0000 = 1;
    } else {
        *(s32 *) &data_027e0000 = 0;
    }
    *(s32 *) (f.buf5c + 0x10) = 0;
    func_020117e8(obj, 0x26, f.buf5c, 0);
    *(u16 *) (f.buf20 + 0x30) = 0;
    *(u8 *) (f.buf20 + 0x33)  = 1;
    func_020117e8(obj, 3, f.buf20, 0);
    *(s32 *) (f.bufDC + 0x10) = 100;
    func_020117e8(obj, 0x4a, f.bufDC, 0);
    *(u16 *) (f.buf20 + 0x30) = 0x52;
    *(u8 *) (f.buf20 + 0x33)  = 0;
    func_020117e8(obj, 3, f.buf20, 0);
    v                         = (s32 *) (*(u8 **) (arg0 + 4) + 0x78);
    t0                        = v[0];
    f.v1[0]                   = t0;
    *(s32 *) (f.buf78 + 0x10) = t0;
    t1                        = v[1];
    f.v1[1]                   = t1;
    *(s32 *) (f.buf78 + 0x14) = t1;
    t2                        = v[2];
    f.v1[2]                   = t2;
    *(s32 *) (f.buf78 + 0x18) = t2;
    *(u16 *) (f.buf78 + 0x1c) = 7;
    func_020117e8(obj, 0x10, f.buf78, 0);
    v                         = (s32 *) (*(u8 **) (arg0 + 4) + 0x78);
    t0                        = v[0];
    f.v2[0]                   = t0;
    *(s32 *) (f.bufA8 + 0x10) = t0;
    t1                        = v[1];
    f.v2[1]                   = t1;
    *(s32 *) (f.bufA8 + 0x14) = t1;
    t2                        = v[2];
    f.s1[0]                   = 0xa000;
    f.s1[1]                   = 0xa000;
    *(s32 *) (f.bufA8 + 0x24) = 0xa000;
    f.v2[2]                   = t2;
    *(s32 *) (f.bufA8 + 0x18) = t2;
    func_020117e8(obj, 0x1b, f.bufA8, 0);
    if (*(s32 *) &data_027e0000 == 0) {
        *(s32 *) &data_027e0000 = 1;
    } else {
        *(s32 *) &data_027e0000 = 0;
    }
    func_02018acc(f.bufDC);
    func_02018acc(f.bufA8);
    func_02018acc(f.bufF0);
    func_02018acc(f.buf78);
    func_02018acc(f.buf5c);
    func_02018acc(f.buf20);
    return 6;
}
