/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

typedef struct {
    u8 pad[0x218];
    u16 flag : 1;
} Q;

typedef struct {
    u8 pad[4];
    Q *q;
    u8 pad2[0x20];
    s8 val;
} P;

extern "C" {
extern u32 data_0213e580;

void func_02088610(void *, void *, s32, s32, s32);
void *func_02086e18(u32, void *, s32, s32, Fx32, s32, s32);
s32 func_01ffaf60(void *, s32, s32);
void func_020276c8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02018acc(void *);
void func_0201d124(void *);
s32 func_02021fd4(void *, s32);

s32 func_02021508(P *p, s8 delta, s32 send) {
    u8 msg1[0x1c];
    u8 msg2[0x3c];
    s32 ret;
    s32 below;
    void *res;

    ret   = 0;
    below = 0;
    if (p->val < 10) {
        below = 1;
    }
    p->val += delta;
    if (p->val >= 10 && below) {
        if (p->q->flag != 1) {
            func_02088610((u8 *) p->q + 0x214, p->q, 4, 2, 60);
        }
        if (send != 0) {
            res = func_02086e18(data_0213e580, p->q, 2, -1, 0x2710000, 9, 1);
            if (res != 0 && func_01ffaf60((u8 *) res + 0xe0, 0x2f, 0) != 0) {
                func_020276c8(msg1);
                *(void **) (msg1 + 0x18) = p->q;
                *(void **) (msg1 + 0x10) = res;
                *(u16 *) (msg1 + 0x14)   = 0x22;
                func_020117e8(p->q, 0x21, msg1, p);
                func_02018acc(msg1);
            }
        }
        func_0201d124(msg2);
        *(u16 *) (msg2 + 0x30) = 0x77;
        *(s32 *) (msg2 + 0x10) = func_02021fd4(p, 4);
        func_020117e8(p->q, 3, msg2, p);
        ret = 1;
        func_02018acc(msg2);
    }
    if (p->val > 40) {
        p->val = 40;
    }
    return ret;
}
}
