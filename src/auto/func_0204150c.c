/* compiler: 1.2/sp2p3 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
extern u8 *data_0213e580;
s32 func_01ffaf28(void *a, s32 b, s32 c, u8 d);
void func_01ffabc8(void *a, s32 b, s32 c);
void func_020117e8(void *a, s32 b, void *c, s32 d);
void func_02018acc(void *a);
void func_02019cdc(void *a);
void func_02028a90(void *a);
void func_02028278(void *a);
u8 *func_020523dc(void *a, s32 b);
void func_0204150c(u8 *o, u8 *k) {
    u8 fr[0x80];
    u8 *p;
    u8 *q;
    u8 a;
    u8 b;
    s32 cx;
    u8 *new_var;
    s32 cy;
    s32 cz;
    u8 b4;
    s32 *v;
    a = k[0];
    b = k[1];
    if (a == 0xff) {
        p = *((u8 **) (data_0213e580 + 0xf8));
    } else {
        p = func_020523dc((*((u8 **) ((*((u8 **) (o + 4))) + 0x28))) + (a * 8), b);
    }
    a = k[2];
    b = k[3];
    if (a == 0xff) {
        q = *((u8 **) (data_0213e580 + 0xf8));
    } else {
        new_var = func_020523dc((*((u8 **) ((*((u8 **) (o + 4))) + 0x28))) + (a * 8), b);
        q       = new_var;
    }
    if (p == ((void *) 0)) {
        return;
    }
    if (q == ((void *) 0)) {
        return;
    }
    if ((*((u16 *) (p + 0xc))) == 1) {
        func_02028a90(fr + 0x18);
        *((u8 *) (fr + 0x29)) = k[4];
        func_020117e8(p, 0x30, fr + 0x18, 0);
        func_02019cdc(fr + 0x2c);
        v                      = (s32 *) (q + 0x78);
        cx                     = v[0];
        *((s32 *) (fr + 0x00)) = cx;
        *((s32 *) (fr + 0x3c)) = cx;
        cy                     = v[1];
        *((s32 *) (fr + 0x04)) = cy;
        *((s32 *) (fr + 0x40)) = cy;
        cz                     = v[2];
        *((s32 *) (fr + 0x08)) = cz;
        *((s32 *) (fr + 0x44)) = cz;
        func_020117e8(p, 0x10, fr + 0x2c, 0);
        func_02018acc(fr + 0x2c);
        func_02018acc(fr + 0x18);
        return;
    }
    func_02028278(fr + 0x5c);
    *((u8 *) (fr + 0x7e))  = 2;
    v                      = (s32 *) (q + 0x78);
    cx                     = v[0];
    *((s32 *) (fr + 0x0c)) = cx;
    *((s32 *) (fr + 0x6c)) = cx;
    cy                     = v[1];
    *((s32 *) (fr + 0x10)) = cy;
    *((s32 *) (fr + 0x70)) = cy;
    cz                     = v[2];
    *((s32 *) (fr + 0x14)) = cz;
    *((s32 *) (fr + 0x74)) = cz;
    b4                     = k[4];
    *((u8 *) (fr + 0x7f))  = b4;
    if (func_01ffaf28(p + 0xe0, 0x18, 0, b4) != 0) {
        func_01ffabc8(p + 0xe0, 0x18, 1);
    }
    func_020117e8(p, 0x18, fr + 0x5c, 0);
    func_02018acc(fr + 0x5c);
}
