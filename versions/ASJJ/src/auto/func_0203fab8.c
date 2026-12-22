/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e0a8;
void *func_020525ec(void *a, s32 b);
void func_0201d10c(void *p);
void func_0201d554(void *p);
void func_0201d82c(void *p);
void func_02028ac8(void *p);
void func_020117e8(void *o, s32 a, void *p, s32 b);
void func_02018ac4(void *p);

void func_0203fab8(u8 *o, u8 *p) {
    u8 fr[0x8c];
    void *obj;
    u8 i = p[0];
    u8 j = p[1];

    if (i == 0xff) {
        obj = *(void **) (*(u8 **) &data_0213e0a8 + 0xf8);
    } else {
        obj = func_020525ec(*(u8 **) (*(u8 **) (o + 4) + 0x28) + i * 8, j);
    }
    if (obj == NULL) {
        return;
    }
    func_0201d10c(fr);
    func_0201d554(fr + 0x3c);
    func_0201d82c(fr + 0x60);
    func_02028ac8(fr + 0x78);
    fr[0x89] = p[2];
    func_020117e8(obj, 0x30, fr + 0x78, 0);
    func_020117e8(obj, 0x22, fr + 0x3c, 0);
    *(u16 *) (fr + 0x30)   = 0x7e;
    *(s32 *) (fr + 0x10)   = 0x187;
    *(void **) (fr + 0x20) = obj;
    func_020117e8(obj, 3, fr, 0);
    fr[0x74]             = 1;
    *(u16 *) (fr + 0x72) = 0x7e;
    func_020117e8(obj, 0x23, fr + 0x60, 0);
    fr[0x74]             = 1;
    *(u16 *) (fr + 0x72) = 0xc9;
    func_020117e8(obj, 0x23, fr + 0x60, 0);
    *(s32 *) (fr + 0x10) = -1;
    *(u16 *) (fr + 0x30) = 0x7d;
    func_020117e8(obj, 3, fr, 0);
    *(u16 *) (fr + 0x72) = 200;
    fr[0x74]             = 0;
    func_020117e8(obj, 0x23, fr + 0x60, 0);
    *(u16 *) (fr + 0x4c) = 0x11b;
    *(u16 *) (fr + 0x58) = 0x7d;
    func_020117e8(obj, 0x22, fr + 0x3c, 0);
    *(s32 *) (fr + 0x10) = -1;
    *(u16 *) (fr + 0x30) = 0x7a;
    func_020117e8(obj, 3, fr, 0);
    *(s32 *) (fr + 0x10) = 0x17b;
    *(u16 *) (fr + 0x30) = 0x79;
    func_020117e8(obj, 3, fr, 0);
    func_02018ac4(fr + 0x78);
    func_02018ac4(fr + 0x60);
    func_02018ac4(fr + 0x3c);
    func_02018ac4(fr);
}
