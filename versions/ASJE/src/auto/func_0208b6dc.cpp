/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    s32 f130;
};

struct Obj : VA {
    Spr *spr;
    u8 pad8[8];
    u8 keys[16];
};

struct Group {
    u8 colors[0x38];
    s32 counts[7];
    s32 count;
};

struct List {
    Group groups[8];
    u8 unk2C0[0x20];
    s32 current;
    Spr *items[1];
};

struct Ent {
    u8 pad0[8];
    u16 id;
};

extern "C" {
void func_020586a4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_020735fc(void *);
s32 func_02073554(void *);
void *func_0207759c(void *);
Ent *func_0208af70(void *);
void *func_020521e0(u16);
void func_02050a3c(void *);
void func_02073bac(void *, s32);
void func_02083d50(void *, s32);
void func_0201d0ac(void *);
void func_0202693c(void *);
void func_020117e8(void *, s32, void *, s32);
void func_02018acc(void *);
s32 func_02085f58(void *);
s32 func_02063e30(void *, s32);
void func_02048090(s32, s32, s32, s32, s32, s32);
s32 func_0208b0d0(Obj *, s32);
extern s32 data_02139e64;
extern u8 *data_0213e2f4;
extern u8 *data_0213e440;

static inline s32 FindItem(List *list, Spr *item) {
    s32 i;
    for (i = 0; i < list->groups[list->current].count; i++) {
        if (list->items[i] == item) {
            return i;
        }
    }
    return -1;
}

s32 func_0208b6dc(Obj *o, s32 idx) {
    u8 a[0x3c];
    u8 b[0x48];
    s32 g = data_02139e64;
    u8 c  = o->keys[idx];

    if (c == 1) {
        if (*(s32 *) (data_0213e440 + 0xf4) != 9 && *(s32 *) (data_0213e440 + 0xf4) != 5) {
            if (func_020735fc(data_0213e2f4 + 0x41f8)) {
                func_020586a4(data_02139e64, 0x98c, -1, 0, 0, 1);
                return 0;
            }
            if (*(s32 *) (data_0213e2f4 + 0x215c) >= 6) {
                func_020586a4(data_02139e64, 0x98b, 0x98a, 0, 0, 1);
                return 0;
            }
            if (func_02073554(data_0213e2f4 + 0x41f8)) {
                func_02050a3c(func_020521e0(func_0208af70(func_0207759c(data_0213e2f4 + 0x2f78))->id));
                func_020586a4(data_02139e64, 0x98f, -1, 0, 0, 1);
                return 0;
            }
            {
                List *list = (List *) (data_0213e2f4 + 0x41f8);
                if (list->current != -1) {
                    func_02073bac(list, FindItem(list, o->spr));
                }
            }
        }
        func_02083d50(data_0213e2f4 + 0x18, o->spr->id);
        func_0201d0ac(a);
        *(u16 *) (a + 0x30) = 0xb1;
        func_020117e8(*(void **) (data_0213e440 + 0xf8), 3, a, 0);
        o->spr->flags |= 0x82;
        o->spr->f130 = 0;
        if (o != 0) {
            o->f1();
        }
        func_02018acc(a);
        return 0;
    } else if (c == 8) {
        if (func_020735fc(data_0213e2f4 + 0x41f8)) {
            func_020586a4(data_02139e64, 0x98c, -1, 0, 0, 1);
            return 0;
        }
        if (func_02085f58(data_0213e440)) {
            func_020586a4(data_02139e64, 0x98d, -1, 0, 0, 1);
            return 0;
        }
        if (func_02063e30(data_0213e2f4 + 0x4620, *(s32 *) (data_0213e440 + 0xf4))) {
            func_020586a4(data_02139e64, 0x98e, -1, 0, 0, 1);
            return 0;
        }
        if (func_02073554(data_0213e2f4 + 0x41f8)) {
            func_02050a3c(func_020521e0(func_0208af70(func_0207759c(data_0213e2f4 + 0x2f78))->id));
            func_020586a4(data_02139e64, 0x98f, -1, 0, 0, 1);
            return 0;
        }
        func_0202693c(b);
        func_020117e8(*(void **) (data_0213e440 + 0xf8), 8, b, 0);
        func_02048090(g, 0x14, 1, 2, (s32) o->spr, 0);
        func_02018acc(b);
        return 2;
    }
    return func_0208b0d0(o, idx);
}
}
