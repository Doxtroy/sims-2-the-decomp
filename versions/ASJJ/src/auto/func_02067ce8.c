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

void func_0203f220(void *, s32, s32);
void func_0203d23c(s32, U16One);
void func_020668e0(Self *);
void func_0203f1ac(s32, s32, s32);
u8 func_020682f8(void *);
u8 func_020682f0(void *);
u8 func_020682e8(void *);
void func_020682d8(void *, s32);
void func_020682c4(void *, s32);
int func_020682a0(int *, int);
s32 func_02068288(void *);
void *func_02016680(void *, s32, s32);
u8 func_020681e8(void *);
void func_0206738c(Self *);
void func_020671b0(Self *);
s32 func_020646f8(void *, s32);
void func_020667f8(Self *);
s32 func_020187e4(void *);
void func_02066a58(Self *);
void func_02067a48(Self *, s32);

extern u32 *data_0213df5c;
extern u8 *data_02139a84;
extern u16 data_0211f364[];
extern u16 *data_0213996c;
extern u8 *data_0213e0a8;

void func_02067ce8(Self *o) {
    Btn *b1;
    Btn2 *b2;
    s32 s;
    u8 s2;
    s32 i;
    u8 t;
    Obj *obj;

    switch (o->mode) {
        case 2:
            func_0203f220(o->f80, 0x40, 0x20);
            func_0203d23c(2, o->pal[o->cur]);
            obj = o->objs[o->cur];
            obj->vt->fn10(obj);
            o->mode = 1;
            break;
        case 1:
            if (*data_0213df5c & 0x20) {
                o->btn1->flags &= ~1;
                o->btn2->flags |= 1;
            } else {
                o->btn1->flags |= 1;
                o->btn2->flags &= ~1;
            }
            o->mode = 0;
            break;
        case 3:
            t                   = data_02139a84[0x19];
            data_02139a84[0x19] = 0;
            if (t != 0) {
                func_020668e0(o);
            }
            break;
        default:
            obj = o->objs[o->cur];
            obj->vt->fn14(obj);
            break;
    }
    if (*data_0213df5c & 0x20) {
        if (o->f74 == 0) {
            func_0203f1ac(data_0211f364[3], 0x30, 0x10);
            o->f74 = 1;
        }
    } else {
        if (o->f74 != 0) {
            func_0203f1ac(data_0211f364[2], 0x30, 0x10);
            o->f74 = 0;
        }
    }
    b1 = o->btn1;
    if (func_020682f8((u8 *) data_0213df5c + 0x3038)) {
        s = 1;
    } else {
        s = 0;
    }
    if (func_020682f0((u8 *) data_0213df5c + 0x3038)) {
        s = 2;
    }
    if (func_020682e8((u8 *) data_0213df5c + 0x3038)) {
        func_020682d8(b1, 1);
    } else {
        func_020682c4(b1, 1);
    }
    if (func_020682a0((int *) data_0213df5c, 5) == 0) {
        func_020682d8(b1, 1);
    } else {
        func_020682c4(b1, 1);
    }
    if (func_02068288(b1) && s != b1->state) {
        if (s == 0) {
            func_02016680(b1, 0x7a2, 0);
            func_020682c4(b1, 0x10);
        } else if (s == 2) {
            func_02016680(b1, 0x7a3, 0);
            func_020682d8(b1, 0x10);
        } else {
            func_02016680(b1, 0x7a4, 0);
            func_020682d8(b1, 0x10);
        }
        b1->state = s;
    }
    b2 = o->btn2;
    s2 = func_020681e8(b2);
    if (func_020682a0((int *) data_0213df5c, 5)) {
        func_020682d8(b2, 1);
    } else {
        func_020682c4(b2, 1);
    }
    if (func_02068288(b2) && b2->state != s2) {
        if (s2 == 0) {
            func_02016680(b2, 0x1aaa, 0);
            func_020682c4(b2, 0x10);
        } else {
            func_02016680(b2, 0x1aa9, 0);
            func_020682d8(b2, 0x10);
        }
        b2->state = s2;
    }
    func_0206738c(o);
    func_020671b0(o);
    i = o->f70;
    if (i >= 0) {
        func_02016680((void *) o->f5c[i], 0x8bb, 0);
        ((Btn *) o->f5c[i])->flags |= 1;
        o->f70 = -1;
    }
    if (func_020646f8(data_0213df5c, 3) == 0 && o->cur != 0) {
        func_020667f8(o);
    }
    if ((data_0213996c[3] & 8) && o->f6c == 0 && o->mode == 0 && func_020187e4(*(u8 **) (data_0213e0a8 + 0xf8) + 0xe0) == 7) {
        func_02066a58(o);
    }
    if (o->cur == 0) {
        return;
    }
    if ((data_0213996c[3] & 1) == 0) {
        return;
    }
    if (o->f6c != 0) {
        return;
    }
    if (o->mode != 0) {
        return;
    }
    if (func_020187e4(*(u8 **) (data_0213e0a8 + 0xf8) + 0xe0) != 7) {
        return;
    }
    func_02067a48(o, 0);
}
