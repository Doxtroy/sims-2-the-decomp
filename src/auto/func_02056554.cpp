/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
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
    u16 lo : 8;
    u16 b : 5;
    u16 hi : 3;
} B16;
typedef struct {
    s32 v;
} W32;
typedef struct {
    u16 a, b;
} S16;
typedef struct {
    u8 a, b, c, d;
} S8;

typedef struct {
    void *vt;
    s32 id;
    u8 *sub;
    u8 pad[4];
} Wid;

typedef struct {
    u8 pad[0x28];
    u8 *cur;
    u8 *wid[4];
    u8 *ent[4];
    u8 *e4c;
    B16 f50;
} Obj;

extern W16 data_0211e810;
extern W16 data_02131b10;
extern u16 data_0211e81c[];
extern s32 data_0211e844[];
extern W16 data_0211e814;
extern u8 data_02131c28[];
extern u8 data_02131cf4[];
extern u8 data_02131cb8[];
extern u8 data_02131c0c[];
extern u8 data_02131bd4[];
extern u8 data_02131c70[];
extern u8 data_0212fff8[];
extern u8 data_0211e824[];

void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, W16);
void func_0203e23c(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void func_02051b80(W16);
void func_0203cc08(s32, s32);
void func_0205077c(s32, s32, s32, s32, s32);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
u8 *func_0204688c(s32, s32, s32);
u8 *func_02018578(void *);
void func_02018520(u8 *, s32, s32);
void func_02017768(u8 *, s32);
void func_02017380(void *, W32, W32, W32, W32);
void func_020d59bc(s32);

void func_02056554(Obj *arg0) {
    u8 fr[0x60];
    u8 *pb;
    u16 *ph;
    u8 *o;
    u8 *w;
    s32 *q;
    s32 acc;
    s32 i;
    s32 j;
    u8 *e;
    u8 *p;
    s32 y;

    func_0203cfb0(3);
    func_0203cec4(0x1000);
    func_0203d208(1, data_0211e810);
    pb    = fr + 0x54;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) (fr + 0x50);
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(1, 0x16b4, 1, 0, 0, 0x100, *(S16 *) (fr + 0x50), *(S8 *) (fr + 0x54), 0);
    *(W16 *) fr         = data_02131b10;
    *(W16 *) &arg0->f50 = *(W16 *) fr;
    acc                 = 1;
    for (i = 0; i < 4; i++) {
        func_0203d208(2, *(W16 *) &arg0->f50);
        pb    = fr + 0x5c;
        pb[0] = 0;
        pb[1] = 0;
        pb[2] = 0;
        pb[3] = 0;
        ph    = (u16 *) (fr + 0x58);
        ph[0] = 0;
        ph[1] = 0;
        func_0203e23c(2, data_0211e81c[i], acc, 0, 0, 0x100, *(S16 *) (fr + 0x58), *(S8 *) (fr + 0x5c), 0);
        acc += data_0211e844[i];
        arg0->f50.b++;
    }
    *(W16 *) (fr + 2) = data_0211e814;
    func_0203d208(0, *(W16 *) (fr + 2));
    func_02051b80(*(W16 *) (fr + 2));
    func_0203cc08(0, 0);
    func_0205077c(0x20, 0x21, 6, 0x22, 0);
    func_0205077c(0x20, 0x21, 6, 0x2e, 1);
    func_02051a50(3, 0, 0);
    func_02051338(1, 0x94, 0xf, func_02052258(0x27), 1);

    o = func_0204688c(0x10, 0, 4);
    if (o != 0) {
        *(u8 **) (fr + 0x3c) = func_02052258(0x28);
        ((Wid *) o)->vt      = data_02131c28;
        ((Wid *) o)->sub     = func_02018578(fr + 0x3c);
        func_02018520(((Wid *) o)->sub, 0x94, 0x36);
        *(u32 *) (((Wid *) o)->sub + 4) &= ~1;
        ((Wid *) o)->id = 0x19;
        ((Wid *) o)->vt = data_02131cf4;
    }
    arg0->wid[0] = o;
    o            = func_0204688c(0x10, 0, 4);
    if (o != 0) {
        *(u8 **) (fr + 0x40) = func_02052258(0x29);
        ((Wid *) o)->vt      = data_02131c28;
        ((Wid *) o)->sub     = func_02018578(fr + 0x40);
        func_02018520(((Wid *) o)->sub, 0x94, 0x48);
        *(u32 *) (((Wid *) o)->sub + 4) &= ~1;
        ((Wid *) o)->id = 0x1a;
        ((Wid *) o)->vt = data_02131cb8;
    }
    arg0->wid[1] = o;
    o            = func_0204688c(0x3c, 0, 4);
    if (o != 0) {
        *(u8 **) (fr + 0x44) = func_02052258(0x2a);
        ((Wid *) o)->vt      = data_02131c28;
        ((Wid *) o)->sub     = func_02018578(fr + 0x44);
        func_02018520(((Wid *) o)->sub, 0x94, 0x2f);
        *(u32 *) (((Wid *) o)->sub + 4) &= ~1;
        ((Wid *) o)->id = 0x1b;
        ((Wid *) o)->vt = data_02131c0c;
    }
    arg0->wid[2] = o;
    o            = func_0204688c(0x18, 0, 4);
    if (o != 0) {
        *(u8 **) (fr + 0x48) = func_02052258(0x2b);
        ((Wid *) o)->vt      = data_02131c28;
        ((Wid *) o)->sub     = func_02018578(fr + 0x48);
        func_02018520(((Wid *) o)->sub, 0x94, 0x10);
        *(u32 *) (((Wid *) o)->sub + 4) &= ~1;
        ((Wid *) o)->id = 0x1c;
        ((Wid *) o)->vt = data_02131bd4;
    }
    arg0->wid[3] = o;

    arg0->cur            = 0;
    *(s32 *) (fr + 0x04) = 0x15000;
    *(s32 *) (fr + 0x18) = 0xc000;
    *(s32 *) (fr + 0x14) = 0xc000;
    *(s32 *) (fr + 0x10) = -0xc000;
    *(s32 *) (fr + 0x0c) = -0xc000;
    for (j = 0, y = 0x36; j < 4; j++, y += 0x28) {
        e = func_0204688c(0x98, 0, 4);
        if (e != 0) {
            p = arg0->wid[j];
            func_02017768(e, 0);
            *(u8 **) e           = data_02131c70;
            *(Obj **) (e + 0x90) = arg0;
            *(u8 **) (e + 0x94)  = p;
        }
        arg0->ent[j] = e;
        *(u32 *) (arg0->ent[j] + 4) &= ~1;
        *(s32 *) (fr + 0x34)           = *(s32 *) (fr + 0x04);
        *(s32 *) (arg0->ent[j] + 0x50) = *(s32 *) (fr + 0x34);
        *(s32 *) (fr + 0x08)           = y << 12;
        *(s32 *) (fr + 0x38)           = *(s32 *) (fr + 0x08);
        *(s32 *) (arg0->ent[j] + 0x54) = *(s32 *) (fr + 0x38);
        func_02017380(arg0->ent[j], *(W32 *) (fr + 0x0c), *(W32 *) (fr + 0x10), *(W32 *) (fr + 0x14), *(W32 *) (fr + 0x18));
    }

    o = func_0204688c(0xa0, 0, 4);
    if (o != 0) {
        func_02017768(o, 0);
        *(u8 **) o          = data_0212fff8;
        *(u8 **) (o + 0x90) = data_0211e824;
        *(s32 *) (o + 0x94) = 1;
        *(s32 *) (o + 0x98) = 0;
        o[0x9c]             = 1;
        o[0x9d]             = 0;
        ((VA *) o)->f9(o[0x9d]);
    }
    arg0->e4c            = o;
    *(s32 *) (fr + 0x1c) = 0x13000;
    *(s32 *) (fr + 0x20) = 0x11000;
    q                    = (s32 *) (arg0->e4c + 0x50);
    q[0]                 = *(s32 *) (fr + 0x1c);
    *(s32 *) (fr + 0x4c) = *(s32 *) (fr + 0x20);
    q[1]                 = *(s32 *) (fr + 0x4c);
    *(s32 *) (fr + 0x30) = 0x10000;
    *(s32 *) (fr + 0x2c) = 0x10000;
    *(s32 *) (fr + 0x28) = -0x10000;
    *(s32 *) (fr + 0x24) = -0x10000;
    func_02017380(arg0->e4c, *(W32 *) (fr + 0x24), *(W32 *) (fr + 0x28), *(W32 *) (fr + 0x2c), *(W32 *) (fr + 0x30));

    w = arg0->wid[0];
    if (arg0->cur != 0) {
        func_020d59bc(0x16a);
        ((VA *) arg0->cur)->f3();
    }
    ((VA *) w)->f2();
    arg0->f50.b = ((Wid *) w)->id;
    func_0203d208(2, *(W16 *) &arg0->f50);
    arg0->cur = w;
}
}
