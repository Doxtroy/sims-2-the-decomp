/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *a);
};

struct Item {
    u16 id;
};

struct Slot {
    Item *p;
    V *q;
    u8 pad[0xc];
};

struct Spr {
    u8 pad[0x50];
    s32 f50;
    s32 f54;
};

extern "C" {
void *func_0204688c(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049b00(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
s32 func_0204561c(void *);
extern u8 *data_0213e434;
extern u8 data_021177c4[];

static inline void Release(V *o) {
    if (o != 0) {
        o->f1();
    }
}

void func_020081f0(u8 *o, Slot *arr, s32 idx, s32 flag, u8 arg5) {
    volatile s32 F[4];
    u8 c;
    u8 d;
    V *q;
    Spr *p;
    s32 found;
    u8 i;

    ((V *) (o + 0x58))->f2(arr[idx].p);
    c = o[0x2f4];
    if (c != 0 && *(s8 *) (o + 0x2ef) == 2 && arg5 != 0) {
        d = o[0x2f1];
        if ((d == 0 && c == 1) || (d == 1 && c == 2)) {
            (*(u8 **) (data_0213e434 + 0x479c))[0x426] = 3;
            (*(u8 **) (data_0213e434 + 0x479c))[0x42c] = idx;
        }
    }
    if (flag == 0) {
        if (*(V **) (o + 0x3a4) != 0) {
            Release(*(V **) (o + 0x3a4));
        }
        if (arr[idx].q != 0) {
            Release(arr[idx].q);
        }
        p = (Spr *) func_0204688c(0x74, 0, 4);
        if (p != 0) {
            p = func_020170c4(p, 0);
        }
        *(Spr **) (o + 0x3a4) = p;
        if (arr[idx].p->id >= 9 && arr[idx].p->id <= 0x10) {
            func_02049b00(*(Spr **) (o + 0x3a4), 2);
        } else {
            func_02049b00(*(Spr **) (o + 0x3a4), 1);
        }
        func_02016708(*(Spr **) (o + 0x3a4), data_021177c4 + arr[idx].p->id * 8);
        func_020168a4(*(Spr **) (o + 0x3a4), 1);
        F[0]                         = 0xd0000;
        F[2]                         = 0xd0000;
        (*(Spr **) (o + 0x3a4))->f50 = 0xd0000;
        F[1]                         = 0x5000;
        F[3]                         = 0x5000;
        (*(Spr **) (o + 0x3a4))->f54 = 0x5000;
        arr[idx].p                   = 0;
        arr[idx].q                   = 0;
    } else if (arr[idx].q != 0) {
        Release(arr[idx].q);
        arr[idx].q = 0;
        arr[idx].p = 0;
    }
    if (arg5 == 0) {
        return;
    }
    found = 0;
    for (i = 0; i < 10; i++) {
        if (arr[i].p != 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        o[0x2ef] = o[0x2f1];
        return;
    }
    if (func_0204561c(o + 0x24) == 0) {
        *(s8 *) (o + 0x2ef) = -1;
    }
}
}
