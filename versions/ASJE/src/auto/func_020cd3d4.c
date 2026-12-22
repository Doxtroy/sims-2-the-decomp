/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Spr {
    s32 unk0;
    s32 flags;
} Spr;

typedef struct Btn {
    s32 unk0;
    Spr *up;
    Spr *down;
} Btn;

typedef struct Obj {
    u8 pad0[0x40];
    Btn btn[4];
    u8 pad70[0x50];
    s32 sel;
} Obj;

extern u8 *data_0213e2f4;
extern u8 *data_02139e64;
extern u8 *data_0213d81c;
typedef struct Rect {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

extern Rect data_02127914[];
extern s32 data_0213d728;
extern u8 data_0213d670[];

void func_02048090(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0204e1b8(s32 a, s32 b, s32 c, s32 d);
void func_020a7fa0(s32 a, s32 b);
void func_020d5880(s32 a);

static inline s32 hit(u16 x, u16 y, Rect *r) {
    u16 rh = r->h;
    u16 rw = r->w;
    u16 ry = r->y;
    u16 rx = r->x;
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void press(Btn *b) {
    if (b->down != 0 && b->up != 0) {
        b->up->flags &= ~1;
        b->down->flags |= 1;
    }
}

static inline void release(Btn *b) {
    if (b->down != 0 && b->up != 0) {
        b->down->flags &= ~1;
        b->up->flags |= 1;
    }
}

void func_020cd3d4(Obj *o) {
    s32 n;
    u16 x;
    u16 y;
    u8 *q;
    s32 i;

    if (*(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x228) == 10) {
        func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x30, 1, 4, o->sel, 0);
        return;
    }
    n = -1;
    q = data_0213d81c;
    if ((((u32) (q[0] << 27)) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (q + 0x2a);
    y = *(u16 *) (q + 0x2c);
    for (i = 0; i < 3; i++) {
        if (hit(x, y, &data_02127914[i])) {
            n = (s8) (u8) i;
            break;
        }
    }
    if (n != -1 && func_0204e1b8(data_0213d728, 2, *(s32 *) (data_0213d670 + 0xa4), n) != 0) {
        if (o->sel >= 0) {
            release(&o->btn[o->sel]);
        }
        o->sel = n;
        press(&o->btn[o->sel]);
        func_020a7fa0(o->sel, 0);
        return;
    }
    if (o->sel == -1) {
        return;
    }
    if (hit(x, y, &data_02127914[3])) {
        o->btn[3].down->flags |= 1;
        o->btn[3].up->flags &= ~1;
        func_020d5880(0x159);
        press(&o->btn[3]);
        *(s32 *) (*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x428) = 10;
    }
}
