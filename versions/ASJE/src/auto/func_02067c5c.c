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

void func_0203f140(void *, s32, s32);
void func_0203d190(s32, U16One);
void func_02066854(Self *);
void func_0203f0cc(s32, s32, s32);
u8 func_0206826c(void *);
u8 func_02068264(void *);
u8 func_0206825c(void *);
void func_0206824c(void *, s32);
void func_02068238(void *, s32);
int func_02068214(int *, int);
s32 func_020681fc(void *);
void *func_02016688(void *, s32, s32);
u8 func_0206815c(void *);
void func_02067300(Self *);
void func_02067124(Self *);
s32 func_020645cc(void *, s32);
void func_0206676c(Self *);
s32 func_020187ec(void *);
void func_020669cc(Self *);
void func_020679bc(Self *, s32);

extern u32 *data_0213e2f4;
extern u8 *data_02139e64;
extern u16 data_0211f6fc[];
extern u16 *data_02139d4c;
extern u8 *data_0213e440;

void func_02067c5c(Self *o) {
    Btn *b1;
    Btn2 *b2;
    s32 s;
    u8 s2;
    s32 i;
    u8 t;
    Obj *obj;

    switch (o->mode) {
        case 2:
            func_0203f140(o->f80, 0x40, 0x20);
            func_0203d190(2, o->pal[o->cur]);
            obj = o->objs[o->cur];
            obj->vt->fn10(obj);
            o->mode = 1;
            break;
        case 1:
            if (*data_0213e2f4 & 0x20) {
                o->btn1->flags &= ~1;
                o->btn2->flags |= 1;
            } else {
                o->btn1->flags |= 1;
                o->btn2->flags &= ~1;
            }
            o->mode = 0;
            break;
        case 3:
            t                   = data_02139e64[0x19];
            data_02139e64[0x19] = 0;
            if (t != 0) {
                func_02066854(o);
            }
            break;
        default:
            obj = o->objs[o->cur];
            obj->vt->fn14(obj);
            break;
    }
    if (*data_0213e2f4 & 0x20) {
        if (o->f74 == 0) {
            func_0203f0cc(data_0211f6fc[3], 0x30, 0x10);
            o->f74 = 1;
        }
    } else {
        if (o->f74 != 0) {
            func_0203f0cc(data_0211f6fc[2], 0x30, 0x10);
            o->f74 = 0;
        }
    }
    b1 = o->btn1;
    if (func_0206826c((u8 *) data_0213e2f4 + 0x3030)) {
        s = 1;
    } else {
        s = 0;
    }
    if (func_02068264((u8 *) data_0213e2f4 + 0x3030)) {
        s = 2;
    }
    if (func_0206825c((u8 *) data_0213e2f4 + 0x3030)) {
        func_0206824c(b1, 1);
    } else {
        func_02068238(b1, 1);
    }
    if (func_02068214((int *) data_0213e2f4, 5) == 0) {
        func_0206824c(b1, 1);
    } else {
        func_02068238(b1, 1);
    }
    if (func_020681fc(b1) && s != b1->state) {
        if (s == 0) {
            func_02016688(b1, 0x7a2, 0);
            func_02068238(b1, 0x10);
        } else if (s == 2) {
            func_02016688(b1, 0x7a3, 0);
            func_0206824c(b1, 0x10);
        } else {
            func_02016688(b1, 0x7a4, 0);
            func_0206824c(b1, 0x10);
        }
        b1->state = s;
    }
    b2 = o->btn2;
    s2 = func_0206815c(b2);
    if (func_02068214((int *) data_0213e2f4, 5)) {
        func_0206824c(b2, 1);
    } else {
        func_02068238(b2, 1);
    }
    if (func_020681fc(b2) && b2->state != s2) {
        if (s2 == 0) {
            func_02016688(b2, 0x1aaa, 0);
            func_02068238(b2, 0x10);
        } else {
            func_02016688(b2, 0x1aa9, 0);
            func_0206824c(b2, 0x10);
        }
        b2->state = s2;
    }
    func_02067300(o);
    func_02067124(o);
    i = o->f70;
    if (i >= 0) {
        func_02016688((void *) o->f5c[i], 0x8bb, 0);
        ((Btn *) o->f5c[i])->flags |= 1;
        o->f70 = -1;
    }
    if (func_020645cc(data_0213e2f4, 3) == 0 && o->cur != 0) {
        func_0206676c(o);
    }
    if ((data_02139d4c[3] & 8) && o->f6c == 0 && o->mode == 0 && func_020187ec(*(u8 **) (data_0213e440 + 0xf8) + 0xe0) == 7) {
        func_020669cc(o);
    }
    if (o->cur == 0) {
        return;
    }
    if ((data_02139d4c[3] & 1) == 0) {
        return;
    }
    if (o->f6c != 0) {
        return;
    }
    if (o->mode != 0) {
        return;
    }
    if (func_020187ec(*(u8 **) (data_0213e440 + 0xf8) + 0xe0) != 7) {
        return;
    }
    func_020679bc(o, 0);
}
