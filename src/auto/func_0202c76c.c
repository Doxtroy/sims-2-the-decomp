/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02026be8(u8 *a);
void func_0201d124(u8 *a);
void func_02019cdc(u8 *a);
void func_020276c8(u8 *a);
void func_020269b4(u8 *a);
void func_0201ca08(u8 *a);
void func_020117e8(u8 *ctx, s32 id, u8 *obj, s32 owner);
u8 *func_02014eac(u8 *a, u8 *b);
void func_02018acc(u8 *a);

s32 func_0202c76c(u8 *arg0, u8 *obj) {
    u8 fr[0x184];
    u8 *p1;
    u8 *m;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 k;
    s32 x;
    s32 y;
    s32 z;
    s32 b;
    s32 eq;
    s32 z0;

    func_02026be8(fr + 0x54);
    func_0201d124(fr + 0x70);
    func_02019cdc(fr + 0xac);
    func_020276c8(fr + 0xdc);
    func_020269b4(fr + 0x138);
    func_0201ca08(fr + 0xf8);
    *(u16 *) (fr + 0xf0) = 0x20;
    *(s32 *) (fr + 0xec) = *(s32 *) (arg0 + 4);
    *(s32 *) (fr + 0xf4) = 0x88;
    func_020117e8(obj, 0x21, fr + 0xdc, 0);
    *(s32 *) (fr + 0x64) = 0;
    func_020117e8(obj, 0x26, fr + 0x54, 0);
    *(u16 *) (fr + 0xf0) = 0x32;
    *(u8 **) (fr + 0xf4) = obj;
    func_020117e8(obj, 0x21, fr + 0xdc, 0);
    *(u16 *) (fr + 0xa0) = 0x52;
    *(u8 *) (fr + 0xa5)  = 0;
    func_020117e8(obj, 3, fr + 0x70, 0);
    *(u16 *) (fr + 0xf0) = 0x20;
    *(s32 *) (fr + 0xf4) = 0x87;
    func_020117e8(obj, 0x21, fr + 0xdc, 0);
    p1                    = *(u8 **) (arg0 + 4);
    z0                    = 0;
    m                     = p1 + 0x78;
    v0                    = *(s32 *) (p1 + 0x78);
    *(s32 *) (fr + 0x10)  = v0;
    *(s32 *) (fr + 0xbc)  = v0;
    v1                    = *(s32 *) (m + 4);
    *(s32 *) (fr + 0x14)  = v1;
    *(s32 *) (fr + 0xc0)  = v1;
    v2                    = *(s32 *) (m + 8);
    *(s32 *) (fr + 0x18)  = v2;
    *(s32 *) (fr + 0xc4)  = v2;
    *(u8 *) (fr + 0xd0)   = z0;
    k                     = 0x199;
    *(s32 *) (fr + 0x4)   = k;
    *(s32 *) (fr + 0x1c)  = k;
    y                     = *(s32 *) (obj + 0x88) + k;
    *(s32 *) (fr + 0x0)   = y;
    x                     = *(s32 *) (obj + 0x84);
    *(s32 *) (fr + 0x50)  = x;
    *(s32 *) (fr + 0x2c)  = x;
    *(s32 *) (fr + 0x12c) = x;
    *(s32 *) (fr + 0x30)  = y;
    *(s32 *) (fr + 0x130) = y;
    z                     = *(s32 *) (obj + 0x8c);
    *(s32 *) (fr + 0x34)  = z;
    *(s32 *) (fr + 0x134) = z;
    eq                    = z0;
    b                     = x;
    *(s32 *) (fr + 0x38)  = b;
    if (*(s32 *) (fr + 0x12c) == b) {
        b                    = *(s32 *) (obj + 0x88);
        *(s32 *) (fr + 0x3c) = b;
        if (*(s32 *) (fr + 0x130) == b) {
            eq = 1;
        }
    }
    if (eq != 0) {
        b                    = *(s32 *) (obj + 0x8c);
        *(s32 *) (fr + 0x40) = b;
        if (*(s32 *) (fr + 0x134) == b) {
            z0 = 1;
        }
    }
    if (z0 == 0) {
        b                     = *(s32 *) (fr + 0x12c);
        *(s32 *) (fr + 0x44)  = b;
        *(s32 *) (obj + 0x84) = b;
        b                     = *(s32 *) (fr + 0x130);
        *(s32 *) (fr + 0x48)  = b;
        *(s32 *) (obj + 0x88) = b;
        b                     = *(s32 *) (fr + 0x134);
        *(s32 *) (fr + 0x4c)  = b;
        *(s32 *) (obj + 0x8c) = b;
        *(u8 *) (obj + 0xdc)  = 1;
    }
    func_020117e8(obj, 0x10, fr + 0xac, 0);
    p1                    = func_02014eac(*(u8 **) (arg0 + 4), obj + 0x78);
    v0                    = *(s32 *) (p1 + 4);
    *(s32 *) (fr + 0x20)  = v0;
    *(s32 *) (fr + 0x108) = v0;
    v1                    = *(s32 *) (p1 + 8);
    *(s32 *) (fr + 0x24)  = v1;
    *(s32 *) (fr + 0x10c) = v1;
    v2                    = *(s32 *) (p1 + 0xc);
    *(u8 *) (fr + 0x126)  = 1;
    *(s32 *) (fr + 0x28)  = v2;
    *(s32 *) (fr + 0x110) = v2;
    k                     = 0x5000;
    *(s32 *) (fr + 0x8)   = k;
    *(s32 *) (fr + 0xc)   = k;
    *(s32 *) (fr + 0x11c) = k;
    func_020117e8(obj, 0x1b, fr + 0xf8, 0);
    func_02018acc(fr + 0xf8);
    func_02018acc(fr + 0x138);
    func_02018acc(fr + 0xdc);
    func_02018acc(fr + 0xac);
    func_02018acc(fr + 0x70);
    func_02018acc(fr + 0x54);
    return 0;
}
