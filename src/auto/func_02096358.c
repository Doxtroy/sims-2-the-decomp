/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_027e0000;
extern s32 data_0213e434;
extern u8 data_0213e580;

u32 func_0204ca70(u32 n);
void func_0206466c(s32 a, s32 b, s32 c);
void func_020117e8(void *obj, s32 kind, void *buf, s32 zero);
void func_02018acc(void *p);
void func_0201d124(void *p);
void func_02026be8(void *p);
void func_02019cdc(void *p);
void func_020269b4(void *p);
void func_0201ca08(void *p);
void func_020278d4(void *p);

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

s32 func_02096358(u8 *arg0) {
    Fr f;
    u8 *g;
    s32 prev;
    s32 now;
    s32 d;
    u8 *obj;
    s32 *v;
    s32 t0, t1, t2;

    g                   = *(u8 **) &data_0213e434;
    now                 = *(s32 *) (g + 0x480c);
    prev                = *(s32 *) (g + 0x40);
    *(s32 *) (g + 0x40) = now;
    d                   = now - prev;
    if (func_0204ca70(100) < 10 || (d < 0x15180 && (s32) func_0204ca70(0x5460) > d / 4)) {
        func_0206466c(data_0213e434, 0x55, 1);
        return 6;
    }
    obj = *(u8 **) (*(u8 **) &data_0213e580 + 0xf8);
    func_0201d124(f.buf20);
    func_02026be8(f.buf5c);
    func_02019cdc(f.buf78);
    func_020269b4(f.bufF0);
    func_0201ca08(f.bufA8);
    func_020278d4(f.bufDC);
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
