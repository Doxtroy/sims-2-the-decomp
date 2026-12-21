/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

typedef struct Obj Obj;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void (*fn10)(Obj *);
    void (*fn14)(Obj *);
} VT;
struct Obj {
    VT *vt;
};

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x94 - 8];
    s32 state;
} Btn;

typedef struct {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x94 - 8];
    u8 state;
} Btn2;

typedef struct {
    u8 pad0[0x2a];
    U16One pal[5];
    Obj *objs[10];
    s32 f5c[2];
    s32 cur;
    s32 mode;
    s32 f6c;
    s32 f70;
    u8 f74;
    u8 pad75[0x80 - 0x75];
    u8 f80[0x10c - 0x80];
    Btn *btn1;
    Btn2 *btn2;
} Self;

void func_0203f1b8(void *, s32, s32);
void func_0203d208(s32, U16One);
void func_020668cc(Self *);
void func_0203f144(s32, s32, s32);
u8 func_020682e4(void *);
u8 func_020682dc(void *);
u8 func_020682d4(void *);
void func_020682c4(void *, s32);
void func_020682b0(void *, s32);
int func_0206828c(int *, int);
s32 func_02068274(void *);
void *func_02016688(void *, s32, s32);
u8 func_020681d4(void *);
void func_02067378(Self *);
void func_0206719c(Self *);
s32 func_02064644(void *, s32);
void func_020667e4(Self *);
s32 func_020187ec(void *);
void func_02066a44(Self *);
void func_02067a34(Self *, s32);

extern u32 *data_0213e434;
extern u8 *data_02139fa4;
extern u16 data_0211f838[];
extern u16 *data_02139e8c;
extern u8 *data_0213e580;

void func_02067cd4(Self *o) {
    Btn *b1;
    Btn2 *b2;
    s32 s;
    u8 s2;
    s32 i;
    u8 t;
    Obj *obj;

    switch (o->mode) {
        case 2:
            func_0203f1b8(o->f80, 0x40, 0x20);
            func_0203d208(2, o->pal[o->cur]);
            obj = o->objs[o->cur];
            obj->vt->fn10(obj);
            o->mode = 1;
            break;
        case 1:
            if (*data_0213e434 & 0x20) {
                o->btn1->flags &= ~1;
                o->btn2->flags |= 1;
            } else {
                o->btn1->flags |= 1;
                o->btn2->flags &= ~1;
            }
            o->mode = 0;
            break;
        case 3:
            t                   = data_02139fa4[0x19];
            data_02139fa4[0x19] = 0;
            if (t != 0) {
                func_020668cc(o);
            }
            break;
        default:
            obj = o->objs[o->cur];
            obj->vt->fn14(obj);
            break;
    }
    if (*data_0213e434 & 0x20) {
        if (o->f74 == 0) {
            func_0203f144(data_0211f838[3], 0x30, 0x10);
            o->f74 = 1;
        }
    } else {
        if (o->f74 != 0) {
            func_0203f144(data_0211f838[2], 0x30, 0x10);
            o->f74 = 0;
        }
    }
    b1 = o->btn1;
    if (func_020682e4((u8 *) data_0213e434 + 0x3030)) {
        s = 1;
    } else {
        s = 0;
    }
    if (func_020682dc((u8 *) data_0213e434 + 0x3030)) {
        s = 2;
    }
    if (func_020682d4((u8 *) data_0213e434 + 0x3030)) {
        func_020682c4(b1, 1);
    } else {
        func_020682b0(b1, 1);
    }
    if (func_0206828c((int *) data_0213e434, 5) == 0) {
        func_020682c4(b1, 1);
    } else {
        func_020682b0(b1, 1);
    }
    if (func_02068274(b1) && s != b1->state) {
        if (s == 0) {
            func_02016688(b1, 0x7a2, 0);
            func_020682b0(b1, 0x10);
        } else if (s == 2) {
            func_02016688(b1, 0x7a3, 0);
            func_020682c4(b1, 0x10);
        } else {
            func_02016688(b1, 0x7a4, 0);
            func_020682c4(b1, 0x10);
        }
        b1->state = s;
    }
    b2 = o->btn2;
    s2 = func_020681d4(b2);
    if (func_0206828c((int *) data_0213e434, 5)) {
        func_020682c4(b2, 1);
    } else {
        func_020682b0(b2, 1);
    }
    if (func_02068274(b2) && b2->state != s2) {
        if (s2 == 0) {
            func_02016688(b2, 0x1aaa, 0);
            func_020682b0(b2, 0x10);
        } else {
            func_02016688(b2, 0x1aa9, 0);
            func_020682c4(b2, 0x10);
        }
        b2->state = s2;
    }
    func_02067378(o);
    func_0206719c(o);
    i = o->f70;
    if (i >= 0) {
        func_02016688((void *) o->f5c[i], 0x8bb, 0);
        ((Btn *) o->f5c[i])->flags |= 1;
        o->f70 = -1;
    }
    if (func_02064644(data_0213e434, 3) == 0 && o->cur != 0) {
        func_020667e4(o);
    }
    if ((data_02139e8c[3] & 8) && o->f6c == 0 && o->mode == 0 && func_020187ec(*(u8 **) (data_0213e580 + 0xf8) + 0xe0) == 7) {
        func_02066a44(o);
    }
    if (o->cur == 0) {
        return;
    }
    if ((data_02139e8c[3] & 1) == 0) {
        return;
    }
    if (o->f6c != 0) {
        return;
    }
    if (o->mode != 0) {
        return;
    }
    if (func_020187ec(*(u8 **) (data_0213e580 + 0xf8) + 0xe0) != 7) {
        return;
    }
    func_02067a34(o, 0);
}
