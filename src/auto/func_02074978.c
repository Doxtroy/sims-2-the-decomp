/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 timer;
    s32 count;
    s32 state;
} Ent;

typedef struct {
    u8 pad[0x10];
    Ent e[5];
    s32 cd;
    s32 sel;
} Obj;

extern s32 data_0213e434;
extern s32 data_0211fb2c[];
extern s32 data_0211fb18[];
s32 func_02064644(s32, s32);
void func_0206466c(s32, s32, s32);
s32 func_0204c928(u16);

void func_02074978(Obj *o) {
    s32 had;
    s32 i;
    Ent *e;
    s32 best;
    s32 bi;
    s32 v;
    s32 j;
    Ent *p;

    had = (o->sel != -1);
    if (func_02064644(data_0213e434, 0x35) != 0) {
        o->e[3].timer = data_0211fb2c[3];
        o->e[3].state = 3;
        o->sel        = 3;
        func_0206466c(data_0213e434, 0x35, 0);
    }
    e = o->e;
    for (i = 0; i < 5; i++, e++) {
        if (e->state < 3) {
            e->timer++;
            if (e->state == 0) {
                if (e->count != 0) {
                    e->count--;
                    if (e->count == 0) {
                        e->timer = data_0211fb2c[i];
                    }
                }
                if (e->timer >= data_0211fb2c[i]) {
                    e->state = 1;
                    e->count = 0;
                }
            }
        }
    }
    if (o->cd-- != 0) {
        return;
    }
    o->cd = 1800;
    if (had) {
        return;
    }
    best = 0;
    p    = o->e;
    for (j = 0; j < 5; j++, p++) {
        if (p->state >= 1) {
            v = ((p->timer - data_0211fb2c[j]) / 1800 + 1) * data_0211fb18[j];
            if (v > best) {
                best = v;
                bi   = j;
            }
        }
    }
    if (best == 0) {
        return;
    }
    if (best > 100) {
        best = 100;
    }
    if (func_0204c928(best) != 0) {
        o->e[bi].state = 3;
        o->sel         = bi;
    }
}
