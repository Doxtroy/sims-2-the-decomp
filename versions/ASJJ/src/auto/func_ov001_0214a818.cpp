/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(s32 a);
};

extern "C" {

typedef struct {
    u16 v;
} W16;
typedef struct {
    s32 v;
} W32;
typedef struct {
    u16 a, b;
} S16;
typedef struct {
    u8 a, b, c, d;
} S8;

extern u8 data_ov001_0214ac10;
extern u8 data_ov001_0214ac1c;
extern u8 data_ov001_0214ac18;
extern u8 data_ov001_0214ac14;
extern u8 *data_0213df5c;
extern u8 data_0212faf8;
extern u8 data_ov001_0214ac20;

void func_0203cfe4(s32);
void func_0203cef8(s32);
void func_0203d23c(s32, W16);
void func_0203e270(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void func_0203ded0(W16, s32, s32, s32, s32, s32, s32, S16, S8, s32);
void func_0203cc3c(s32, s32);
void func_02051dbc(W16);
void func_02051b54(s32, s32, s32);
u8 *func_020524a8(s32);
void func_0205134c(s32, s32, s32, u8 *, s32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_02050970(s32);
u8 *func_020468a0(s32, s32, s32);
void func_02017760(u8 *, s32);
void func_020172b4(u8 *, W32);
void func_ov001_021496ac(u8 *);
void func_ov001_0214a49c(u8 *);

void func_ov001_0214a818(u8 *arg0) {
    u8 fr[0x30];
    u8 *pb;
    u16 *ph;
    u8 *o;

    func_0203cfe4(0);
    func_0203cef8(0x1000);
    func_0203d23c(3, *(W16 *) &data_ov001_0214ac10);
    pb    = fr + 0x1c;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x18);
    ph[0] = 0;
    ph[1] = 0;
    func_0203e270(3, 0x3C9, 1, 0, 0, 0, *(S16 *) (fr + 0x18), *(S8 *) (fr + 0x1c), 0);
    pb    = fr + 0x24;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x20);
    ph[0] = 0;
    ph[1] = 0;
    func_0203ded0(*(W16 *) &data_ov001_0214ac1c, 0x3C8, 1, 0, 0, 0, 0, *(S16 *) (fr + 0x20), *(S8 *) (fr + 0x24), 0);
    pb    = fr + 0x2c;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x28);
    ph[0] = 0;
    ph[1] = 0;
    func_0203ded0(*(W16 *) &data_ov001_0214ac18, 0x3C7, 1, 0, 0, 0, 0, *(S16 *) (fr + 0x28), *(S8 *) (fr + 0x2c), 0);
    *(u16 *) fr = *(u16 *) &data_ov001_0214ac14;
    func_0203d23c(0, *(W16 *) fr);
    func_0203cc3c(0, 0);
    func_02051dbc(*(W16 *) fr);
    func_02051b54(3, 0, 0);
    func_0205134c(1, 0x80, 0xB, func_020524a8(0x95A), 1);
    func_0203c878(0, 4, 4, 0x18, 2);
    func_02050970(*(s32 *) (data_0213df5c + 0x2000 + 0xf68));
    func_0205134c(0x40, 0x80, 0x24, func_020524a8(0x95B), 1);
    o = func_020468a0(0xA0, 0, 4);
    if (o != 0) {
        func_02017760(o, 0);
        *(u8 **) o          = &data_0212faf8;
        *(u8 **) (o + 0x90) = &data_ov001_0214ac20;
        *(s32 *) (o + 0x94) = 0;
        *(s32 *) (o + 0x98) = 0;
        o[0x9C]             = 1;
        o[0x9D]             = 0;
        ((VA *) o)->f9(o[0x9D]);
    }
    *(u8 **) (arg0 + 0x38)                   = o;
    *(s32 *) (fr + 4)                        = 0xEB000;
    *(s32 *) (fr + 16)                       = 0xEB000;
    *(s32 *) (*(u8 **) (arg0 + 0x38) + 0x50) = 0xEB000;
    *(s32 *) (fr + 8)                        = 0xAB000;
    *(s32 *) (fr + 20)                       = 0xAB000;
    *(s32 *) (*(u8 **) (arg0 + 0x38) + 0x54) = 0xAB000;
    *(s32 *) (fr + 12)                       = 0x10000;
    func_020172b4(*(u8 **) (arg0 + 0x38), *(W32 *) (fr + 12));
    func_ov001_021496ac(arg0);
    func_ov001_0214a49c(arg0);
}
}
