/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Arg {
    s32 unk_00;
    s32 unk_04;
};

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
    u8 pad_04[0xC];
    u16 unk_10;
    u8 pad_12[6];
    u8 sub[0x10]; /* 0x18 */
    s32 unk_28;
    s32 unk_2C;
    u8 unk_30;
    u8 unk_31;
    u8 unk_32;
    u8 unk_33;
    char name[0x44]; /* 0x34 */
    u16 unk_78;
    u16 unk_7A;
    u16 unk_7C;
    u16 unk_7E;
    s32 unk_80;
};

extern "C" {
/* Compiler intrinsic: with a constant size it is expanded inline as a byte pair loop. */
void *__memcpy(void *dst, const void *src, u32 size);

void func_02018734(void *, void *, void *);
void func_02018ad0(void *);
void func_02018aa0(void *, s32);
extern u8 data_0213147c[];
extern u32 *data_0213e434;
extern char data_0213149c[]; /* "EMPTY STRING" */

Obj *func_020349f0(Obj *o, Arg *arg) {
    u8 *sub;

    func_02018734(o, arg, o->sub);
    sub          = o->sub;
    *(void **) o = data_0213147c;
    func_02018ad0(sub);
    func_02018aa0(sub, 7);
    o->unk_10 = 7;
    o->f3(arg->unk_04);
    o->unk_30 = 0;
    *data_0213e434 &= ~0x80;
    o->unk_31 = 1;
    o->unk_28 = 0;
    o->unk_32 = 0;
    __memcpy(o->name, data_0213149c, 13);
    o->unk_7A = 4;
    o->unk_7C = 5;
    o->unk_7E = 6;
    o->unk_80 = 0;
    o->unk_78 = 0;
    o->unk_2C = 0;
    o->unk_33 = 6;
    return o;
}
}
