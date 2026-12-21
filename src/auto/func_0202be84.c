/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02038a5c(void *p);
void func_02018af8(void *a, s32 b, void *c, s32 d);
void func_02018acc(void *p);
void func_0201d124(void *p);
void func_0202873c(void *p);
void func_020269b4(void *p);
void func_020117e8(void *obj, s32 kind, void *buf, s32 zero);

typedef struct {
    volatile s32 v1[3];
    volatile s32 v2[3];
    volatile s32 v3[3];
    u8 buf24[0x18];
    u8 buf3c[0x18];
    u8 buf54[0x3c];
    u8 buf90[0x28];
    u8 bufB8[0x4c];
} Fr;

s32 func_0202be84(u8 *arg0, s32 arg1, s32 arg2) {
    Fr f;
    u8 *q;
    u8 *vp;
    s32 t0, t1, t2;

    switch (arg1) {
        case 10:
            func_02038a5c(f.buf24);
            *(s32 *) (f.buf24 + 0x10) = *(s32 *) (arg0 + 4);
            *(u8 *) (f.buf24 + 0x14)  = 0;
            func_02018af8((u8 *) arg2 + 0x128, 0xe, f.buf24, 2);
            func_02018acc(f.buf24);
            return 2;
        case 11:
            func_02038a5c(f.buf3c);
            *(s32 *) (f.buf3c + 0x10) = *(s32 *) (arg0 + 4);
            *(u8 *) (f.buf3c + 0x14)  = 1;
            func_02018af8((u8 *) arg2 + 0x128, 0xe, f.buf3c, 2);
            func_02018acc(f.buf3c);
            return 2;
        case 0x20:
            func_0201d124(f.buf54);
            func_0202873c(f.buf90);
            func_020269b4(f.bufB8);
            if (arg2 == 0x88) {
                q                         = *(u8 **) (arg0 + 4);
                vp                        = q + 0x78;
                t0                        = *(s32 *) (q + 0x78);
                f.v1[0]                   = t0;
                *(s32 *) (f.buf90 + 0x18) = t0;
                t1                        = *(s32 *) (vp + 4);
                f.v1[1]                   = t1;
                *(s32 *) (f.buf90 + 0x1c) = t1;
                t2                        = *(s32 *) (vp + 8);
                f.v1[2]                   = t2;
                *(s32 *) (f.buf90 + 0x20) = t2;
                *(u16 *) (f.buf90 + 0x12) = 0xbb;
                *(s32 *) (f.buf90 + 0x24) = 0;
                func_020117e8(*(void **) (arg0 + 4), 0x2d, f.buf90, 0);
                *(u16 *) (f.buf90 + 0x12) = 0x2a0;
                *(u8 **) (f.buf90 + 0x24) = arg0 + 0x28;
                func_020117e8(*(void **) (arg0 + 4), 0x2d, f.buf90, 0);
            }
            *(u16 *) (f.buf54 + 0x30) = arg2;
            func_020117e8(*(void **) (arg0 + 4), 3, f.buf54, 0);
            if (arg2 == 0x87) {
                q                         = *(u8 **) (arg0 + 4);
                vp                        = q + 0x78;
                t0                        = *(s32 *) (q + 0x78);
                f.v2[0]                   = t0;
                *(s32 *) (f.buf90 + 0x18) = t0;
                t1                        = *(s32 *) (vp + 4);
                f.v2[1]                   = t1;
                *(s32 *) (f.buf90 + 0x1c) = t1;
                t2                        = *(s32 *) (vp + 8);
                f.v2[2]                   = t2;
                *(s32 *) (f.buf90 + 0x20) = t2;
                *(u16 *) (f.buf90 + 0x12) = 0xbd;
                *(s32 *) (f.buf90 + 0x24) = 0;
                func_020117e8(*(void **) (arg0 + 4), 0x2d, f.buf90, 0);
                *(u16 *) (f.buf90 + 0x12) = 0xbc;
                q                         = *(u8 **) (arg0 + 4);
                vp                        = q + 0x78;
                t0                        = *(s32 *) (q + 0x78);
                f.v3[0]                   = t0;
                *(s32 *) (f.buf90 + 0x18) = t0;
                t1                        = *(s32 *) (vp + 4);
                f.v3[1]                   = t1;
                *(s32 *) (f.buf90 + 0x1c) = t1;
                t2                        = *(s32 *) (vp + 8);
                f.v3[2]                   = t2;
                *(s32 *) (f.buf90 + 0x20) = t2;
                *(u8 **) (f.buf90 + 0x24) = arg0 + 0x28;
                func_020117e8(*(void **) (arg0 + 4), 0x2d, f.buf90, 0);
                *(u16 *) (f.bufB8 + 0x1c) = 0xd;
                *(u16 *) (f.bufB8 + 0x30) = 0x135;
                func_020117e8(*(void **) (arg0 + 4), 9, f.bufB8, 0);
            }
            func_02018acc(f.bufB8);
            func_02018acc(f.buf90);
            func_02018acc(f.buf54);
            return 0;
    }
    return 0;
}
